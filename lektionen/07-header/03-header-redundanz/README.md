# Header 03 — Redundanz beseitigen: eigener Header

## Ziel

**Redundanzen vermeiden**: Dieselben Prototypen stehen hier **zweimal**
herum — kopiert in `main.cpp` und in `helfer.cpp`. Ändert sich eine
Signatur, musst du **zwei** Stellen synchron halten (vergisst du eine,
liefert der Compiler den Fehler erst beim Linken — viel später). Die
Lösung: eine eigene **Header-Datei** `helfer.h` — einmal schreiben,
überall einbinden.

## Aufgabe — in drei Schritten

Das Projekt besteht aus `main.cpp` und `helfer.cpp` (beide kompilieren
bereits zusammen). Die Programme funktionieren, aber:

1. **Redundanz sehen:** Dieselben zwei Prototypen stehen in **beiden**
   .cpp-Dateien. Stell dir vor, `verdoppeln` bekommt einen zweiten
   Parameter — wie viele Stellen musst du ändern?
2. **Header anlegen:** Lege im Lektionsordner die Datei `helfer.h` an
   und schreibe die beiden Prototypen hinein.
3. **Einbinden statt kopieren:** In **beiden** .cpp-Dateien löschst du
   die Prototyp-Kopie und schreibst stattdessen oben:

   ```cpp
   #include "helfer.h"
   ```

Danach gibt es die Verträge **genau einmal** — und beide Tests laufen.

**Eingabe** (Beispiel):

```
5
```

**Ausgabe** (Beispiel):

```
Verdoppelt: 10
Vervierfacht: 20
```

## Hinweise

- `#include "helfer.h"` fügt den Inhalt der Datei **an dieser Stelle
  ein** — als stünde der Text dort. Deshalb braucht `main.cpp` danach
  keine eigenen Prototypen mehr.
- Eigene Header in **`"..."`** einbinden, Standardbibliothek in
  **`<...>`** (`<iostream>` vs. `"helfer.h"`).
- In `helfer.cpp` braucht `vervierfachen` die Deklaration von
  `verdoppeln` — nach dem Umbau liefert sie der Include, nicht die
  Kopie oben in der Datei.
- Der Trainer kompiliert automatisch **alle** .cpp-Dateien des
  Ordners zusammen — daran musst du nichts schrauben.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test header/03`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run header/03`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
