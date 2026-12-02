# Prüfungsfragen 27 — Permutations

## Ziel

Rekursions-Klassiker mit `std::set`: Permutationen erzeugen — ohne,
mit genau oder mit bis zu `reps` Wiederholungen. Für die Varianten mit
Wiederholung ist die Klasse `Alphabet` gegeben (die Buchstaben zählt).

## Aufgabe

In `task.hpp` sind drei Funktionen vorgegeben:

1. `permutations(letters)` — alle Permutationen **ohne** Wiederholung
   `"ab" ~~> {"ab", "ba"}`
2. `permutations_exact_reps(letters, reps)` — alle Zeichenketten, in
   denen jeder Buchstabe **genau** `reps`-mal vorkommt
   `"bc", 2 ~~> {"bbcc", "bcbc", "bccb", "cbbc", "cbcb", "ccbb"}`
3. `permutations_reps(letters, reps)` — alle Zeichenketten mit **bis
   zu** `reps` Wiederholungen (nicht leer)
   `"a", 3 ~~> {"a", "aa", "aaa"}`

Der Harness (fertig) liest die Variante (`perms`/`exact`/`reps`), den
Buchstabenstring und (bei exact/reps) `reps`, und gibt die Menge aus
(`std::set` ist sortiert — die Ausgabe ist alphabetisch).

**Eingabe** (Beispiel):

```
exact
bc
2
```

**Ausgabe** (Beispiel):

```
| bbcc bcbc bccb cbbc cbcb ccbb |
```

## Hinweise

- Grundmuster Rekursion: für jede Position einen (noch verfügbaren)
  Buchstaben wählen, ihn "herausnehmen", weiter rekursiv, dann
  zurückgeben (**Backtracking**).
- Die gegebene Klasse `Alphabet` macht das Buchstaben-Zählen:
  `Alphabet(letters, reps)` anlegen, mit `is_available(c)` prüfen,
  mit `take_out(c)` entnehmen und `give_back(c)` zurückgeben —
  `is_empty()` zeigt, wann eine Zeichenkette fertig ist.
- Ohne Wiederholung / genau reps: erst am Ende (leeres Alphabet)
  einfügen. Bis zu reps: **jede** nicht-leere Zwischenzeichenkette
  einfügen und trotzdem weiterbauen.
- Rückgabe in `std::set<std::string>` kümmert sich selbst um Sortierung
  und Dubletten.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/27`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/27`
