# Smart Pointer 01 — std::shared_ptr: gemeinsam besitzen

## Ziel

Grundlage für die Prüfungs-/Übungsaufgaben **„Sorted List" (Exam
2019-02)** und **„Smart Pointers"**: ein `std::shared_ptr` besitzt ein
Objekt **gemeinsam** mit all seinen Kopien — ein interner
**Referenzzähler** (`use_count()`) zählt die Besitzer. Sinkt er auf 0,
räumt der letzte Besitzer automatisch auf (`delete` inklusive).

## Aufgabe

Das Programm liest eine Zahl ein und führt dich in 6 Schritten durch
das Besitz-Leben eines `shared_ptr` (die TODOs stehen im Skelett in
`main.cpp`):

1. `a` erzeugt das Objekt (mit `std::make_shared<int>(wert)`)
2. Kopie `b = a` → **2 Besitzer**
3. im inneren Block: Kopie `c` → **3 Besitzer**
4. Block endet (`c` zerstört) → wieder **2 Besitzer**
5. `b.reset()` gibt `b` frei → **1 Besitzer**
6. Ausgabe des Werts über `a` (`*a`)

**Eingabe** (Beispiel):

```
42
```

**Ausgabe** (Beispiel):

```
count: 2
count: 3
count: 2
count: 1
Wert: 42
```

## Hinweise

- `std::make_shared<int>(wert)` erzeugt die `int` auf dem Heap und
  gibt sofort einen `shared_ptr` darauf zurück (Besitzerzahl 1).
- Kopieren zählt hoch: `auto b = a;` — danach zeigen beide auf
  **dasselbe** Objekt, `use_count()` ist 2.
- Zerstören (Blockende, `reset()`) zählt runter — bei 0 wird das
  Objekt automatisch `delete`t. Dafür musst **du** nichts tun.
- Dereferenzieren wie bei einem Zeiger: `*a` ist die `int` selbst.
- Der Header heißt `<memory>` — darin wohnen `shared_ptr` und
  `make_shared`.
- Genau dieser Mechanismus wird in **Smart Pointer 02** benutzt
  (Prüfung 2019-02 baut eine verkettete Liste aus `shared_ptr`-Knoten)
  und in **Smart Pointer 03/04** von dir selbst gebaut.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test smart-pointer/01`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run smart-pointer/01`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
