# Prüfungsfragen 14 — Records

## Ziel

Prüfungsklassiker: **Rekorde zählen** — ein Element ist ein *Record*,
wenn es größer ist als alles, was davor kam.

## Aufgabe

In `functions.h` ist `count_records` vorgegeben:

- **PRE:** `values` ist ein (evtl. leerer) Vektor nicht-negativer Zahlen
- **POST:** liefert die Anzahl der Record-Elemente
  - `[3, 1, 4, 4, 5] ~~> 3` (Rekorde: 3, 4, 5)
  - `[5, 4, 3, 2, 1] ~~> 1` (nur die 5)
  - `[7, 7, 7, 7] ~~> 1` (nur die **erste** 7 — Gleichstand zählt nicht)
  - `[] ~~> 0`

Der Harness (fertig) liest Zahlen bis `-1` und gibt
`result = |<Anzahl>|` aus.

**Eingabe** (Beispiel):

```
3 1 4 4 5 -1
```

**Ausgabe** (Beispiel):

```
result = |3|
```

## Hinweise

- Ein Merker für den bisherigen Höchststand mitführen.
- Das **erste** Element ist immer ein Record.
- Gleichstand (`v == Merker`) ist **kein** neuer Record — strikt
  größer prüfen.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/14`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/14`
