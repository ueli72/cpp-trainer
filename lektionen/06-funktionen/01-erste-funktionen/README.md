# Funktionen 01 — Erste Funktionen

## Ziel

Funktions-Syntax komplett sehen: **Rückgabetyp**, **Name**,
**Übergabeparameter** und der Wert, den `return` zurückliefert. Dazu
das Gegenstück: `void` — eine Funktion **ohne** Rückgabewert.

## Aufgabe

Lies **zwei ganze Zahlen** `a` und `b` ein. Das Skelett hat drei
Funktionen als TODO:

1. `summe(a, b)` — liefert die Summe **zurück** (Rückgabetyp `int`).
2. `differenz(a, b)` — liefert `a - b` zurück.
3. `zeile(text, wert)` — gibt eine Zeile `text: wert` aus und hat
   **keinen** Rückgabewert (`void`).

Beachte in `main`: Der Rückgabewert von `summe(a, b)` wird **direkt
als Argument** an `zeile` weitergereicht — Funktionen schachteln wie
RechenAusdrücke.

**Eingabe** (Beispiel):

```
3 7
```

**Ausgabe** (Beispiel):

```
Summe: 10
Differenz: -4
```

## Hinweise

- `return a + b;` — das Wort `return` liefert den Wert und beendet die
  Funktion sofort.
- In `zeile` gibt es kein `return` mit Wert — `void` heißt „nichts
  zurückgeben". Die Ausgabe selbst ist die Wirkung.
- Probiere in Gedanken: Was liefert `differenz(3, 7)`? Genau — `3 - 7`
  **in dieser Reihenfolge**. Die Reihenfolge der Parameter ist Vertrag.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test funktionen/01`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run funktionen/01`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
