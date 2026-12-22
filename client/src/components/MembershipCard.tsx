import type { Membership } from "../types/membership";
import { isMembershipActive } from "../types/membership";

type Props = { membership: Membership };

export function MembershipCard({ membership }: Props) {
  const active = isMembershipActive(membership);
  return (
    <article className="membership-card">
      <div className="card-topline">
        <span className="eyebrow">АБОНЕМЕНТ №{membership.id}</span>
        <span className={active ? "status status-active" : "status status-inactive"}>
          {active ? "Активен" : "Неактивен"}
        </span>
      </div>
      <h2>{membership.type}</h2>
      <p className="owner">{membership.owner}</p>
      <div className="card-details">
        <div><span>Действует с</span><strong>{membership.startDate}</strong></div>
        <div><span>Действует до</span><strong>{membership.endDate}</strong></div>
        <div><span>Посещения</span><strong>{membership.visitsLeft} / {membership.visitsTotal}</strong></div>
      </div>
      <div className="card-footer">
        <strong className="price">{membership.price.toLocaleString("ru-RU")} ₽</strong>
        <span>{active ? "Можно записываться" : "Запись недоступна"}</span>
      </div>
    </article>
  );
}