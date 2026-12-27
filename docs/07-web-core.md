# Zadanie 7: Tvoje C++ v telefóne

Na konci tohto zadania stránka meria skutočný čistý čas. Počíta ho tvoja trieda `FocusSession`, tá istá ako v termináli.

## Ako to funguje

```
stránka (app.js)  →  most (app/web.cpp)  →  FocusSession
```

Prehliadač nevie spustiť program z `g++`. Emscripten je kompilátor, ktorý z C++ vyrobí **WebAssembly**, teda strojový kód pre prehliadač. Vzniknú dva súbory:

- `web/truespan.wasm`: tvoj preložený kód,
- `web/truespan.js`: pomocný súbor, ktorý ho načíta.

Do gitu nepatria, rovnako ako priečinok `build`. Kedykoľvek ich vyrobíš znova.

## Príprava: Emscripten

Stačí raz, stiahne sa niekoľko stoviek MB:

```sh
cd ~
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
```

V **každom novom termináli**, kde chceš prekladať pre web:

```sh
source ~/emsdk/emsdk_env.sh
```

Preklad z priečinka projektu:

```sh
emcmake cmake -S . -B build-web
cmake --build build-web --target truespan_web
```

Prvý riadok stačí raz, druhý po každej zmene v C++.

## Časť A: most (`app/web.cpp`)

Kostra je pripravená, doplň miesta `TODO`. Každá metóda len zavolá `FocusSession` a výsledok premení na obyčajné číslo. Trvanie premeníš na číslo cez `.count()`.

- `pause()`, `resume()`, `isPaused()`
- `seconds()`: čistý čas bežiaceho bloku
- `finish()`: ukončí blok a vráti jeho čistý čas
- `totalSeconds()`: súčet za všetky bloky

Nakoniec pridaj metódy do `EMSCRIPTEN_BINDINGS`. Na čo tam zabudneš, to JavaScript neuvidí.

**Pozor na `finish`:** v zadaní 5 sa blok nedal ukončiť v tej istej sekunde, v ktorej začal, a vyhodil výnimku. Na telefóne sa to stane ľahko, stačí dvakrát rýchlo ťuknúť. Sprav to tak, aby taký blok trval 1 sekundu. Pomôže `std::max` a `m_session.current().interval().start()`.

## Časť B: stránka (`index.html`, `style.css`)

V `index.html`:

1. Pred riadok s `app.js` pridaj:
   ```html
   <script src="truespan.js"></script>
   ```
2. Do karty bežiaceho bloku pridaj čas nad `running-minutes` a pauzu pred `finish`:
   ```html
   <p id="time">0:00</p>
   <button id="pause" type="button">Pause</button>
   ```
3. Tlačidlu Start daj `id="start"` a `disabled`. Zapneš ho, až keď sa C++ načíta. Pod neho pridaj miesto na súčet:
   ```html
   <button id="start" disabled>Start</button>
   <p id="total" hidden></p>
   ```

Na koniec `style.css` pridaj toto a uprav si to podľa seba. Doterajšie pravidlo pre `#running-minutes` zmaž.

```css
#time {
    margin: 12px 0 0;
    font-size: 72px;
    font-weight: 800;
    text-align: center;
    font-variant-numeric: tabular-nums;   /* číslice rovnako široké, čas neskáče */
}

#running-minutes, #total {
    margin: 0 0 16px;
    font-size: 17px;
    font-weight: 600;
    text-align: center;
    color: var(--muted);
}

#pause {
    background: var(--soft);
    color: var(--ink);
}

button:disabled {
    opacity: 0.5;
}
```

## Časť C: správanie (`app.js`)

Načítanie C++, daj ho na začiatok súboru:

```js
const startButton = document.querySelector("#start");
let session = null;

createTrueSpan().then((module) => {
    session = new module.Session();
    startButton.disabled = false;
});
```

`let` je premenná, ktorá sa môže zmeniť, `const` sa nemôže. `then` znamená „keď sa to načíta, sprav toto“.

Potom doplň:

- `formatTime(seconds)` vráti text `minúty:sekundy`, napríklad 65 → `1:05`. Pomôže `Math.floor` a `String(x).padStart(2, "0")`.
- `updateTime()` vypíše do `#time` aktuálny čas zo `session.seconds()` a na tlačidlo „Pause“ alebo „Resume“ podľa `session.isPaused()`.
- **Start** zavolá `session.start(title, minutes)`. Hodnota z poľa je text, na číslo ju zmeníš cez `Number(...)`. Potom raz zavolaj `updateTime()` a spusti opakovanie `timer = setInterval(updateTime, 1000)`.
- **Pause** podľa stavu zavolá `pause()` alebo `resume()` a hneď obnoví čas.
- **Finish** zastaví opakovanie cez `clearInterval(timer)`, ukončí blok a do `#total` vypíše súčet.

`setInterval` čas nepočíta, len každú sekundu prekreslí číslo. Čas počíta C++ zo začiatku bloku, preto sedí aj po tom, čo telefón zhasne a stránka chvíľu stojí.

## Skontroluj

- [ ] Čas beží po sekundách.
- [ ] Počas pauzy stojí a po Resume pokračuje tam, kde prestal.
- [ ] Start a hneď Finish nespôsobí chybu v Console.
- [ ] Po dvoch blokoch sedí súčet.
- [ ] Zhasni iPhone na minútu a odomkni ho. Čas poskočí o tú minútu.
- [ ] `ctest --test-dir build` stále prejde, 9 testov.

Keď stránku zavrieš alebo obnovíš, bloky sa zatiaľ stratia. Ukladanie príde v ďalšom zadaní.

## Na zamyslenie

Odpovede napíš do popisu pull requestu.

1. Prečo most vracia `int` a nie `std::chrono::seconds`?
2. Čo by sa pokazilo, keby JavaScript každú sekundu len pripočítal 1?
3. Prečo sme `FocusSession` nemuseli kvôli telefónu vôbec meniť?
