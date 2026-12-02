# Prüfungsfragen 09 — Ringliste: Vorstufe zur Prüfung 2022-01

## Ziel

Die Prüfungsaufgabe **„Circular Linked List" (Exam 2022-01,
MATH PHYS RW)** vorbereiten: eine **zirkulär verkettete Liste** mit
**Sentinel-Knoten**. Vorstufe war Zeiger 04 (Dynamic Queue) — hier
kommt der zweite Klassiker der Prüfungen dazu: die Ringliste.

## Idee: Ring mit Sentinel

Alle Knoten stehen im **Kreis**: der letzte Knoten zeigt wieder auf
den **Sentinel** (Wert 0, Markierung „hier ist Schluss"), und der
Sentinel zeigt auf den ersten. Deshalb heißt die Liste *zirkulär*:

```
sentinel ⇄ erster ⇄ zweiter ⇄ … ⇄ letzter ⇄ (zurück zum sentinel)
```

Der Sentinel erleichtert das Leben: Die Liste ist **nie „zeigerlos"** —
selbst eine leere Liste ist ein Ring mit genau einem Knoten (dem
Sentinel), und `sentinel->next` ist **immer** ein gültiger Zeiger.

## Aufgabe

Die Dateien `Node.hpp`, `CircularLinkedList.hpp` (Klasse) und
`main.cpp` (Test-Harness) sind fertig. Du schreibst in `tasks.hpp`:

1. `insertAtBegin(value)` — neuen Knoten **direkt hinter dem Sentinel**
   einfügen (Anfang der Liste)
2. `insertAtEnd(value)` — neuen Knoten **direkt vor dem Sentinel**
   einfügen (Ende der Liste)
3. **Destructor** `~CircularLinkedList()` — alle Knoten **und** den
   Sentinel mit `delete` freigeben

Der Harness (fertig) liest Befehle zeilenweise: `ib <V>`,
`ie <V>`, `show`, `exitSafe`, `exit`. Erst mit **`exitSafe`** wird
geprüft, ob der Destructor allen Speicher freigegeben hat
(**Speicherleck**-Meldung und roter Test bei Fehlern!).

**Eingabe** (Beispiel):

```
ib 2
ie 1
ib 1
show
exitSafe
```

**Ausgabe** (Beispiel):

```
List=[(1)=>(2)=>(1)]
```

## Hinweise

- Neuen Knoten anlegen: `Node* n = new Node(value);`
- **insertAtBegin** (Liste `[b, c]`, füge `a` vorne ein):
  erst `n->next = sentinel->next;` (neuer Knoten zeigt auf den bisher
  ersten), **dann** `sentinel->next = n;` — in dieser Reihenfolge,
  sonst verlierst du den Rest der Liste!
- **insertAtEnd**: mit `Node* node = sentinel->next;` loslaufen, bis
  `node == sentinel` — dann steht `node` auf dem **letzten** Knoten
  (oder direkt auf dem Sentinel bei leerer Liste) und du kannst
  einfügen: alter letzter → neuer Knoten → zurück zum Sentinel.
- **Destructor**: wie eine `while`-Schleife über den Ring: nächsten
  Knoten merken, aktuellen `delete`n — und aufhören, wenn du beim
  Sentinel angelangt bist; der Sentinel wird **zuletzt** gelöscht.
- Die Ausgabe erfolgt über das gegebene `show()`: `List=[(1)=>(2)]`,
  leer: `List=[]`.
- In **Prüfungsfragen 10** kommt die Original-Prüfungsaufgabe dazu:
  zusätzlich `removeValues` (alle Knoten mit einem Wert löschen).

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/09`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/09`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
