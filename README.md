# TrueSpan

Application for calendar and tracking productivity.

Kalendárová aplikácia, ktorá meria, koľko času z naplánovaného bloku si sa naozaj sústredil.

Jadro je v C++20. Simulácie v Pythone a aplikácia pre iPhone pribudnú neskôr.

## Zostavenie a testy

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Spustenie

```sh
./build/truespan
```

Zadania sú v priečinku `docs/`.
