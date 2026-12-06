# Smart Pointer 04 — Original: „Smart Pointers" (Referenz-Zähler)

## Ziel

Die Original-Aufgabe **„Smart Pointers"**: die Klasse `Smart` als
vollwertigen Referenz-Zähler-Smart-Pointer bauen — diesmal inklusive
**Zuweisung** (`operator=`) und geprüft gegen den Original-Test-Harness
mit geteilten und zirkulären Strukturen. Vorstufe war Smart Pointer 03
(dort hast du Konstruktor, Kopie und Destructor bereits gebaut).

## Aufgabe

`smart.h`, `tracker.h`, `tracker.cpp` und `main.cpp` sind fertig.
Du schreibst in `smart.cpp` die fünf Markierungen `TODO`:

1. `Smart()` — leeres Smart (beide Member `nullptr`)
2. `Smart(tracked* t)` — Objekt übernehmen, Zähler anlegen
   (Sonderfall `t == nullptr`!)
3. `Smart(const Smart& src)` — Kopie, gemeinsamer Zähler hochzählen
4. `~Smart()` — Zähler runterzählen; bei 0: Objekt und Zähler freigeben
5. `operator=` — Zuweisung: **erst den neuen Besitz übernehmen
   (Zähler hoch), dann den alten freigeben (Zähler runter)**

Die Operatoren `*`, `->`, `==`, `!=` und `get_count()` sind gegeben.

Der Harness (fertig) wählt mit der ersten Eingabe einen Testfall:
`0` minimal, `1`/`2` geteilte Knoten-Strukturen, `3` Spirale,
`4` implizites Löschen — und druckt am Ende
`Remaining objects of class tracked: N`.

**Eingabe** (Beispiel):

```
1 7
```

**Ausgabe** (Beispiel):

```
Remaining objects of class tracked: 0
```

## Hinweise

- **Selbstzuweisung** ist die Falle bei `operator=`: `a = a` (oder ein
  `std::swap` mit sich selbst, wie es der Harness macht) darf das
  Objekt nicht unterwegs löschen. Die sichere Reihenfolge: erst
  `++(*src.count)`, dann den eigenen alten Besitz prüfen/freigeben,
  zuletzt `ptr`/`count` übernehmen. Ein frühes
  `if (this == &src) return *this;` schadet aber auch nicht.
- **Zuweisung eines Smart, das etwas besitzt**: der alte Zähler sinkt
  — kann dabei 0 erreichen? Dann freigeben (gleiches Muster wie im
  Destructor).
- Der Harness baut Strukturen, in denen **mehrere** Smart auf dasselbe
  Objekt zeigen (`binary_cactus`, `popular_nodes`) und in denen
  Knoten erst bei der **Zerstörung ihres Besitzers** verschwinden —
  zählt dein Zähler zu früh runter, meldet der Tracker
  `Error: you are accessing unallocated memory …` und der Test wird rot.
- **Testfall `3` (Spirale)** ist besonders: er baut einen **Ring**
  (`node->next` zeigt im Kreis). Erwartet ist hier **nicht 0**, sondern
  die Größe `n` des Rings — Referenz-Zähler können zirkuläre
  Strukturen **nicht** freigeben, weil sich die Knoten gegenseitig am
  Leben halten (genau das zeigt der Test; `std::shared_ptr` hat
  dasselbe Problem, Abhilfe wären `weak_ptr`s). Überlege dir, warum.
- Die Frage „Answer to optional question" am Ende von `smart.cpp`
  kannst du freiwillig beantworten (wird nicht getestet).

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test smart-pointer/04`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run smart-pointer/04`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
