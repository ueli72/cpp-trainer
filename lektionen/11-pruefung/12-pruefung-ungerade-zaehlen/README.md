# Prüfungsfragen 12 — Number of Odd Elements

## Ziel

Prüfungsklassiker zum Aufwärmen: **ungerade Elemente zählen**.

## Aufgabe

In `functions.h` ist `count_odd_elements` vorgegeben:

- **PRE:** `values` ist ein nicht-leerer Vektor von Zahlen
- **POST:** liefert die Anzahl der ungeraden Elemente
  - `[1, 2, 3, 4, 5, 6, 7] ~~> 4`
  - `[2, 2, 4, 4, 6, 6] ~~> 0`

Der Harness (fertig) liest Zahlen bis `-1` und gibt
`count_odd_numbers = |<Anzahl>|` aus.

**Eingabe** (Beispiel):

```
1 2 3 4 5 6 7 -1
```

**Ausgabe** (Beispiel):

```
count_odd_numbers = |4|
```

## Hinweise

- Ungerade prüfen: `v % 2 == 1` (Werte sind hier nicht negativ).
- Leere Liste (direkt `-1`) → `0`.
- Rückgabetyp ist `unsigned int`.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/12`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/12`
