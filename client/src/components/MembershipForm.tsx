import { useState } from "react";
import type { FormEvent } from "react";
import type { Membership } from "../types/membership";
import { request } from "../api/http";

// ЛР3: форма создания абонемента с клиентской валидацией.
export function MembershipForm({ onCreated }: { onCreated: (item: Membership) => void }) {
  const [owner, setOwner] = useState("");
  const [type, setType] = useState("Месячный");
  const [startDate, setStartDate] = useState("2026-12-22");
  const [endDate, setEndDate] = useState("2027-01-22");
  const [visitsTotal, setVisitsTotal] = useState(12);
  const [price, setPrice] = useState(3000);
  const [error, setError] = useState("");
  async function submit(event: FormEvent) {
    event.preventDefault();
    if (!owner.trim() || !type.trim() || endDate < startDate || visitsTotal < 1 || price < 0) {
      setError("Проверьте имя, тариф, даты, число посещений и цену."); return;
    }
    try {
      const item = await request<Membership>("/api/memberships", {
        method: "POST",
        body: JSON.stringify({ owner: owner.trim(), type, startDate, endDate, visitsTotal, visitsLeft: visitsTotal, price }),
      });
      onCreated(item); setOwner(""); setError("");
    } catch (reason) { setError(reason instanceof Error ? reason.message : "Ошибка сохранения"); }
  }
  return <form className="membership-form" onSubmit={submit}>
    <h3>Добавить абонемент</h3>
    <label>Клиент<input value={owner} onChange={e => setOwner(e.target.value)} required /></label>
    <label>Тариф<input value={type} onChange={e => setType(e.target.value)} required /></label>
    <div className="form-row">
      <label>Начало<input type="date" value={startDate} onChange={e => setStartDate(e.target.value)} required /></label>
      <label>Окончание<input type="date" value={endDate} onChange={e => setEndDate(e.target.value)} required /></label>
    </div>
    <div className="form-row">
      <label>Посещений<input type="number" min="1" value={visitsTotal} onChange={e => setVisitsTotal(Number(e.target.value))} /></label>
      <label>Цена, ₽<input type="number" min="0" value={price} onChange={e => setPrice(Number(e.target.value))} /></label>
    </div>
    {error && <p role="alert" className="form-error">{error}</p>}
    <button type="submit">Сохранить абонемент</button>
  </form>;
}
