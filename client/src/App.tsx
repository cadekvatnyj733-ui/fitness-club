import { useMemo, useState } from "react";
import { MembershipCard } from "./components/MembershipCard";
import { MembershipForm } from "./components/MembershipForm";
import { useFetch } from "./hooks/useFetch";
import type { Membership } from "./types/membership";

export default function App() {
  const { data, loading, error } = useFetch<Membership[]>("/api/memberships");
  const [created, setCreated] = useState<Membership[]>([]);
  const [query, setQuery] = useState("");
  const memberships = [...(data ?? []), ...created];
  const filtered = useMemo(() => memberships.filter(item =>
    item.owner.toLocaleLowerCase("ru").includes(query.toLocaleLowerCase("ru")) ||
    item.type.toLocaleLowerCase("ru").includes(query.toLocaleLowerCase("ru"))
  ), [memberships, query]);

  return (
    <main className="page-shell">
      <header className="hero">
        <div className="brand"><span className="brand-mark">F</span><span>FORMA <small>FITNESS CLUB</small></span></div>
        <div className="hero-copy">
          <span className="eyebrow">ПАНЕЛЬ УПРАВЛЕНИЯ · ЛР1–ЛР7</span>
          <h1>Абонементы клуба</h1>
          <p>Управление посещениями начинается с актуального статуса абонемента.</p>
        </div>
        <div className="hero-stat"><strong>{memberships.length.toString().padStart(2, "0")}</strong><span>абонементов</span></div>
      </header>
      <MembershipForm onCreated={item => setCreated(current => [...current, item])} />
      <section className="section-heading">
        <div><span className="eyebrow">КЛИЕНТСКАЯ ЧАСТЬ</span><h2>Список абонементов</h2></div>
        <label className="search-box">
          <span aria-hidden="true">⌕</span>
          <input value={query} onChange={event => setQuery(event.target.value)} placeholder="Найти клиента или тариф" aria-label="Поиск абонемента" />
        </label>
      </section>
      {loading && <p role="status">Загружаем абонементы…</p>}
      {error && <p role="alert" className="form-error">{error.message}. Убедитесь, что REST-сервер запущен на localhost:8080.</p>}
      {!loading && !error && <section className="membership-grid" aria-label="Абонементы">
        {filtered.map(item => <MembershipCard key={item.id} membership={item} />)}
        {filtered.length === 0 && <p className="empty-state">Абонементов пока нет. Добавьте первую запись.</p>}
      </section>}
      <footer className="page-footer"><span>FORMA FITNESS CLUB</span><span>Учебный проект · ООП · Вариант 7</span></footer>
    </main>
  );
}
