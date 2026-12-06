# Header 02 — Prototyp als Vertrag

## Ziel

**Deklaration = Vertrag, Definition = Erfüllung.** Die Prototypen oben
in der Datei sind vorgegeben (wie eine Aufgabenliste) — du erfüllst sie
unten, eine nach der anderen. Typ, Parameteranzahl und -reihenfolge
müssen **exakt** zum Vertrag passen.

## Aufgabe

Lies **vier ganze Zahlen** `a`, `b`, `jahr` und `n` ein. Die drei
Prototypen oben sind fertig (und dürfen **nicht geändert** werden) —
implementiere die drei Funktionen **unter** `main`:

1. `maximum(a, b)` — der grössere der beiden Werte.
2. `istSchaltjahr(jahr)` — durch 4 teilbar, **aber nicht** durch 100 —
   **außer** durch 400 teilbar (2024 ✓, 1900 ✗, 2000 ✓).
3. `ziffernsumme(n)` — Summe aller Ziffern (bekannt aus `04-ziffern`).

**Eingabe** (Beispiel):

```
3 7 2024 1234
```

**Ausgabe** (Beispiel):

```
Maximum: 7
Schaltjahr: ja
Ziffernsumme: 10
```

## Hinweise

- Der Compiler prüft deine Definition **gegen den Prototypen**: Stimmt
  der Rückgabetyp nicht (z. B. `void maximum` statt `int maximum`),
  gibst du den Vertrag falsch zurück.
- Schaltjahr in einem Ausdruck: `(jahr % 4 == 0 && jahr % 100 != 0) || jahr % 400 == 0`.
- Ziffernsumme: Schleife mit `n % 10` (letzte Ziffer) und `n / 10`
  (Ziffern abschneiden) — genau wie in `04-ziffern/01`.
- Warum Prototypen **über** `main`? Dann darf `main` alle drei aufrufen,
  egal wo die Definitionen stehen — das Muster, das dich in Lektion 01
  gerettet hat.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test header/02`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run header/02`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
