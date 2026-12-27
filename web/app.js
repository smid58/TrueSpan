const form = document.querySelector("#start-form");
const running = document.querySelector("#running");
const titleInput = document.querySelector("#title");
const minutesInput = document.querySelector("#minutes");
const runningTitle = document.querySelector("#running-title");
const runningMinutes = document.querySelector("#running-minutes");
const finishButton = document.querySelector("#finish");
const startButton = document.querySelector("#start");
const timeText = document.querySelector("#time");
const pauseButton = document.querySelector("#pause");
const totalText = document.querySelector("#total");

let session = null;
let timer = null;

createTrueSpan().then((module) => 
{
    session = new module.Session();
    startButton.disabled = false;
});

function formatTime(seconds) 
{
    const minutes = Math.floor(seconds / 60);
    const rest = seconds % 60;                 
    return minutes + ":" + String(rest).padStart(2, "0");
}

function updateTime() 
{
    timeText.textContent = formatTime(session.seconds());  

    if (session.isPaused()) 
    {
        pauseButton.textContent = "Resume";
    } 
    else 
    {
        pauseButton.textContent = "Pause";
    }
}

form.addEventListener("submit", (event) => {
    event.preventDefault();               // nenačítaj stránku znova

    const title = titleInput.value.trim();   // text bez medzier na krajoch
    if (title === "") {return;}                    // názov je prázdny

    session.start(title, Number(minutesInput.value));

    runningTitle.textContent = title;
    runningMinutes.textContent = "Planned: " + minutesInput.value + " min";

    form.hidden = true;                   // skry formulár
    running.hidden = false;                // ukáž bežiaci blok

    updateTime();
    timer = setInterval(updateTime, 1000);
});

finishButton.addEventListener("click", () => {
    clearInterval(timer);
    session.finish();

    totalText.textContent = "Total: " + formatTime(session.totalSeconds());
    totalText.hidden = false;

    form.reset();                            // vymaž formulár
    form.hidden = false;
    running.hidden = true;                  // skry bežiaci blok
});

pauseButton.addEventListener("click", () => {
    if (session.isPaused()) {
        session.resume();          
    } else {
        session.pause();          
    }

    updateTime();     
});