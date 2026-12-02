# Prüfungsfragen 23 — Max Sum in Sliding Window

## Ziel

Iteratoren-Prüfungsaufgabe: das Maximum der **gleitenden
Fenster-Summen** — Fenster fangen bei `begin + k*window_slide` an und
fassen bis zu `window_size` Elemente.

## Aufgabe

In `functions.h` ist `max_sliding_window` vorgegeben:

- **PRE:** `[begin, end)` ist ein gültiger Iteratorbereich (evtl. leer);
  `window_size >= 1`, `window_slide >= 1`; Iteratoren unterstützen
  `<` und `+`
- **POST:** Maximum der Summen aller Fenster, die an den Positionen
  `begin + k*window_slide` starten; das letzte Fenster darf **kleiner**
  als `window_size` sein, wenn es über das Ende hinausliefe;
  leerer Bereich → `INT_MIN`
  - `[1, 2, 3, 4]`, Größe 3, Schritt 1 ~~> 9 (Fenster `[2, 3, 4]`)
  - `[1, 2, 3, 4]`, Größe 3, Schritt 2 ~~> 7
  - `[1, 2, 3, 4]`, Größe 2, Schritt 2 ~~> 7

Der Harness (fertig) liest Größe und Schritt, dann eine Zeile mit
Zahlen, und gibt `max_sliding_window = |…|` aus.

**Eingabe** (Beispiel):

```
3 1
1 2 3 4
```

**Ausgabe** (Beispiel):

```
max_sliding_window = |9|
```

## Hinweise

- Schleife über die Fensterstarts: `begin + k * window_slide < end`.
- Im Fenster: von dort bis `min(start + window_size, end)` summieren.
- Merker mit `INT_MIN` starten (auch für den leeren Bereich das
  richtige Ergebnis!).
- Negative Zahlen: das Maximum kann trotzdem negativ sein — Merker
  daher **nicht** mit 0 initialisieren.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/23`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/23`
