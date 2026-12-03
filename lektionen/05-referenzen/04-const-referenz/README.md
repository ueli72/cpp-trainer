# Referenzen 04 — Const-Referenzen

## Ziel

Das Standard-Muster für Funktionsparameter: **„rein als `const T&`,
raus als `T&`"**. Die Eingaben kommen als `const int&` (Alias, aber
nur lesbar), die Ergebnisse gehen als `int&` hinaus — so liefert eine
Funktion **mehrere Ergebnisse** zurück.

## Aufgabe

Lies **zwei ganze Zahlen** `a` und `b` ein. Die Funktion `minmax` hat
als TODO den kleineren Wert in `klein` und den grösseren in `gross` zu
schreiben:

```cpp
void minmax(const int& a, const int& b, int& klein, int& gross);
```

- `a`, `b`: const-Referenzen — **nur lesen** (Schreiben = Compilerfehler).
- `klein`, `gross`: Referenzen — hier landen die beiden Ergebnisse im
  Aufrufer.

**Eingabe** (Beispiel):

```
3 7
```

**Ausgabe** (Beispiel):

```
Klein: 3
Gross: 7
```

## Hinweise

- Ein `if` reicht: `if (a < b) { klein = a; gross = b; } else { ... }`
- Bei **gleichen Werten** (Testfall 03) sind `klein` und `gross` beide
  dieser Wert — dein `if` muss das ohne Spezialfall abdecken.
- Warum `const int&` und nicht `int`? Für `int` egal — aber die
  Signatur ist **exakt die, die du bei grossen Objekten willst**
  (Vektor, String): kein Kopieren, und garantiert nur lesen.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test referenzen/04`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run referenzen/04`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
