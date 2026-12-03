# Cheatsheet — Referenzen

## Was ist eine Referenz?

```cpp
int x = 42;
int& r = x;   // r ist ein ALIAS fuer x - dasselbe Kaestchen
r = 7;        // schreibt 7 in x (kein *, kein & noetig)
```

- Beim Anlegen **sofort initialisieren**: `int& r;` ist ein Compilerfehler.
- Bindet nie um und kann nie „nichts" zeigen — dafür gibt es Zeiger (`nullptr`).

## Call by value vs. call by reference

```cpp
void kopie(int x)  { x = 99; }   // Kopie: der Aufrufer sieht nichts
void alias(int& x) { x = 99; }   // Referenz: das ORIGINAL wird geaendert
```

| | `int x` (Wert) | `int& x` (Referenz) | `const int& x` (const-Referenz) |
|---|---|---|---|
| Was kommt an? | Kopie | dasselbe Kästchen | dasselbe Kästchen, nur lesen |
| Änderung außen sichtbar? | nein | ja | verboten (Compilerfehler) |
| Typische Rolle | kleine Eingabe | Ergebnis / ändern | Eingabe (auch groß, ohne Kopie) |

**Merkregel: rein als `const T&`, raus/ändern als `T&`.**

## Mehrere Ergebnisse zurückgeben

```cpp
void minmax(int a, int b, int& klein, int& gross) {
    if (a < b) { klein = a; gross = b; }
    else       { klein = b; gross = a; }
}
// Aufruf:
minmax(3, 7, k, g);          // k und g werden gefuellt
```

## Rückgabe per Referenz

```cpp
int& hole(int& i) { return i; }            // ok: i lebt beim Aufrufer weiter
int& kaputt()     { int x = 1; return x; } // FALLE: x stirbt am Funktionsende
```

- Nur Referenzen auf etwas zurückgeben, das **den Aufruf überlebt**
  (Variable des Aufrufers, Globales, Heap-Objekte).
- `const int&` als Rückgabetyp ist erlaubt — schreibt den Wert nur auf Lesen vor.

## Referenz vs. Zeiger

| | Referenz `int& r` | Zeiger `int* p` |
|---|---|---|
| Anlegen | muss initialisiert werden | darf erstmal leer sein |
| „Nichts" möglich? | nein | ja (`nullptr`) |
| Zugriff | direkt `r` | dereferenzieren `*p` |
| Umbinden | nein | ja (`p = &y;`) |

## Denk-Fallen

- `int& r;` — Referenz ohne Initialisierung: **Compilerfehler**.
- `void f(const int& x) { x = 5; }` — an const schreiben: **Compilerfehler**.
- Funktion mit `int&`-Parameter mit einer Zahl aufrufen (`f(42)`): **Compilerfehler** — Referenzen auf Nicht-konstant binden nur Variablen.
- Summe in einen **Wert**-Parameter schreiben (`void add(int res, ...)`): kompiliert, aber das **Ergebnis kommt nie an**.
- Referenz auf lokale Variable zurückgeben: kompiliert (mit Warnung), aber **undefiniertes Verhalten** — dangling reference.
