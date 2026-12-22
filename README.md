# Fitness Club — вариант 7

Учебный проект по ООП. Реализованы материалы **ЛР1–ЛР7**; ЛР8–ЛР12 не входят в объём.

## Структура

- `server/` — C++20: предметная модель, полиморфизм, репозитории, сервис, ошибки и REST API.
- `client/` — React + TypeScript + Vite: список абонементов, форма создания, HTTP-загрузка и обработка ошибок.
- `docs/labs-map.md` — соответствие файлов лабораторным работам.

## Запуск сервера

Нужны CMake 3.16+, компилятор с C++20 и доступ к GitHub при первой конфигурации (CMake скачивает cpp-httplib и nlohmann/json).

```bash
cmake -S server -B server/build -DCMAKE_BUILD_TYPE=Release
cmake --build server/build --parallel
ctest --test-dir server/build --output-on-failure
./server/build/fitness_http_server
```

REST API слушает порт 8080:
- `GET /api/health` — проверка доступности;
- `GET /api/memberships` — список абонементов;
- `POST /api/memberships` — создание абонемента (JSON).

Пример тела POST:
```json
{
  "owner": "Анна Смирнова",
  "type": "Месячный",
  "startDate": "2026-12-22",
  "endDate": "2027-01-22",
  "visitsTotal": 12,
  "visitsLeft": 12,
  "price": 3000
}
```

## Запуск клиента

```bash
cd client
npm install
npm run dev
```

Клиент обращается к `http://localhost:8080`. Для другого адреса скопируйте `.env.example` в `.env` и задайте `VITE_API_URL`.

## Ветки

- `feature/server` — серверная реализация;
- `feature/client` — клиентская реализация;
- `main` — не объединялась автоматически.

## Бизнес-правило

Посещение можно списать только если текущая дата входит в период действия абонемента и остались посещения. Проверка выполняется в доменной модели `Membership::useVisit`; клиент отображает статус по тому же временному интервалу.
