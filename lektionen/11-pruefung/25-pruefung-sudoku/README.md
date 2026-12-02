# Prüfungsfragen 25 — Extended Sudoku

## Ziel

Ein n²×n²-Sudoku-Brett mit drei Prüfregeln — Arbeit mit
**2D-Vektoren** und Boxen.

## Aufgabe

In `tasks.cpp` sind drei Funktionen vorgegeben (Brett:
`std::vector<std::vector<int>>`, `0` = leere Zelle, gültige Werte
1 bis n²):

1. `check_all_rows(n, board)` — jede Zeile enthält keine Zahl doppelt
2. `check_antidiag(n, board)` — die **Nebendiagonale** (oben rechts
   nach unten links: Zellen `(r, n²-1-r)`) keine Zahl doppelt
3. `check_all_subboxes(n, board)` — jede der n² **n×n-Boxen** keine
   Zahl doppelt

Der Harness (fertig) liest: Anzahl Testfälle, dann je Brett
(Name `b1`–`b4` oder Größe + Zellen) und Regel
(`all`/`row`/`box`/`antidiag`) und gibt `|Yes|`/`|No|` aus.
Die beigelegten Bretter `b1` (erfüllt alles) und `b2` (verletzt alles)
dienen als Kontrolle.

**Eingabe** (Beispiel):

```
1
b2
row
```

**Ausgabe** (Beispiel):

```
|No|
```

## Hinweise

- Für "keine Dublette" ein `seen`-Feld der Größe n²+1 verwenden:
  `0` (leer) überspringen, sonst: war die Zahl schon da → `false`.
- Nebendiagonale: bei Zeile `r` gehört Spalte `n² - 1 - r` dazu.
- Boxen: drei ineinander geschachtelte Schleifenpaare — Box (br, bc)
  umfasst Zeilen `br*n … br*n+n-1` und Spalten `bc*n … bc*n+n-1`.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/25`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/25`
