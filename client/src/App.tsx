import { useMemo, useState } from "react";
import { MembershipCard } from "./components/MembershipCard";
import type { Membership } from "./types/membership";

const initialMemberships: Membership[] = [
  { id: 1, owner: "Иван Петров", type: "Безлимитный", startDate: "2026-12-01", endDate: "2027-01-01", visitsTotal: 30, visitsLeft: 24, price: 4500 },
  { id: 2, owner: "Анна Смирнова", type: "Утренний", startDate: "2026-11-15", endDate: "2027-02-15", visitsTotal: 20, visitsLeft: 12, price: 3200 },
  { id: 3, owner: "Максим Орлов", type: "На 8 посещений", startDate: "2026-12-10", endDate: "2027-01-10", visitsTotal: 8, visitsLeft: 0, price: 2500 },
  { id: 4, owner: "Екатерина Волкова", type: "Пробный", startDate: "2026-10-01", endDate: "2026-10-31", visitsTotal: 3, visitsLeft: 2, price: 900 },
  { id: 5, owner: "Дмитрий Соколов", type: "Вечерний", startDate: "2026-12-20", endDate: "2027-03-20", visitsTotal: 24, visitsLeft: 24, price: 3800 }
];

export default function App() {
  const [memberships] = useState(initialMemberships);
  const [query, setQuery] = useState("");
  const filtered = useMemo(() => memberships.filter(item =>
    item.owner.toLocaleLowerCase("ru").includes(query.toLocaleLowerCase("ru")) ||
    item.type.toLocaleLowerCase("ru").includes(query.toLocaleLowerCase("ru"))
  ), [memberships, query]);

  return (
    <main className="page-shell">
      <header className="hero">
        <div className="brand"><span className="brand-mark">F</span><span>FORMA <small>FITNESS CLUB</small></span></div>
        <div className="hero-copy">
          <span className="eyebrow">ПАНЕЛЬ УПРАВЛЕНИЯ · ЛР1</span>
          <h1>Абонементы клуба</h1>
          <p>Управление посещениями начинается с актуального статуса абонемента.</p>
        </div>
        <div className="hero-stat"><strong>{memberships.length.toString().padStart(2, "0")}</strong><span>демо-записей</span></div>
      </header>
      <section className="section-heading">
        <div><span className="eyebrow">КЛИЕНТСКАЯ ЧАСТЬ</span><h2>Список абонементов</h2></div>
        <label className="search-box">
          <span aria-hidden="true">⌕</span>
          <input value={query} onChange={event => setQuery(event.target.value)} placeholder="Найти клиента или тариф" aria-label="Поиск абонемента" />
        </label>
      </section>
      <section className="membership-grid" aria-label="Абонементы">
        {filtered.map(item => <MembershipCard key={item.id} membership={item} />)}
        {filtered.length === 0 && <p className="empty-state">Ничего не найдено. Измените поисковый запрос.</p>}
      </section>
      <footer className="page-footer"><span>FORMA FITNESS CLUB</span><span>Учебный проект · ООП · Вариант 7</span></footer>
    </main>
  );
}