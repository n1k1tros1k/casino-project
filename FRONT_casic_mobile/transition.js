document.addEventListener("DOMContentLoaded", () => {
  const overlay = document.getElementById("overlay");
  const cursor = document.getElementById("customCursor");

  if (cursor) {
    document.addEventListener("mousemove", event => {
      cursor.style.transform = `translate(${event.clientX}px,${event.clientY}px) translate(-50%,-50%)`;
    });
  }

  if (overlay) {
    window.addEventListener("load", () => {
      requestAnimationFrame(() => {
        overlay.classList.remove("show");
      });
    });
  }

  document.querySelectorAll(".nav-link").forEach(link => {
    link.addEventListener("click", event => {
      const url = link.getAttribute("href");
      if (!url) {
        return;
      }

      event.preventDefault();
      overlay?.classList.add("show");

      setTimeout(() => {
        window.location.href = url;
      }, 500);
    });
  });
});
