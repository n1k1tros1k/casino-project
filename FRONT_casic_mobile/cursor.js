const CURSOR_STORAGE_KEY = "casich.loginCursor";

function initCursorSystem() {
  const isMobile = window.matchMedia("(max-width: 768px), (pointer: coarse)").matches;
  if (isMobile) return;

  const flyCursor = document.getElementById("flyCursor");
  const flyCursorImage = document.getElementById("flyCursorImage");
  const cursorAura = document.querySelector(".cursor-aura");

 
  if (!flyCursor || !flyCursorImage || !cursorAura) return;

  const savedCursor = localStorage.getItem(CURSOR_STORAGE_KEY);
  const fallbackCursor = "images/pointer.png";


  flyCursorImage.src = savedCursor || fallbackCursor;

 
  document.addEventListener("mousemove", (e) => {
    flyCursor.style.transform =
      `translate(${e.clientX}px, ${e.clientY}px) translate(-50%, -50%)`;

    cursorAura.style.transform =
      `translate(${e.clientX}px, ${e.clientY}px) translate(-50%, -50%)`;
  });


  const cursorButtons = document.querySelectorAll(".cursor-chip");

  cursorButtons.forEach((btn) => {
    btn.addEventListener("click", () => {
      const src = btn.dataset.cursorSrc;
      if (!src) return;

      localStorage.setItem(CURSOR_STORAGE_KEY, src);
      flyCursorImage.src = src;
    });
  });
}

window.addEventListener("load", initCursorSystem);