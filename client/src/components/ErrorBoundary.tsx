import React from "react";
// ЛР6: граница ошибок интерфейса.
export class ErrorBoundary extends React.Component<React.PropsWithChildren, { failed: boolean }> {
  state = { failed: false };
  static getDerivedStateFromError() { return { failed: true }; }
  render() {
    if (this.state.failed) return <main role="alert" className="page-shell"><h1>Не удалось отобразить страницу</h1><p>Обновите страницу или обратитесь к администратору клуба.</p></main>;
    return this.props.children;
  }
}
