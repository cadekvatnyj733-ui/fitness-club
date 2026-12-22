// ЛР1: тип данных абонемента на клиенте.
export interface Membership {
  id: number;
  owner: string;
  type: string;
  startDate: string; // YYYY-MM-DD
  endDate: string;   // YYYY-MM-DD
  visitsTotal: number;
  visitsLeft: number;
  price: number;
}

export function isMembershipActive(item: Membership, today = new Date()): boolean {
  const start = new Date(item.startDate + "T00:00:00");
  const end = new Date(item.endDate + "T23:59:59");
  return today >= start && today <= end && item.visitsLeft > 0;
}