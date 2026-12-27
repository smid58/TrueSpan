# Zadanie 5: Prvý spustiteľný program

Na konci tohto zadania spustíš TrueSpan v termináli, zadáš, na čom chceš pracovať, a uvidíš svoj čistý čas.

Logiku a obrazovku držíme oddelene. Trieda `FocusSession` vie všetko o prebiehajúcej práci, ale nič nevypisuje. Program v `main.cpp` len číta príkazy a vypisuje. Aplikácia pre iPhone neskôr použije tú istú triedu a vymení iba obrazovku.

## Časť A: FocusSession

Súbory `include/truespan/FocusSession.h` a `src/FocusSession.cpp`. Trieda drží kalendár a pamätá si, ktorý blok práve beží. Aktuálny čas si nezisťuje sama, vždy ho dostane ako parameter `now`, aby sa dala testovať.

- `start(title, planned, now)` vytvorí blok od `now` s dĺžkou `planned` (`std::chrono::minutes`) a spustí ho. Ak už nejaký beží, vyhodí `std::logic_error`. Ak sa blok nedá vytvoriť, nič sa nezmení.
- `isRunning()` povie, či nejaký blok beží.
- `current()` vráti bežiaci blok, dá sa cez neho meniť checklist.
- `effectiveTimeSoFar(now)` vráti čistý čas od začiatku bloku po `now`. Beží ďalej aj po plánovanom konci, kým blok neukončíš.
- `finish(now)` blok ukončí a vráti jeho čistý čas.
- `calendar()` vráti kalendár len na čítanie.
- `totalEffectiveTime()` vráti súčet čistého času všetkých blokov v kalendári.

`current`, `effectiveTimeSoFar` a `finish` vyhodia `std::logic_error`, ak nič nebeží.

## Časť B: prestávky

Prestávka zatiaľ nahrádza rušenie, ktoré bude neskôr hlásiť iPhone.

- `pause(now)` začne prestávku a `resume(now)` ju ukončí a uloží medzi vyrušenia.
- `isPaused()` povie, či prestávka práve trvá.
- Počas prestávky čistý čas stojí.
- `finish(now)` ukončí aj prebiehajúcu prestávku.

`pause` bez bežiaceho bloku alebo počas prestávky vyhodí `std::logic_error`. Rovnako `resume`, ak žiadna prestávka netrvá.

## Časť C: program

Súbor `app/main.cpp`. Program sa opýta „What do I want to work on?“ a na počet minút, spustí blok a potom číta príkazy:

| Príkaz | Čo spraví |
|---|---|
| `add <text>` | pridá úlohu do checklistu |
| `done <číslo>` | označí úlohu ako hotovú, čísluje sa od 1 |
| `pause`, `resume` | začne a ukončí prestávku |
| `status` | vypíše úlohy a doterajší čistý čas |
| `finish` | ukončí blok a vypíše jeho čistý čas |

Po `finish` sa opýta znova. Prázdna odpoveď program ukončí a vypíše súčet za všetky bloky. Chybný vstup program nesmie zhodiť, vypíše sa len správa.

## Postup

```sh
git fetch
git switch focus-session
mkdir -p app
touch include/truespan/FocusSession.h src/FocusSession.cpp app/main.cpp
cmake -S . -B build
```

Časti skúšaj po jednej a po každej sprav commit:

```sh
cmake --build build --target test_focus_session && ./build/test_focus_session
cmake --build build --target test_pauses && ./build/test_pauses
cmake --build build --target truespan && ./build/truespan
```

## Na zamyslenie

Odpovede napíš do popisu pull requestu.

1. Prečo `FocusSession` dostáva čas ako parameter a nepýta sa naň systému sama?
2. Prečo `FocusSession` nič nevypisuje cez `std::cout`?
3. Kedy použiť `std::logic_error` a kedy `std::invalid_argument`?
