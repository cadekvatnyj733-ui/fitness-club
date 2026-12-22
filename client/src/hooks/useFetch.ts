import { useEffect, useState } from "react";
import { request, ApiError } from "../api/http";

// ЛР5: обобщённый хук загрузки данных.
export function useFetch<T>(path: string) {
  const [data, setData] = useState<T | null>(null);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<ApiError | null>(null);
  useEffect(() => {
    let alive = true;
    setLoading(true);
    request<T>(path).then(value => {
      if (alive) setData(value);
    }).catch(reason => {
      if (alive) setError(reason instanceof ApiError ? reason : new ApiError("Неизвестная ошибка", 0));
    }).finally(() => { if (alive) setLoading(false); });
    return () => { alive = false; };
  }, [path]);
  return { data, loading, error };
}
