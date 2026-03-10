export function initRouter() {
  const tabButtons = Array.from(document.querySelectorAll(".tab-btn"));
  const screens = Array.from(document.querySelectorAll(".screen"));

  const setActive = (screen) => {
    for (const btn of tabButtons) {
      btn.classList.toggle("active", btn.dataset.screen === screen);
    }
    for (const panel of screens) {
      panel.classList.toggle("active", panel.dataset.screen === screen);
    }
  };

  for (const btn of tabButtons) {
    btn.addEventListener("click", () => setActive(btn.dataset.screen));
  }

  setActive("pattern");
}
