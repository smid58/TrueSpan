const form = document.querySelector("#start-form");
const running = document.querySelector("#running");
const titleInput = document.querySelector("#title");
const minutesInput = document.querySelector("#minutes");
const runningTitle = document.querySelector("#running-title");
const runningMinutes = document.querySelector("#running-minutes");
const finishButton = document.querySelector("#finish");

form.addEventListener("submit", (event) => {
    event.preventDefault();               // nenačítaj stránku znova

    const title = titleInput.value.trim();   // text bez medzier na krajoch
    if (title === "") {return;}                    // názov je prázdny

    runningTitle.textContent = title;
    runningMinutes.textContent = "Planned: " + minutesInput.value + " min";

    form.hidden = true;                   // skry formulár
    running.hidden = false;                // ukáž bežiaci blok
});

finishButton.addEventListener("click", () => {
    form.reset();                            // vymaž formulár
    form.hidden = false;
    running.hidden = true;                  // skry bežiaci blok
});