# Карта лабораторных работ (только ЛР1–ЛР7)

| Работа | Сервер | Клиент |
|---|---|---|
| ЛР1 — класс и инкапсуляция | `Membership`, закрытые поля, проверки, посещения | `Membership`, `MembershipCard`, список |
| ЛР2 — наследование и полиморфизм | `ClubEntity`, `Membership`, `Client`, `Training`, `unique_ptr` | discriminated union `ClubEntity`, отображение типов |
| ЛР3 — интерфейсы и репозиторий | `Repository<T>`, `InMemoryRepository<T>`, `MembershipService` | `MembershipForm`, API create |
| ЛР4 — владение и загрузка | `LogFile` (RAII), умные указатели | `request<T>`, загрузка и состояния |
| ЛР5 — шаблоны и обобщения | concept `Identifiable`, `Repository<T>` | generic `useFetch<T>` |
| ЛР6 — ошибки | доменная иерархия, HTTP-коды | `ApiError`, `ErrorBoundary`, ошибки формы |
| ЛР7 — HTTP/REST | REST-маршруты и сериализация на сервере | вызовы `/api/memberships` |

ЛР8–ЛР12 намеренно не входят в объём.
