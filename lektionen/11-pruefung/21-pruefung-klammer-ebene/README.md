# Prüfungsfragen 21 — Parenthesisation level

## Ziel

String-Aufgabe mit Klammer-Checkpoint: die **maximale
Klammerungstiefe** eines Strings bestimmen — oder `-1`, wenn die
Klammern nicht paarig sind.

## Aufgabe

In `functions.h` ist `paren_level` vorgegeben:

- **PRE:** ein String `s`
- **POST:** maximale Anzahl **gleichzeitig offener** Klammern mit
  passendem Gegenstück; jede verwaiste offene oder geschlossene
  Klammer → `-1`
  - `(())() ~~> 2`
  - `(x)y) ~~> -1` (letzte `)` ohne Partner)
  - `abc ~~> 0` (keine Klammern)
  - `( Hello ~~> -1` (offene Klammer bleibt offen)
  - `((()))x ~~> 3`

Der Harness (fertig) liest eine Zeile und gibt
`|parenthesisation level: <Wert>|` aus.

**Eingabe** (Beispiel):

```
((()))x
```

**Ausgabe** (Beispiel):

```
|parenthesisation level: 3|
```

## Hinweise

- Tiefe zählen: `(` → +1 (und Maximum nachziehen), `)` → −1.
- Tiefe fällt **unter 0** → sofort `-1`.
- Am Ende Tiefe ≠ 0 → `-1` (etwas blieb offen).
- Alle Zeichen, die keine Klammern sind, ignorieren.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/21`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/21`
