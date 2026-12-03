# Referenzen 02 — Add per Referenz

## Ziel

Referenz-Parameter als **Rückgabekanal** nutzen: `const int&` liest
Werte ohne Kopie, `int&` schreibt das Ergebnis direkt in die Variable
des Aufrufers. Genau das Muster kennst du schon von
`add(int* res, ...)` aus `10-zeiger` — hier die Referenz-Version.

## Aufgabe

Lies **zwei ganze Zahlen** `a` und `b` ein. Die Funktion `add` hat als
TODO die Summe von `a` und `b` in `res` zu schreiben — `main` gibt
danach `summe` aus:

```cpp
void add(int& res, const int& a, const int& b);
```

Beachte die Signaturen:

- `res` ist eine **Referenz** — was du hineinschreibst, landet bei
  `summe` in `main`.
- `a` und `b` sind **const-Referenzen** — nur lesen, kein Schreiben
  (der Compiler blockt es ab).

**Eingabe** (Beispiel):

```
3 7
```

**Ausgabe** (Beispiel):

```
Summe: 10
```

## Hinweise

- Eine Zeile reicht: `res = a + b;`
- Warum `const int&` statt `int`? Bei kleinen `int`-Werten macht es
  keinen Geschwindigkeitsunterschied — das Muster ist aber **dieselbe
  Signatur, die du später bei großen Objekten (Vektoren, Strings)
  ohne Kopieren wiederverwendest**: „rein als `const T&`, raus als `T&`".
- `add` darf `a` und `b` **nicht** verändern — siehst du an den
  `const`-Markierungen, und der Testfall deckt das mit ab.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test referenzen/02`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run referenzen/02`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
