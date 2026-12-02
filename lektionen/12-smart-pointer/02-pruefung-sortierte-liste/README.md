# Smart Pointer 02 — Prüfung 2019-02: Sorted List

## Ziel

Die echte Prüfungsaufgabe: **„Sorted List" (Exam 2019-02, RW)** — eine
**sortiert verkettete Liste**, deren Knoten mit `std::shared_ptr`
verwaltet werden (Grundlagen: Smart Pointer 01). Im Original-Gerüst
der Prüfung.

## Idee

Ein Knoten (`node` in `sorted_list.h`) hat einen Wert und einen
`shared_ptr` auf den nächsten Knoten:

```cpp
struct node {
  node_ptr next;   // = std::shared_ptr<node>
  int value;
};
```

Die Liste ist **aufsteigend sortiert** — neue Knoten werden an der
richtigen Stelle **eingefügt**, nicht angehängt. Dank `shared_ptr`
gibt es **kein `delete` und keinen Destructor**: Sinkt die
Besitzerzahl eines Knotens auf 0 (z. B. weil kein Vorgänger mehr auf
ihn zeigt), gibt ihn der letzte Besitzer automatisch frei.

## Aufgabe

`sorted_list.h` und `main.cpp` (Test-Harness) sind fertig. Du
schreibst in `sorted_list.cpp`:

1. `add(value)` — Knoten **sortiert einsortiert** einfügen; Duplikate
   sind erlaubt. Das Gerüst läuft schon mit `prev`/`n` bis zur
   Einfüge-Position — du vervollständigst die zwei Fälle:
   - `prev == nullptr` → neuer Knoten wird **erster**
   - sonst → zwischen `prev` und `n` einfügen
2. `remove(value)` — entfernt **den ersten** Knoten mit `value`:
   `true` wenn gelöscht, `false` wenn der Wert nicht vorkommt.

Der Harness (fertig) liest Befehle zeilenweise: `add 3 1 2` (mehrere
Werte möglich), `remove 5`, `print`, `end`.

**Eingabe** (Beispiel):

```
add 3 1 2
print
remove 2
print
remove 9
end
```

**Ausgabe** (Beispiel):

```
1->2->3->null
2 removed.
1->3->null
9 not contained.
```

## Hinweise

- Das Einfüge-Gerüst sucht mit `prev` und `n` die erste Position,
  ab der `n->value < value` **nicht mehr** gilt — dort gehört der neue
  Knoten hin (Duplikate landen neben bestehenden gleichen Werten).
- `nullptr`-Zeiger von `shared_ptr` prüfst du wie normale Zeiger:
  `if (prev == nullptr)` bzw. `n != nullptr`.
- **remove**: zuerst Sonderfälle klären — leere Liste? Wert steht
  **im ersten** Knoten (dann wandert `first` weiter)? Wert im
  **Inneren**? Wert größer als alles → `false`. Nutze wieder den
  Vorgänger-Trick: der Vorgänger muss seinen `next`-Zeiger umhängen.
- Wird ein Knoten „umhängt", sinkt seine Besitzerzahl — wird sie 0,
  gibt ihn der `shared_ptr` automatisch frei (kein `delete`!).
- Werte können auch **negativ** sein (der Harness akzeptiert `-`).
- Ausgabe (gegeben): `1->2->3->null`, leere Liste: `null`.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test smart-pointer/02`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run smart-pointer/02`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
