# Zadanie 2: Checklist a WorkBlock

Blok práce má názov, čas a zoznam úloh. Čas už máš hotový v `TimeInterval`, teraz ho použiješ ako súčiastku.

Všetko patrí do menného priestoru `truespan`. Hlavičky daj do `include/truespan/`, zdrojové súbory do `src/`.

## Časť A: Checklist

Súbory `Checklist.h` a `Checklist.cpp`.

`ChecklistItem` je jednoduchá `struct` s položkami `std::string text` a `bool done`, na začiatku `false`.

Trieda `Checklist` si položky drží v `std::vector<ChecklistItem>`:

- `add(text)` pridá nehotovú položku. Pri prázdnom texte vyhodí `std::invalid_argument`.
- `setDone(index, done)` označí položku ako hotovú alebo nehotovú. Pri neplatnom indexe vyhodí `std::out_of_range`.
- `size()` a `doneCount()` vrátia počet všetkých a počet hotových položiek ako `std::size_t`.
- `isComplete()` povie, či sú hotové všetky. Prázdny zoznam hotový nie je.
- `items()` vráti položky len na čítanie.

## Časť B: WorkBlock

Súbory `WorkBlock.h` a `WorkBlock.cpp`.

- `WorkBlock(title, interval)` vyhodí `std::invalid_argument`, ak je názov prázdny.
- `title()` a `interval()` vrátia názov a čas.
- `checklist()` bude v dvoch verziách: jedna dovolí zoznam meniť, druhá je `const` a dovolí ho iba čítať.
- `collidesWith(other)` povie, či sa dva bloky časovo prekrývajú.
- `moveTo(interval)` presunie blok na iný čas. Názov a zoznam ostanú.

## Postup

```sh
git fetch
git switch work-block
touch include/truespan/Checklist.h src/Checklist.cpp
touch include/truespan/WorkBlock.h src/WorkBlock.cpp
cmake -S . -B build
```

Časť A sa dá zostaviť a otestovať samostatne:

```sh
cmake --build build --target test_checklist
./build/test_checklist
```

Keď prejde, sprav commit a pokračuj časťou B. Na konci spusti všetko:

```sh
cmake --build build
ctest --test-dir build --output-on-failure
```

## Na zamyslenie

Odpovede napíš do popisu pull requestu.

1. Prečo `items()` vracia `const std::vector<ChecklistItem>&`, a nie kópiu alebo obyčajnú referenciu?
2. Prečo musí byť `m_interval` nastavený v inicializačnom zozname konštruktora `WorkBlock`?
3. `WorkBlock` obsahuje `TimeInterval`. Prečo z neho radšej nededí?
