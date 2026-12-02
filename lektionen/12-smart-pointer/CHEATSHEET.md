# Cheatsheet — Smart Pointer

## Das Problem: `new` ohne `delete`

```cpp
Node* p = new Node(1);   // wer ruft delete auf? Und wann?
```
Besitzt ein Objekt Zeiger auf andere (verkettete Liste!), muss sich
jeder Besitzer um das Aufräumen kümmern — oder es leakt. **Smart
Pointer** kapseln genau das: Sie besitzen das Objekt und geben es
frei, wenn sie selbst zerstört werden.

## std::shared_ptr — gemeinsam besitzen

```cpp
#include <memory>
std::shared_ptr<int> a = std::make_shared<int>(42);  // erzeugen (count = 1)
std::shared_ptr<int> b = a;      // kopieren → count = 2
b.reset();                       // b gibt frei → count = 1
std::cout << *a;                 // dereferenzieren wie ein Zeiger
a.use_count();                   // Anzahl Besitzer
```
Sinkt die Besitzerzahl auf 0, räumt der **letzte** Besitzer automatisch
auf — kein `delete`, kein Destructor nötig. Genau so verwaltet die
Prüfung 2019-02 (Sorted List) ihre Knoten (`node_ptr`).

## Referenz-Zähler selbst bauen („Smart Pointers")

Alle Smart-Objekte, die dasselbe Objekt besitzen, **teilen sich einen
Zähler** `int* count` (Invarianten: `ptr == nullptr ⇔ count == nullptr`).

```cpp
Smart::Smart(tracked* t)          { ptr = t; count = new int(1); }   // erzeugen
Smart::Smart(const Smart& src)    { ptr = src.ptr; count = src.count;
                                    if (count) ++(*count); }         // kopieren
Smart::~Smart()                   { if (count && --(*count) == 0) {
                                      delete ptr; delete count; } }  // aufräumen
Smart& Smart::operator=(const Smart& src) {
  if (this != &src) {                                  // Selbstzuweisung!
    if (src.count) ++(*src.count);                     // 1. NEU übernehmen
    if (count && --(*count) == 0) { delete ptr; delete count; } // 2. ALT frei
    ptr = src.ptr; count = src.count;
  }
  return *this;
}
```

Die drei Fragen für jede Operation:
1. **Besitzt der neue Wert ein Objekt?** → Zähler **hoch**
2. **Besessen ich vorher etwas?** → Zähler **runter**, bei 0 freigeben
3. Zeiger/Members **zuletzt** umhängen

## Sortiert einfügen (Prüfung 2019-02)

Vorgänger `prev` mitführen, bis `n->value < value` nicht mehr gilt:

```cpp
node_ptr prev = nullptr, n = first;
while (n != nullptr && n->value < value) { prev = n; n = n->next; }
if (prev == nullptr) { newNode->next = first; first = newNode; }  // vorne
else { newNode->next = n; prev->next = newNode; }                 // dazwischen
```
Remove: gleiche Suche, Treffer über den Vorgänger „ausketten" —
`nullptr`-Checks zuerst (leere Liste, erster Knoten, nicht gefunden).

## Denk-Fallen

- Kopie **teilt** den Zähler (`count = src.count`), statt ein neues
  `int` anzulegen — sonst zählen die Besitzer getrennt und löschen
  doppelt.
- Zu früh löschen: Sinkt der Zähler, obwohl noch ein anderer Besitzer
  existiert → `Error: you are accessing unallocated memory`.
- `operator=` ohne Selbstzuweisungs-Schutz: `a = a` löscht sich das
  Objekt selbst unterm Hintern weg.
- Zirkuläre Strukturen (Ring aus `next`-Zeigern) halten sich gegenseitig
  am Leben — der Referenz-Zähler erreicht nie 0 (Testfall „Spirale"
  erwartet daher die Ringgröße, nicht 0).
- Werte > 0 in der Ringlisten-Prüfung: der Sentinel (Wert 0) ist
  Markierung, darf nie gelöscht werden.

## Testen
`./trainer test smart-pointer/01` … `./trainer run smart-pointer/04` — Testfälle sichtbar in `tests/`
