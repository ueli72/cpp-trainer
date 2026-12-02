# Cheatsheet — Prüfungsfragen

## Die 5 Klausuraufgaben mit Vorstufe

| Lektion | Prüfung | Thema | Vorstufe |
|---|---|---|---|
| 02 | Exam 2022-02 (MAVT/ITET) | Dezimal → beliebige Basis | 01 |
| 04 | Exam 2019-02 (RW) | Number Pairs with Sum (Iteratoren) | 03 |
| 06 | Exam 2022-08 (ITET MATH PHYS RW) | max_difference (Iteratoren) | 05 |
| 08 | Exam 2023-01 (MAVT) | Binary Tree Depth (Rekursion) | 07 |
| 10 | Exam 2022-01 (MATH PHYS RW) | Circular Linked List (Zeiger) | 09 |

## Weitere Prüfungsaufgaben (11–31)

Original-Code-Expert-Aufgaben (Skelett + Original-Harness + Tests),
nach Schwierigkeit sortiert — Musterlösungen liegen unter
`originalübungen/prüfung/loesungen/`.

| Lektion | Thema | Kern |
|---|---|---|
| 11 | find_max | Maximum im Vektor |
| 12 | Number of Odd Elements | ungerade zählen |
| 13 | Product of Odd Elements | Produkt ungerader |
| 14 | Records | Höchststände zählen |
| 15 | Reverse Vector | in place umkehren |
| 16 | Function -- prefix | echtes Präfix (String) |
| 17 | Perfect Numbers | echte Teiler, Summe = n |
| 18 | Sea or Beach View | 45°-Sicht von rechts/links |
| 19 | Cinema Seat Allocation | freie Blöcke, Lauf zählen |
| 20 | Maximum Mountain Picture | Histogramm-Rechteck |
| 21 | Parenthesisation level | Klammer-Tiefe, −1 bei Fehler |
| 22 | Weird Numbers | Potenzen, `std::set`, lower_bound |
| 23 | Max Sum in Sliding Window | Fenster über Iteratoren |
| 24 | Minesweeper | 2D-Brett, flood fill |
| 25 | Extended Sudoku | 2D, Zeilen/Boxen/Nebendiagonale |
| 26 | Nutrients Calculator | Klassen, operator+/`*` |
| 27 | Permutations | Backtracking mit Alphabet |
| 28 | Josephus Game | Ringliste, m-ter fliegt |
| 29 | Priority Queue | sortiert einfügen, Leck-Prüfung |
| 30 | EBNF: JSON Arrays | rekursiver Abstieg |
| 31 | Lisp Calculator | Parser-Ausdrücke |

## Prüfungs-Strategie

1. **PRE/POST genau lesen** — was ist garantiert (musst du nicht prüfen),
   was wird verlangt (Randfälle!).
2. **Harness ignorieren**: „You most likely don't need to read and
   understand this file" — nur die eigene Funktion schreiben.
3. **Markierungen `|…|`**: dein Ergebnis wird zwischen Markern gedruckt —
   bei Fehlern in den automatischen Tests lohnt der Blick auf die
   exakte Ausgabe (Groß-/Kleinschreibung, Leerzeichen).
4. **Erst die Vorstufe**: wenn eine Prüfungslektion klemmt, die zugehörige
   Vorstufe davor wiederholen.

## Zahlensysteme (Prüfung 2022-02)

```cpp
int convert_base(int n, int b) {
  int result = 0, stellenwert = 1;
  while (n != 0) {
    result += stellenwert * (n % b);   // letzte Ziffer an die richtige Stelle
    n /= b;
    stellenwert *= 10;
  }
  return result;
}
```

## Iteratoren (Prüfung 2019-02 / 2022-08)

```cpp
using iterator = std::vector<int>::const_iterator;
// iterator ~ Zeiger: *it = Wert, ++it / it + 1 = weiter, it != end = Ende
for (iterator it = begin; it != end; ++it) { /* *it */ }
// benachbart: *it und *(it + 1) — es gilt it + 1 != end
```

## Binärbäume (Prüfung 2023-01)

```cpp
// Knoten zaehlen:        1 + f(links) + f(rechts)
// Tiefe bestimmen:       1 + max(f(links), f(rechts))
int f(TreeNode* node) {
  if (node == nullptr) return 0;   // leerer Teilbaum — IMMER zuerst
  return 1 + std::max(f(node->left), f(node->right));
}
```
Klammer-Notation: `Wurzel(links)(rechts)`, leerer Teilbaum `()`,
einzelner Knoten `3`.

## Ringliste (Prüfung 2022-01)

Alle Knoten stehen im Kreis, der **Sentinel** (Wert 0) markiert das
Ende — auch die leere Liste ist ein Ring aus genau einem Knoten.

```cpp
// vorne einfügen: REIHENFOLGE! erst neues next, dann sentinel umhängen
Node* n = new Node(value);
n->next = sentinel->next;   // neuer Knoten zeigt auf bisher ersten
sentinel->next = n;         // Sentinel zeigt auf neuen ersten

// hinten einfügen: bis zum Sentinel laufen, dann einfügen
Node* node = sentinel->next;
while (node != sentinel) node = node->next;   // node = letzter Knoten

// alle Knoten mit Wert löschen: Vorgänger mitführen, Ring nicht
// zerstören, Sentinel nie anhalten — Wert nicht gefunden: nichts tun

// Destructor: Knoten für Knoten delete-n, Sentinel zuletzt
```

## Denk-Fallen

- `i < j` beim Paare-Zählen: die innere Schleife startet bei `i + 1`.
- Absolutbetrag bei Differenzen (`std::abs` oder manuell negieren).
- Rekursionsabbruch zuerst — sonst Absturz (segfault).
- `assert` in Vorbedingungen: für den **ersten** Aufruf; in der Rekursion
  selbst auf `nullptr` prüfen.
- Ringliste: beim Einfügen vorne **erst** `n->next` setzen, **dann**
  `sentinel->next` — sonst den Rest der Liste verloren. Nach
  `removeValues`/Destructor Ring-Anschluss prüfen (sonst Endlosschleife).
- Vorwärts löschen (Priority Queue, Ringliste): immer den **Vorgänger**
  mitführen — sonst ist der Rest nach dem `delete` unerreichbar.
- Merker-Maxima nie mit `0` starten, wenn auch negative Werte möglich
  sind (Fenster-Summen, Records) — mit erstem Wert bzw. `INT_MIN`.
- Parser (30/31): `consume` gibt `true`/`false` zurück; „ganze Eingabe
  verbraucht" prüft der Harness — nach dem Parsen darf nichts übrig
  bleiben.

## Testen
`./trainer test pruefung/01` … `./trainer test pruefung/31` — Testfälle sichtbar in `tests/`
