# Prüfungsfragen 20 — Maximum Mountain Picture

## Ziel

Die berühmte "größtes Rechteck im Histogramm"-Aufgabe in Prüfungsform:
das größte **rechteckige Bergfoto** finden.

## Aufgabe

In `area.hpp` sind vier Funktionen vorgegeben:

1. `look_left(position, mountain)` — wie viele Kacheln **unmittelbar
   links** von `position` sind mindestens gleich hoch?
2. `look_right(position, mountain)` — dasselbe rechts.
3. `mountain_area(position, mountain)` — Fläche des größten Rechtecks
   **um diese Position** mit Höhe `mountain[position]`:
   `höhe * (1 + links + rechts)`
4. `max_mountain_area(mountain)` — Maximum über alle Positionen

Beispiel `2 1 5 6 2 3`: bei Position 2 (Höhe 5) geht es links bis zum
1er und rechts über die 6er-Kachel → Fläche `5 * 3 = 15`? Nein — die 6
ist **höher**, zählt also mit (mindestens gleich hoch!), links stoppt
die 1: Fläche `5 * (1 + 0 + 1) = 10` — und das ist hier das Maximum.

Der Harness (fertig, mit Aufforderungstexten) liest die Höhen in
**einer Zeile**, dann `L`/`R`/`A` (+ Index) oder `M`.

**Eingabe** (Beispiel):

```
2 1 5 6 2 3
M
```

**Ausgabe** (Beispiel):

```
Maximum area: |10|
```

## Hinweise

- `look_left/right`: vom Index aus laufen, solange die Kachel **mindestens
  gleich hoch** ist — beim ersten tieferen Nachbarn stoppen.
- `mountain_area` darf (soll!) 1 und 2 wiederverwenden.
- `max_mountain_area`: alle Positionen durchprobieren.
- Randfälle: ein einziger Berg → Fläche = seine Höhe.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/20`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/20`
