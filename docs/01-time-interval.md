# Zadanie 1: TimeInterval

Blok práce aj vyrušenie sú úseky času. Trieda `TimeInterval` bude základ, na ktorom postavíme všetko ostatné.

## Čo napísať

Vytvor `include/truespan/TimeInterval.h` a `src/TimeInterval.cpp`. Všetko patrí do menného priestoru `truespan`.

- `TimePoint` je iný názov pre `std::chrono::sys_seconds`.
- `TimeInterval(start, end)` vyhodí `std::invalid_argument`, ak `end` nie je neskôr ako `start`.
- `start()`, `end()` a `duration()` vrátia začiatok, koniec a dĺžku.
- `contains(t)` povie, či okamih `t` patrí do intervalu.
- `overlaps(other)` povie, či majú intervaly spoločný čas.
- `intersection(other)` vráti `std::optional<TimeInterval>`, prázdny, ak spoločný čas nemajú.

Interval je polootvorený: začiatok doň patrí, koniec nie. Bloky 9:00–11:00 a 11:00–12:00 sa teda neprekrývajú.

## Postup v gite

1. `git switch -c time-interval`
2. Napíš triedu. Commitni vždy, keď funguje ďalší kúsok, napríklad `git commit -m "Add TimeInterval construction"`.
3. Pred každým commitom si pozri `git status` a `git diff`.
4. Keď testy prejdú: `git push -u origin time-interval` a na GitHube otvor pull request.

Kým hlavička a zdrojový súbor neexistujú, projekt sa nezostaví. To je v poriadku.

## Na zamyslenie

Odpovede napíš do popisu pull requestu.

1. Ktoré metódy majú byť `const` a prečo?
2. Prečo je polootvorený interval pre kalendár praktickejší ako uzavretý?
3. Dá sa `overlaps` napísať jedinou podmienkou, bez rozoberania prípadov?
