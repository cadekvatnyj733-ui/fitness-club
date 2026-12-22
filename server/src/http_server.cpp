#include "fitness/errors.h"
#include "fitness/http_status.h"
#include "fitness/errors.h"
#include "fitness/membership.h"
#include "fitness/repository.h"
#include <httplib.h>
#include <nlohmann/json.hpp>
#include <memory>
#include <cstdio>
#include <string>

using json = nlohmann::json;

namespace {
fitness::Date parseDate(const std::string& value) {
    if (value.size() != 10 || value[4] != '-' || value[7] != '-')
        throw fitness::ValidationError("Дата должна иметь формат YYYY-MM-DD");
    fitness::Date date{std::stoi(value.substr(0,4)), std::stoi(value.substr(5,2)), std::stoi(value.substr(8,2))};
    if (!date.isValid()) throw fitness::ValidationError("Некорректная дата");
    return date;
}
json serialize(const fitness::Membership& m) {
    auto iso = [](fitness::Date d) {
        char out[11]; std::snprintf(out, sizeof(out), "%04d-%02d-%02d", d.year, d.month, d.day);
        return std::string(out);
    };
    return {{"id",m.id()},{"owner",m.owner()},{"type",m.type()},
      {"startDate",iso(m.startDate())},{"endDate",iso(m.endDate())},
      {"visitsTotal",m.visitsTotal()},{"visitsLeft",m.visitsLeft()},{"price",m.price()}};
}
void error(httplib::Response& res, int status, const std::string& message) {
    res.status = status; res.set_content(json{{"message",message}}.dump(), "application/json");
}
}

int main() {
    fitness::InMemoryRepository<fitness::Membership> memberships;
    memberships.add(std::make_shared<fitness::Membership>(1,"Иван Петров","Безлимитный",
      fitness::Date{2026,12,1},fitness::Date{2027,1,1},30,24,4500));
    httplib::Server app;
    app.set_default_headers({{"Access-Control-Allow-Origin","*"},{"Access-Control-Allow-Headers","Content-Type"},{"Access-Control-Allow-Methods","GET, POST, OPTIONS"}});
    app.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res){ res.status=204; });
    app.Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(R"({"status":"ok"})","application/json");
    });
    app.Get("/api/memberships", [&](const httplib::Request&, httplib::Response& res) {
        json result = json::array();
        for (const auto& item : memberships.all()) result.push_back(serialize(*item));
        res.set_content(result.dump(2),"application/json");
    });
    app.Post("/api/memberships", [&](const httplib::Request& req, httplib::Response& res) {
        try {
            const auto body = json::parse(req.body);
            const auto all = memberships.all();
            int id = 1; for (const auto& item : all) if (item->id() >= id) id = item->id()+1;
            auto item = std::make_shared<fitness::Membership>(id,
              body.at("owner").get<std::string>(), body.at("type").get<std::string>(),
              parseDate(body.at("startDate").get<std::string>()), parseDate(body.at("endDate").get<std::string>()),
              body.at("visitsTotal").get<int>(), body.value("visitsLeft",body.at("visitsTotal").get<int>()),
              body.at("price").get<double>());
            memberships.add(item);
            res.status=201; res.set_content(serialize(*item).dump(),"application/json");
        } catch (const json::exception& e) { error(res,400,e.what()); }
          catch (const fitness::DomainError& e) { error(res,fitness::httpStatusFor(e),e.what()); }
          catch (const std::exception& e) { error(res,400,e.what()); }
    });
    app.listen("0.0.0.0",8080);
}
