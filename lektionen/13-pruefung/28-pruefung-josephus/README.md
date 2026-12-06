# Prüfungsfragen 28 — Josephus Game

## Ziel

Der Josephus-Klassiker: Personen stehen im **Kreis** (zirkulär
verkettete Liste!), jede m-te wird entfernt. Baut direkt auf der
Ringliste aus Prüfungsfragen 09/10 auf.

## Aufgabe

In `tasks.hpp` sind vier Funktionen vorgegeben (Knoten: `struct Node`
mit `name` und `next`):

1. `get_names(head)` — alle Namen ab `head` in Kreisreihenfolge
2. `find_last(head)` — der Knoten, der auf `head` zeigt (der "letzte")
3. `add_name(head, name, p)` — `name` an Position `p` einfügen
   (`p == 0` ist der Kopf: dann **vor** dem Kopf einfügen und der neue
   Knoten wird der neue Kopf); Rückgabe: neuer Kopf
4. `play_game(head, m, r)` — das Zählen beginnt beim Kopf (Person 1);
   jede **m-te** Person wird entfernt (inkl. `delete`), weitergezählt
   wird bei deren Nachfolger — bis entweder `r` Personen entfernt sind
   oder nur noch eine übrig ist. Rückgabe: die Person, bei der das
   Zählen weitergehen würde (bei `r == 0` der Kopf)

Der Harness (fertig) liest: Anzahl Personen, ihre Namen, dann
Operationen: `Print`, `Find`, `Add <Name> <p>`, `Play <m> <r>`.

**Eingabe** (Beispiel):

```
5
A B C D E
2
Play 2 2
Print
```

**Ausgabe** (Beispiel):

```
#E A C#
```

(B entfernt, D entfernt — gezählt ab A bzw. ab C; weitergezählt würde
bei E, daher ist E der neue Kopf.)

## Hinweise

- Kreis-Durchlauf: `do { … curr = curr->next; } while (curr != head);`
- `find_last`: laufen, bis `curr->next == head`.
- Beim Entfernen immer den **Vorgänger** mitführen (wie beim
  removeValues der Ringliste) — und den Ring nach dem `delete` wieder
  sauber schließen.
- Sonderfälle: `r == 0` → Kreis unverändert; `m == 1` → der Kopf
  selbst fliegt als erster.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/28`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/28`
