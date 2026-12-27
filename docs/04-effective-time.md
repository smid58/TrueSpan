# Zadanie 4: Čistý čas

Srdce TrueSpan: z bloku a zoznamu vyrušení spočítaš, koľko času ostalo na prácu. Každá časť má vlastný test, takže ich môžeš robiť po jednej.

## Časť A: výpočet

Súbory `include/truespan/EffectiveTime.h` a `src/EffectiveTime.cpp`. Trieda tu nie je potrebná, stačia dve voľné funkcie v mennom priestore `truespan`:

- `mergeIntervals(intervals)` dostane `std::vector<TimeInterval>` v ľubovoľnom poradí a vráti ho zoradený podľa začiatku. Intervaly, ktoré sa prekrývajú alebo dotýkajú, spojí do jedného.
- `effectiveTime(block, interruptions)` vráti `std::chrono::seconds`: dĺžku bloku bez vyrušení. Počíta sa len tá časť vyrušenia, ktorá je vnútri bloku, a žiadna minúta sa neodpočíta dvakrát.

```
blok:       |====================|
vyrušenia:     |====|     |===|
                  |===|
spojené:       |======|   |===|
```

## Časť B: ukončenie bloku skôr

Rozšír `WorkBlock`:

- `finish(when)` si zapamätá, kedy si blok naozaj skončil. Čas musí byť po začiatku, inak vyhodí `std::invalid_argument`. Môže byť aj po plánovanom konci, lebo blok sa dá pretiahnuť.
- `isFinished()` povie, či bol blok ukončený.
- `activeInterval()` vráti čas od začiatku po ukončenie. Ak blok ukončený nebol, vráti celý plánovaný čas.
- `interval()` ostáva plánom a nemení sa.
- `moveTo(interval)` ukončenie zruší, lebo presunutý blok ešte len bude.

## Časť C: kto dostane minúty

Pridaj do `Calendar` metódu `effectiveTimeOf(id, interruptions)`, ktorá vráti čistý čas bloku.

Keď sa bloky prekrývajú, minúty patria tomu, ktorý **začal neskôr**. Pri rovnakom začiatku tomu s väčším číslom. Telefonát o 10:00 teda vezme čas učeniu od 9:00. Keď ho ukončíš po štyroch minútach, zvyšok sa vráti učeniu.

Všade tu používaj `activeInterval()`. Neznáme číslo vyhodí `std::out_of_range`.

## Postup

```sh
git fetch
git switch effective-time
touch include/truespan/EffectiveTime.h src/EffectiveTime.cpp
cmake -S . -B build
```

Test jednej časti spustíš takto, názvy sú `test_effective_time`, `test_finish_block` a `test_calendar_time`:

```sh
cmake --build build --target test_effective_time && ./build/test_effective_time
```

Po každej časti sprav commit. Na konci spusti všetko:

```sh
cmake --build build && ctest --test-dir build --output-on-failure
```

## Na zamyslenie

Odpovede napíš do popisu pull requestu.

1. Akú zložitosť má `mergeIntervals` pre `n` intervalov a ktorá časť ju určuje?
2. Prečo nestačí od dĺžky bloku odčítať súčet dĺžok všetkých vyrušení?
3. Prečo sú `mergeIntervals` a `effectiveTime` voľné funkcie, a nie metódy triedy `Calendar`?
