# Prüfungsfragen 13 — Product of Odd Elements

## Ziel

Wie Prüfungsfragen 12, aber statt zu zählen wird das **Produkt aller
ungeraden Elemente** gebildet.

## Aufgabe

In `functions.h` ist `product_odd_elements` vorgegeben:

- **PRE:** `values` ist ein nicht-leerer Vektor von nicht-negativen Zahlen
- **POST:** liefert das Produkt aller ungeraden Elemente;
  **kein** ungerades Element → `1` (neutrales Element der Multiplikation)
  - `[1, 2, 3, 4, 5] ~~> 15`
  - `[2, 2, 4, 4] ~~> 1`

Der Harness (fertig) liest Zahlen bis `-1` und gibt
`product_odd_elements = |<Produkt>|` aus.

**Eingabe** (Beispiel):

```
1 2 3 4 5 -1
```

**Ausgabe** (Beispiel):

```
product_odd_elements = |15|
```

## Hinweise

- Merker mit `1` starten (nicht mit `0`!).
- Auch die leere Liste liefert `1`.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/13`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/13`
