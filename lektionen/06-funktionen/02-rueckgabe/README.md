# Funktionen 02 — Rückgabewerte

## Ziel

Der **Rückgabeparameter** in der Tiefe: Eine Funktion liefert genau
**einen** Wert — vom Typ, der vor dem Funktionsnamen steht (`bool`,
`int`, `double`). Und: `return` beendet die Funktion **sofort** — das
nutzt man gezielt als vorzeitiges Ende.

## Aufgabe

Lies **drei ganze Zahlen** `a`, `b` und `n` ein. Das Skelett hat drei
Funktionen als TODO:

1. `istGerade(n)` — liefert `true`/`false` (Rückgabetyp `bool`).
2. `betrag(n)` — liefert den Betrag von `n`; **bei negativem `n` sofort
   mit `return -n;` raus** (vorzeitiges `return`!).
3. `mittelwert(a, b)` — liefert das Mittel **als `double`** (Achtung:
   Ganzzahldivision!).

**Eingabe** (Beispiel):

```
3 7 10
```

**Ausgabe** (Beispiel):

```
Mittelwert: 5
Betrag von a: 3
n ist gerade
```

## Hinweise

- `bool`-Funktion: `return n % 2 == 0;` — der Vergleich **ist** schon
  das Ergebnis, kein `if` nötig.
- `betrag`: zwei `return`-Zeilen sind erlaubt — das erste ausgeführte
  `return` gewinnt und beendet die Funktion.
- `mittelwert`: `(a + b) / 2` würde **integer** teilen. Ein `double`
  kommt heraus, wenn eine Seite eine Gleitkommazahl ist — `/ 2.0`.
- In `main` steht der Aufruf `istGerade(n)` direkt **in der if-Bedingung**:
  der zurückgelieferte `bool` entscheidet den Zweig.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test funktionen/02`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run funktionen/02`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
