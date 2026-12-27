# Zadanie 8: Ukladanie

Teraz sa po zavretí stránky všetko stratí. Na konci tohto zadania zavrieš stránku, o hodinu ju otvoríš a blok stále beží aj s prestávkou a úlohami.

## Ako to bude fungovať

```
FocusSession  →  save()  →  text  →  pamäť prehliadača
FocusSession  ←  load()  ←  text  ←  pamäť prehliadača
```

C++ premení celý stav na obyčajný text a vie ho z neho znova postaviť. JavaScript ten text len odloží do `localStorage`, malej pamäte, ktorú má každá stránka v prehliadači.

## Formát

```
truespan 1
block 1000 1600 "Linear algebra"
finished 1300
task 1 "Read chapter 2"
task 0 "Exercises"
block 2000 2300 "Read \"Dune\""
running
pause 1100 1160
paused 2050
```

| Riadok | Význam |
|---|---|
| `truespan 1` | verzia formátu, vždy prvý riadok |
| `block <začiatok> <koniec> "<názov>"` | plánovaný blok |
| `finished <čas>` | blok nad ním je ukončený |
| `task <0 alebo 1> "<text>"` | úloha bloku nad ním, 1 je hotová |
| `running` | blok nad ním práve beží |
| `pause <začiatok> <koniec>` | skončená prestávka |
| `paused <začiatok>` | prestávka, ktorá ešte trvá |

Časy sú sekundy od 1. 1. 1970. `finished`, `task` a `running` patria vždy k poslednému bloku nad nimi, preto nepotrebujeme ukladať čísla blokov.

## Časť A: `save`

Do `FocusSession` pridaj:

```cpp
std::string save() const;
```

- Bloky idú v poradí z `idsByStart()`. Pri každom bloku najprv `block`, potom `finished`, úlohy a `running`, ak sa ho týkajú.
- Za blokmi idú všetky `pause` a nakoniec `paused`.
- Text skladaj do `std::ostringstream` (`#include <sstream>`). Zapisuje sa doň ako do `std::cout` a `.str()` vráti výsledok.
- Číslo z času dostaneš cez `time.time_since_epoch().count()`. Oplatí sa naň malá pomocná funkcia.
- Texty vypisuj cez `std::quoted(text)` (`#include <iomanip>`). Pridá úvodzovky a ošetrí tie, ktoré sú vnútri textu.

```sh
cmake -S . -B build
cmake --build build --target test_save && ./build/test_save
```

## Časť B: `load`

```cpp
void load(const std::string &data);
```

- Nahradí celý stav tým, čo je v texte.
- Poškodený text odmietne cez `std::invalid_argument` a **pôvodný stav nechá nedotknutý**. Poškodený je zlý prvý riadok, neznáme slovo, chýbajúce alebo zlé číslo, a `finished`, `task` či `running` bez bloku.
- Čítaj z `std::istringstream`: `in >> slovo` prečíta ďalšie slovo, `in >> std::quoted(text)` text v úvodzovkách. Je to podobné ako príkazy v `main.cpp`.
- Čas z čísla vyrobíš cez `TimePoint{std::chrono::seconds{number}}`.

**Ako nechať pôvodný stav nedotknutý:** nečítaj rovno do seba. Vytvor si nový `FocusSession loaded;`, naplň ten a až keď všetko prešlo, na konci sprav `*this = loaded;`. Ak cestou vznikne výnimka, k poslednému riadku sa program nedostane.

```sh
cmake --build build --target test_load && ./build/test_load
```

## Časť C: stránka

**Most `app/web.cpp`:** pridaj metódy a zapíš ich do `EMSCRIPTEN_BINDINGS`.

- `save()` a `load(data)`
- `isRunning()`
- `title()`: názov bežiaceho bloku
- `plannedMinutes()`: jeho plánovaná dĺžka v minútach. Pomôže `std::chrono::duration_cast<std::chrono::minutes>(...)`.

**`app.js`:**

- `saveSession()` uloží text: `localStorage.setItem("truespan", session.save())`. Zavolaj ju po Start, Pause, Resume aj Finish.
- `loadSession()` ho prečíta cez `localStorage.getItem("truespan")`. Ak nič uložené nie je, vráti `null`. Načítanie daj do `try` a `catch`, aby poškodený text nezastavil stránku.
- Prepnutie na bežiaci blok je teraz vo funkcii pre Start. Presuň ho do funkcie `showRunning()`, lebo ho treba aj pri otvorení stránky, keď blok beží.
- Pri otvorení stránky, hneď ako vznikne `session`: načítaj uložený stav a ak `session.isRunning()`, zavolaj `showRunning()`.

Preklad: `cmake --build build-web --target truespan_web`

## Skontroluj

- [ ] `ctest --test-dir build` prejde, 11 testov.
- [ ] Spusti blok, zavri kartu, otvor ju znova. Blok beží a započítal aj čas, keď bola stránka zavretá.
- [ ] To isté počas prestávky: čas stojí a na tlačidle je Resume.
- [ ] Po Finish a F5 súčet ostane.
- [ ] V Console zadaj `localStorage.setItem("truespan", "blbost")` a daj F5. Stránka sa otvorí a dá sa spustiť nový blok.

Stránka v Safari a ikona na ploche iPhonu majú každá vlastnú pamäť, takže bloky z jednej v druhej neuvidíš.

## Na zamyslenie

Odpovede napíš do popisu pull requestu.

1. Prečo je na začiatku textu číslo verzie?
2. Prečo `load` napĺňa nový objekt a nie rovno seba?
3. Prečo ukladáme začiatok prestávky a nie počet odpracovaných sekúnd?
