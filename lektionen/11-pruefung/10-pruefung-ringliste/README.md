# Prüfungsfragen 10 — Prüfung 2022-01: Circular Linked List

## Ziel

Die echte Prüfungsaufgabe: **„Circular Linked List" (Exam 2022-01,
MATH PHYS RW)** — im Original-Gerüst der Prüfung, mit
**Speicherleck-Prüfung**. Vorstufe war Prüfungsfragen 09.

## Aufgabe

Die Dateien `Node.hpp`, `CircularLinkedList.hpp` (Klasse) und
`main.cpp` (Test-Harness) sind fertig. Du schreibst in `tasks.hpp`
die vier Aufgaben der Prüfung:

1. `insertAtBegin(value)` — neuen Knoten am **Anfang** einfügen
2. `insertAtEnd(value)` — neuen Knoten am **Ende** einfügen
3. `removeValues(value)` — entfernt **alle** Knoten mit diesem Wert
   aus der Liste und gibt ihren Speicher frei
4. **Destructor** `~CircularLinkedList()` — ganze Liste freigeben,
   **einschließlich Sentinel**

Der Harness (fertig) liest Befehle zeilenweise: `ib <V>`, `ie <V>`,
`remove <V>`, `show`, `exitSafe`, `exit`. Erst **`exitSafe`** prüft,
ob der Destructor allen Speicher freigegeben hat — mit Fehlermeldung
`Memory leak: …` und rotem Test sonst.

**Eingabe** (Beispiel):

```
ib 2
ie 1
ib 1
remove 1
show
exitSafe
```

**Ausgabe** (Beispiel):

```
List=[(2)]
```

(`remove` löscht **beide** Einsen — alle Knoten mit dem Wert!)

## Hinweise

- **insertAtBegin / insertAtEnd und der Destructor** sind genau die
  Vorstufe (Prüfungsfragen 09) — dort stehen die Muster.
- **removeValues** ist der schwere Teil der Prüfung. Überlege dir
  zuerst die Sonderfälle:
  - welcher Knoten darf beim Löschen **nicht** sterben? (der Sentinel
    hat den Wert 0 und Werte sind > 0 — trotzdem: die Schleife darf
    beim Sentinel nie anhalten, sondern dort **abbrechen**)
  - Löschen am **Anfang** (verändert `sentinel->next`)?
  - Löschen des **letzten** Elements (dessen Vorgänger muss danach
    wieder auf den Sentinel zeigen!)
  - Wert kommt **nicht** vor → Liste unverändert.
- Bewährtes Muster: immer den **Vorgänger** mitführen
  (`prev`), mit `prev->next` auf den Kandidaten schauen, diesen im
  Trefferfall über den Vorgänger „aus dem Ring hinausgeben" und
  `delete`n — ohne vorher den Anschluss an den Rest zu verlieren.
- Die Liste bleibt dabei eine Ringliste: nach dem letzten Löschen
  müssen Ring **und** Sentinel-Anschluss intakt sein — sonst hängt
  `show` in einer Endlosschleife.
- Ausgabeformat (gegeben): `List=[(1)=>(2)]`, leer `List=[]`.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/10`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/10`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
