# Zadanie 6: Prvá stránka v telefóne

Na konci tohto zadania otvoríš TrueSpan na svojom iPhone, napíšeš, na čom chceš pracovať, a stlačíš tlačidlo.

Čas ešte nemeriame. To už vie tvoje C++ a pripojíme ho v ďalšom zadaní. Teraz ide len o obrazovku.

## Z čoho sa skladá stránka

| Súbor | Úloha |
|---|---|
| `web/index.html` | čo na stránke je: nadpis, polia, tlačidlo |
| `web/style.css` | ako to vyzerá: farby, veľkosti, medzery |
| `web/app.js` | čo sa stane, keď niekto niečo stlačí |

## Časť A: obsah (`index.html`)

Kostra, z ktorej začni:

```html
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="utf-8">
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <title>TrueSpan</title>
    <link rel="stylesheet" href="style.css">
</head>
<body>
    <main>
        <!-- sem príde obsah -->
    </main>
    <script src="app.js"></script>
</body>
</html>
```

Riadok s `viewport` hovorí telefónu, aby stránku neukázal zmenšenú ako na počítači.

Do `<main>` daj dve časti. Naraz bude vidieť vždy len jedna.

**Formulár** `<form id="start-form">`:
- nadpis `<h1>` s otázkou „What do I want to work on?“,
- textové pole s `id="title"`,
- číselné pole s `id="minutes"`, najmenej 1,
- tlačidlo „Start“.

Ku každému poľu patrí popis `<label for="...">`. Obe polia sú povinné, na to má HTML atribút `required`.

Začiatok formulára, pole na minúty doplň podobne:

```html
<form id="start-form">
    <h1>What do I want to work on?</h1>

    <label for="title">Task</label>
    <input id="title" type="text" required>

    <!-- sem pridaj minúty: type="number", min="1" -->

    <button>Start</button>
</form>
```

**Bežiaci blok** `<section id="running" hidden>`:
- nadpis `<h2 id="running-title">`, zatiaľ prázdny,
- odsek `<p id="running-minutes">`, zatiaľ prázdny,
- tlačidlo `<button id="finish" type="button">Finish</button>`.

Atribút `hidden` časť skryje.

## Časť B: správanie (`app.js`)

- Po odoslaní formulára sa formulár skryje a ukáže sa bežiaci blok s názvom a textom, napríklad „Planned: 25 min“.
- Názov zložený len z medzier sa neprijme.
- „Finish“ vráti prázdny formulár.

Prvky nájdeš cez `document.querySelector("#title")`, na udalosti slúži `addEventListener`. Text vkladaj cez `textContent`, nie cez `innerHTML`.

Formulár po odoslaní normálne načíta stránku znova. Zabráni tomu `event.preventDefault()`.

## Časť C: vzhľad (`style.css`)

Vzhľad je na tebe, dodrž len toto:
- na šírke telefónu sa nič neposúva do strán,
- písmo v poliach má aspoň `16px`, inak iPhone stránku pri písaní priblíži,
- tlačidlá sú vysoké aspoň `44px`, aby sa dali pohodlne trafiť prstom,
- ak nejakému prvku s `hidden` nastavíš `display`, prestane byť skrytý. Pomôže `[hidden] { display: none !important; }`.

## Spustenie

Na počítači, z priečinka projektu:

```sh
python3 -m http.server 8000 -d web
```

V prehliadači otvor `http://localhost:8000`. Server zastavíš cez Ctrl+C.

**V telefóne:** počítač aj iPhone musia byť na tej istej Wi-Fi. Adresu počítača zistíš takto:

```sh
hostname -I
```

V Safari otvor `http://ADRESA:8000`, kde `ADRESA` je prvé číslo z výpisu. Potom Zdieľať → Pridať na plochu.

Stránka zatiaľ funguje, len kým na počítači beží server. Neskôr ju dáme na internet. Server púšťaj na domácej sieti, na školskej sa zariadenia často navzájom nevidia.

## Skontroluj

- [ ] Prázdny názov ani 0 minút sa nedajú odoslať.
- [ ] Názov z medzier sa neprijme.
- [ ] Po „Start“ vidíš názov a minúty, formulár je skrytý.
- [ ] Po „Finish“ je formulár späť a prázdny.
- [ ] Názov `<b>test</b>` sa zobrazí presne takto, nie tučným písmom.
- [ ] Na iPhone sa stránka neposúva do strán a pri písaní sa nepriblíži.

## Na zamyslenie

Odpovede napíš do popisu pull requestu.

1. Prečo používame `textContent` a nie `innerHTML`?
2. Prečo treba v `app.js` kontrolovať medzery, keď má pole `required`?
3. Prečo má byť meranie času v C++ a nie napísané znova v JavaScripte?
