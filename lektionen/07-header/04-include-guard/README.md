# Header 04 — Include-Guard gegen doppeltes Einbinden

## Ziel

`#include` ist eine **Textkopie** — inklusive aller Includes darin.
Wird derselbe Header auf zwei Wegen eingebunden (direkt **und** über
einen anderen Header), steht sein Inhalt **zweimal** in derselben
Datei. Prototypen dürfen sich wiederholen — **Variablen nicht**:
redefinition! Der Include-Guard verhindert das.

## Aufgabe — in drei Schritten

Das Projekt hat vier Dateien: `main.cpp`, `helfer.cpp`, `helfer.h`
(enthält auch die Konstante `GRENZE`) und `konstanten.h`. Am Start
kompiliert alles.

1. **Problem erzeugen:** Aktiviere in `main.cpp` das auskommentierte
   `#include "konstanten.h"` — `main` nutzt `GRENZE` direkt, und der
   saubere Stil ist: einbinden, was man nutzt. Baue neu und lies:
   `redefinition of 'const int GRENZE'`. Warum? `main.cpp` bindet
   `konstanten.h` direkt **und** (über `helfer.h`) nochmals ein.
2. **Problem lösen:** Schreibe in **beide** Header-Dateien (`helfer.h`
   und `konstanten.h`) als erste Zeile:

   ```cpp
   #pragma once
   ```

3. **Bauen:** Jetzt kompiliert alles wieder — der Guard sorgt dafür,
   dass jeder Header **pro Übersetzungseinheit nur einmal** eingefügt
   wird, egal über wie viele Wege er eingebunden wird.

**Eingabe** (Beispiel):

```
150
```

**Ausgabe** (Beispiel):

```
Grenze: 100
ueber der Grenze
```

## Hinweise

- Merkregel: **In jeden Header sofort `#pragma once`** — auch wenn er
  gerade nur einmal eingebunden wird. Ausschließen will man das Problem
  voraus.
- Klassische Alternative (in vielen Projekten zu sehen):

  ```cpp
  #ifndef HELFER_H
  #define HELFER_H
  // ... Inhalt ...
  #endif
  ```

- Was **darf** mehrfach stehen? Funktions-**Deklarationen** (Prototypen).
  Was nicht? Variablen-Definitionen wie `const int GRENZE = 100;`,
  Klassen, Funktionen-**Definitionen**.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test header/04`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run header/04`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
