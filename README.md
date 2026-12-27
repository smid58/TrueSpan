# TrueSpan

Application for calendar and tracking productivity.

Kalendárová aplikácia, ktorá meria, koľko času z naplánovaného bloku si sa naozaj sústredil.

Jadro je v C++20. Webová verzia do telefónu vzniká v priečinku `web/`. Simulácie v Pythone a aplikácia pre iPhone pribudnú neskôr.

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

Webová verzia, potrebuje [Emscripten](docs/07-web-core.md):

```sh
emcmake cmake -S . -B build-web
cmake --build build-web --target truespan_web
python3 -m http.server 8000 -d web
```

Potom otvor `http://localhost:8000`.

Zadania sú v priečinku `docs/`.
