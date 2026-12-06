# Prüfungsfragen 19 — Cinema Seat Allocation

## Ziel

Sitzplatz-Belegung im Kino: drei Teilaufgaben rund um **zusammenhängende
freie Plätze** in einer Sitzreihe (`true` = belegt).

## Aufgabe

In `functions.h` sind drei Funktionen vorgegeben:

1. `is_valid_allocation(booked_seats, start_seat, num_seats)` — sind
   die `num_seats` Plätze ab `start_seat` alle frei?
   `[0,0,0,1], 0, 3 -> true`, `[0,0,1], 1, 2 -> false`
2. `number_of_valid_allocations(booked_seats, num_seats)` — wie viele
   Startplätze für einen Block dieser Größe gibt es?
   `[0,1,0,0,0,0], 2 -> 3` (Starts bei 2, 3 und 4)
3. `max_number_of_groups(booked_seats, num_seats)` — wie viele
   Gruppen dieser Größe passen maximal in die Reihe (Blöcke werden nicht
   überlappend platzieren)?
   `[0,0,0,1], 2 -> 1`, `[0,1,0,0,0,0,0], 2 -> 2`

Der Harness (fertig, non-interaktiv) liest: Teilaufgabe (`a`/`b`/`c`),
Sitzreihe (`n` gefolgt von `n` Werten), bei `a` zusätzlich den
Startplatz, dann `num_seats` — und bei `a` am Ende `0`/`1`, ob weitere
Anfragen folgen.

**Eingabe** (Beispiel):

```
b
6 0 1 0 0 0 0
2
```

**Ausgabe** (Beispiel):

```
number_of_valid_allocations = |3|
```

## Hinweise

- Teilaufgabe a: einfach ablaufen — irgendein belegter Platz → `false`.
- Teilaufgabe b: jeden Startplatz durchprobieren und a wiederverwenden.
- Teilaufgabe c: **Laufweise** zählen — so lange freie Plätze in Folge
  zählen; reicht der Lauf für eine Gruppe, Gruppe buchen ("virtuell
  belegen") und den Laufzähler auf 0 zurücksetzen.
- Bei Teilaufgabe a die Eingabe `0`/`1` nach dem Ergebnis nicht
  vergessen (siehe Beispieltests in `tests/`).

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/19`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/19`
