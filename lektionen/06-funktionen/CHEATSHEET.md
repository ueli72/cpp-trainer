# Cheatsheet — Funktionen

## Anatomie

```cpp
//  Rueckgabetyp  Name    Uebergabeparameter
int              summe (int a, int b) {
    return a + b;                 // Ergebnis zurueckgeben
}

void zeile(std::string text, int wert) {   // void = KEIN Rueckgabewert
    std::cout << text << ": " << wert << "\n";
}

// Aufruf:
int s = summe(3, 7);       // 10
zeile("Summe", s);
```

## Rückgabewert (Rückgabeparameter)

- `return wert;` beendet die Funktion **sofort** und liefert genau
  **einen** Wert — vom Typ, der vor dem Namen steht.
- Vorzeitiges `return` ist erlaubt und oft klarer:

```cpp
int betrag(int n) {
    if (n < 0) return -n;   // sofort raus
    return n;
}
```

- Genau **ein** Ergebnis pro Funktion — für zwei Ergebnisse brauchst du
  Referenz-Parameter (siehe Cheatsheet `05-referenzen`).

## Übergabeparameter

- **Anzahl und Reihenfolge** sind Vertrag mit dem Aufruf:
  `potenz(2, 10)` ist `potenz(basis, exponent)` — vertauscht liefert es
  ein anderes Ergebnis (oder kompiliert nicht).
- Parameter ohne `&` sind **Kopien** — Änderungen sehen den Aufrufer nie.

| Rolle | Schreibweise | Änderung außen sichtbar? |
|---|---|---|
| Eingabe (klein) | `int x` | nein (Kopie) |
| Eingabe (nur lesen) | `const int& x` | nein (verboten) |
| Ausgabe / ändern | `int& x` | ja |

## Denk-Fallen

- `return wert;` in einer `void`-Funktion: **Compilerfehler**.
- Funktion mit Rückgabetyp, aber ohne `return`-Anweisung: kompiliert
  (mit Warnung), der Wert ist **undefiniert**.
- `(a + b) / 2` bei `int`: **Ganzzahldivision** — für ein
  `double`-Ergebnis `/ 2.0` schreiben.
- Vergessenes Semikolon im Funktionskörper: der Compiler meckert oft
  erst über die **nächste** Zeile.
- Zwei Ergebnisse mit zwei `return`-Zeilen? Das zweite ist **tot** —
  das erste `return` beendet die Funktion.

## Ausblick

Was, wenn die Funktion erst **nach** dem Aufruf definiert ist? Ohne
**Deklaration** geht das nicht — genau dafür gibt es Header-Dateien
(Thema `07-header`).
