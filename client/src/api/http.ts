// ЛР4 и ЛР6: единая точка HTTP-доступа и нормализованная ошибка API.
export class ApiError extends Error {
  constructor(message: string, public readonly status: number) {
    super(message);
    this.name = "ApiError";
  }
}
const API_BASE = import.meta.env.VITE_API_URL ?? "http://localhost:8080";
export async function request<T>(path: string, init?: RequestInit): Promise<T> {
  let response: Response;
  try {
    response = await fetch(API_BASE + path, {
      ...init,
      headers: { "Content-Type": "application/json", ...init?.headers },
    });
  } catch {
    throw new ApiError("Не удалось подключиться к серверу", 0);
  }
  if (!response.ok) {
    let message = "Ошибка запроса";
    try { message = (await response.json()).message ?? message; } catch { /* empty body */ }
    throw new ApiError(message, response.status);
  }
  if (response.status === 204) return undefined as T;
  return response.json() as Promise<T>;
}
