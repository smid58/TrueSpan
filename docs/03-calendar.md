# Zadanie 3: Calendar

Kalendár drží všetky bloky práce. Prekrytie nezakazuje, lebo krátky telefonát môže prebehnúť počas dlhšieho bloku. Vie však povedať, ktoré bloky sa prekrývajú, a aplikácia podľa toho používateľa upozorní.

Súbory `include/truespan/Calendar.h` a `src/Calendar.cpp`, menný priestor `truespan`.

## Identifikátor bloku

Bloky sa budú presúvať a mazať, takže poradie vo vektore by sa stále menilo. Každý blok preto dostane pri pridaní číslo, ktoré sa už nikdy nezmení ani nepoužije znova. Nad triedu napíš `using BlockId = std::size_t;`.

Bloky si ulož do `std::map<BlockId, WorkBlock>` a vedľa neho si pamätaj číslo pre ďalší blok.

## Časť A

- `add(block)` pridá blok a vráti jeho `BlockId`. Pridá ho aj vtedy, keď sa prekrýva s iným.
- `size()` vráti počet blokov.
- `at(id)` vráti blok. Budú dve verzie, na zmenu a na čítanie, ako pri `WorkBlock::checklist()`.
- `conflictsOf(id)` vráti `std::vector<BlockId>` ostatných blokov, ktoré sa s daným prekrývajú.

## Časť B

- `move(id, interval)` presunie blok na iný čas.
- `remove(id)` blok zmaže.
- `idsByStart()` vráti čísla všetkých blokov zoradené podľa začiatku. Pri rovnakom začiatku ide skôr menšie číslo.
- `unfinishedAt(now)` vráti čísla blokov, ktoré sa v čase `now` už skončili a majú v zozname aspoň jednu nehotovú položku. Blok bez položiek sem nepatrí.

Všetky metódy, ktoré dostanú `id`, vyhodia pri neznámom čísle `std::out_of_range`.

## Postup

```sh
git fetch
git switch calendar
touch include/truespan/Calendar.h src/Calendar.cpp
cmake -S . -B build
cmake --build build && ctest --test-dir build --output-on-failure
```

Pri časti A si v `tests/test_calendar.cpp` dočasne zakomentuj všetko od `// Part B` po posledný `assert` a riadok s `idsByStart()` na začiatku. Pred commitom test vráť do pôvodného stavu.

## Na zamyslenie

Odpovede napíš do popisu pull requestu.

1. Prečo `std::map` s číslom bloku, a nie `std::vector` a index?
2. Akú zložitosť má `conflictsOf` pre `n` blokov? A akú by malo nájdenie všetkých kolízií v kalendári, keby si ju zavolal pre každý blok?
3. Keby boli bloky zoradené podľa začiatku, dalo by sa hľadanie kolízií zrýchliť? Stačí nápad.
