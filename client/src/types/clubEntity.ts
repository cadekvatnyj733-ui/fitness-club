// ЛР2: discriminated union для полиморфных сущностей на клиенте.
import type { Membership } from "./membership";

export type ClubEntity =
  | { kind: "membership"; data: Membership }
  | { kind: "client"; data: { id: number; fullName: string; phone: string } }
  | { kind: "training"; data: { id: number; title: string; coach: string; durationMinutes: number } };

export function describeEntity(entity: ClubEntity): string {
  switch (entity.kind) {
    case "membership":
      return `Абонемент #${entity.data.id}: ${entity.data.type}`;
    case "client":
      return `Клиент #${entity.data.id}: ${entity.data.fullName}`;
    case "training":
      return `Тренировка #${entity.data.id}: ${entity.data.title}`;
    default: {
      const exhaustive: never = entity;
      return exhaustive;
    }
  }
}
