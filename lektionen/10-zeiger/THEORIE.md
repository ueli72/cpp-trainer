# Theorie: Zeiger — anhand der Originalübungen

## 1. Was ist ein Zeiger?

Ein Zeiger speichert nicht selbst einen Wert, sondern die **Adresse** eines Objekts im Speicher.

```cpp
int x = 42;
int* p = &x;      // & = "Adresse von"  → p zeigt auf x
std::cout << *p;  // * = "Wert an der Adresse" (Dereferenzieren) → 42
*p = 7;           // schreibt über die Adresse → ändert x!
```

- `int* p` — Zeiger auf int; `p` enthält eine Adresse.
- `*p` — Dereferenzieren: lesend und schreibend auf das Ziel zugreifen.
- `nullptr` — „zeigt auf nichts", erlaubter Zustand jedes Zeigers.

**Merksatz:** `p` ist die Adresse, `*p` ist der Wert. `std::cout << p` gibt keine Zahl aus.

---

## 2. Übung 1a „Lookup": Adresse eines Vektor-Elements

```cpp
// POST: Returns the address of the i-th element of vec.
const int* lookup(const std::vector<int>& vec, const int i) {
  return &vec[i];          // & liefert die Adresse des i-ten Elements
}
```

- `&vec[i]` nimmt ein Element und ergibt seine Adresse — Rückgabetyp `const int*`.
- `const int*` = Zeiger auf etwas **Unveränderliches**: über diesen Zeiger darf man nur lesen, nicht schreiben.
- Der Vektor selbst wird als `const …&` übergeben → keine Kopie, nur Lesen (siehe Theorieblock unten).

---

## 3. Übung 1b „Add": Lesen und Schreiben über Zeiger

```cpp
// POST: integer at location res contains the result of adding the integer at
//       location a and the integer at location b.
void add(int* res, const int* a, const int* b) {
  *res = *a + *b;
}
// Aufruf:  add(&erg, &x, &y);
```

- `*a`, `*b` lesen die Werte an den Adressen; `*res = …` **schreibt in den Speicher des Aufrufers**.
- So kann eine Funktion „mehrere Ergebnisse liefern": das Ergebnis wandert über den Zeiger zurück.
- Genau der Unterschied in der Signatur ist die Absicht: `const int*` = nur Eingabe, `int*` = Ausgabe.

**Denk-Falle:** Zeigerparameter sind im Funktionskörper lokale **Kopien**.
`a = b;` ändert nur die Kopie des Zeigers. Erst `*a = *b;` ändert den Wert **draußen**.

---

## 4. Übung 2 „largest_difference": Iteratoren — verallgemeinerte Zeiger

```cpp
using iterator = std::vector<int>::const_iterator;

for (iterator it = begin; it != end; ++it) {
  // *it  → aktuelles Element lesen,  ++it → einen Schritt weiter
}
```

- Iteratoren verhalten sich wie Zeiger: `*it` dereferenziert, `++it` geht weiter.
- Bereichskonvention **`[begin, end)`**: `end` zeigt **hinter** das letzte Element und ist nicht Teil des Bereichs. Deshalb: bei leerem/abgearbeitetem Bereich gilt `begin == end`.
- Schleifenbedingung ist `it != end` (nicht `<`) — das funktioniert für alle Containerarten.
- Für Nachbarn vergleichen: aktuelles `*it` mit dem vorherigen merken, Differenz nehmen, Maximum updaten.

---

## 5. Übungen 3 + 4: Zeiger bauen Datenstrukturen (Queue, Binärbaum)

```cpp
struct Node     { const int value; Node* next; };                    // Queue
struct TreeNode { int data; TreeNode* left; TreeNode* right; };      // Baum
```

Ein Knoten enthält Zeiger auf **weitere Knoten** — so entstehen Liste und Baum.

**Heap und Lebensdauer:**
- `new Node(value, nullptr)` erzeugt einen Knoten, der **über die Funktion hinaus existiert** (Heap).
- `delete` gibt ihn wieder frei (beim dequeue den alten Kopfknoten löschen!).
- Zeiger auf eine lokale Variable zurückgeben = undefiniert; `new` ohne `delete` = Speicherleck.

**`nullptr` als „Ende"-Marke — Basisfall jeder Rekursion:**

```cpp
// Binärbaum: maximale Tiefe
int get_max_depth(TreeNode* node) {
  if (node == nullptr) return 0;                 // leerer Teilbaum → 0
  return 1 + std::max(get_max_depth(node->left),
                      get_max_depth(node->right));
}
```

```cpp
// Queue rückwärts ausgeben (Rekursions-Trick)
void print_node_reverse(Node* n) {
  if (n != nullptr) {
    print_node_reverse(n->next);   // ERST bis zum Ende laufen …
    std::cout << " " << n->value;  // … DANN beim Zurückkehren ausgeben
  }
}
```

**Klasse Queue:** speichert nur zwei Zeiger, `Node* first; Node* last;`
- **enqueue:** neuen Knoten `new`-en, bei leerer Queue `first` und `last` darauf setzen,
  sonst `last->next = n; last = n;`
- **dequeue:** Wert von `first` merken, `first = first->next;`, alten Knoten `delete`n
  (falls Queue danach leer: `last = nullptr` nicht vergessen!).
- **Invariante:** `first == nullptr` genau dann, wenn `last == nullptr`.

**Kurzschreibweise:** `n->value` ist genau `(*n).value` — Pfeil = erst dereferenzieren, dann Zugriff.

**Speicherbild (Queue mit 3 und 7):**

```
 Stack (Queue-Objekt)        Heap
 ┌──────────────┐          ┌──────────┐     ┌──────────┐
 │ first ─────────────────► │ 3 │ next ─────► │ 7 │ next ─────► nullptr
 │ last  ────────────────────────────────────┘
 └──────────────┘
```

---
---

# Theorieblock: Abgrenzung — Übergabe als Referenz

## Die drei Übergabearten

```cpp
void f(int x);      // 1) by value:   Kopie — Änderungen bleiben innen
void g(int& x);     // 2) by reference: Alias — Änderungen treffen den Aufrufer
void h(int* x);     // 3) by pointer: Adresse wird (als Kopie) übergeben
```

| | **by value** `int x` | **by reference** `int& x` | **by pointer** `int* x` |
|---|---|---|---|
| Aufruf | `f(v)` | `g(v)` | `h(&v)` |
| Was kommt an? | Kopie von `v` | `x` **ist** `v` (anderer Name) | Adresse von `v` (Kopie davon) |
| `x = 5` wirkt außen? | nein | **ja** | nein (`x` ist Kopie!) |
| `*x = 5` wirkt außen? | — | — | **ja** |
| „Nichts" möglich? | nein | nein | ja: `nullptr` |
| Neu binden? | — | nein, Alias bleibt für immer | ja: `x = &anderes;` |

**Kernaussage:** Bei der Referenz braucht man im Funktionskörper **kein `*`** — der Alias verhält sich wie die Originalvariable. Beim Zeiger arbeitest du bewusst **über die Adresse** (`*x`) und der Zeiger selbst ist nur eine Kopie der Adresse.

## Was ist eine Referenz überhaupt?

```cpp
int v = 10;
int& r = v;   // r ist ein anderer Name für v
r = 20;       // ändert v
```

Eine Referenz ist ein **dauerhafter Alias**: sie wird einmal gebunden, kann nie „umbinden" und nie `nullptr` sein. Deshalb muss sie sofort initialisiert werden.

## Wann was? (So machen es die Übungen)

- **Als Standard: Referenz.** `lookup(const std::vector<int>& vec, …)` — der Vektor wird **nicht kopiert** (Referenz!), aber garantiert nur gelesen (`const`). Gleiches Muster: „rein" als `const T&`, „raus/ändern" als `T&`.
- **Zeiger nur, wenn „nichts da" vorkommen muss.** `Node* next`, `TreeNode* left/right` — hier ist `nullptr` ein **bedeutungsvoller Zustand** (Ende der Liste, leerer Teilbaum). Eine Referenz könnte das nicht ausdrücken.
- **Zeiger in Übung 1b**, weil die Übungsstelle genau das Zeiger-Handwerk üben soll (`&` beim Aufruf, `*` im Körper) — dasselbe Verhalten ginge auch mit `int&`.

**Faustregel für die Klausur:** Funktionsparameter „nur lesen" → `const T&` (bei großen Objekten) bzw. `int` (bei kleinen). „Lesen und ändern" → `T&`. „Kann fehlen / Struktur-Verkettung" → `T*` mit `nullptr`.
