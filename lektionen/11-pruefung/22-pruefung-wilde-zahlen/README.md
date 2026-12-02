# Prüfungsfragen 22 — Weird Numbers

## Ziel

Ein "schrages" Zahlsystem: gültig ist die `1` und jede **Potenz** der
Basiszahlen. Drei Teilaufgaben mit `std::set`.

## Aufgabe

In `functions.h` sind drei Funktionen vorgegeben:

1. `compute_valid_numbers(bases, max_val)` — Menge aller gültigen
   Zahlen: die `1` plus jede Potenz `b, b², b³, …` jeder Basis
   `b > 1`, solange sie `max_val` nicht überschreitet
   (z. B. Basen 2 und 3 bis 100: `{1, 2, 3, 4, 8, 9, 16, 27, 32, 64, 81}`)
2. `round_up(value, valid_numbers)` — die kleinste gültige Zahl,
   die **>= value** ist
3. `add(a, b, max_val, valid_numbers)` — die "schrage Addition":
   erst normal addieren, dann auf die nächste gültige Zahl **aufrunden**
   (bei den Tests ist `a + b` selbst schon gültig)

Der Harness (fertig) liest die Teilaufgabe (`valid`/`round`/`add`) und
gibt `result = |…|` aus — bei `valid` als aufsteigende Liste der Menge.

**Eingabe** (Beispiel):

```
valid
2
2 3
100
```

**Ausgabe** (Beispiel):

```
result = |1 2 3 4 8 9 16 27 32 64 81|
```

## Hinweise

- `std::set` ist **sortiert** und Dubletten-frei — einfach `insert` benutzen
  (steht auch als Tipp im Original-Skelett).
- Für `round_up` gibt es in `std::set` genau die passende Funktion:
  `lower_bound(value)` liefert einen Iterator auf die erste Zahl >= value.
- Potenzen berechnen: von der Basis loslaufen und multiplizieren, bis
  `max_val` überschritten ist. Basen `0` und `1` überspringen (Endlosschleife!).

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/22`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/22`
