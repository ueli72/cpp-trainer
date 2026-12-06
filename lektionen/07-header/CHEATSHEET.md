# Cheatsheet — Header-Dateien

## Deklaration vs. Definition

```cpp
int summe(int a, int b);          // DEKLARATION (Prototyp): Vertrag mit ;
                                  // "so gibt es mich" - Rumpf folgt spaeter

int summe(int a, int b) {         // DEFINITION: Vertrag + Rumpf
    return a + b;                 // der Compiler erzeugt hier den Code
}
```

- Der Compiler liest **von oben nach unten**: Beim **Aufruf** muss die
  Funktion bereits **deklariert** sein — sonst: `not declared in this scope`.
- Umordnen hilft nicht mehr, sobald sich Funktionen **gegenseitig**
  aufrufen — dann braucht es Prototypen über den Aufrufern.
- Deklarationen dürfen mehrfach stehen; **Definitionen** (und Variablen,
  Klassen) nur einmal.

## Das Datei-Trio

| Datei | Inhalt |
|---|---|
| `helfer.h` | Deklarationen (Verträge) — mit `#pragma once` |
| `helfer.cpp` | `#include "helfer.h"` + die Definitionen |
| `main.cpp` | `#include "helfer.h"` + die Aufrufe |

- Eigene Header in **`"..."`** einbinden, Standardbibliothek in **`<...>`**.
- `#include` fügt den **ganzen Dateiinhalt** an dieser Stelle ein —
  inklusive aller Includes darin (deshalb: Transitivität beachten).

## Redundanz vermeiden

- Prototypen **einmal** in der .h statt kopiert in jede .cpp: bei einer
  Signatur-Änderung nur **eine** Stelle anfassen.
- Include-Guard gegen doppeltes Einbinden (direkt **und** über einen
  anderen Header) — **in jeden Header sofort reinschreiben**:

```cpp
#pragma once            // kursweit benutzt
```
```cpp
#ifndef HELFER_H        // klassische Alternative
#define HELFER_H
// ... Inhalt ...
#endif
```

- Warum nötig? Prototypen dürfen sich wiederholen — aber
  `const int GRENZE = 100;` doppelt eingebunden gibt:
  `redefinition of 'const int GRENZE'`.

## Ausblick

In `10-klasse/03-vektor-header` zieht eine ganze **Klasse** in .h +
.cpp — dasselbe Muster, nur mit Membern und dem Scope-Operator.
