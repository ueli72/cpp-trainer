# Funktionen 04 — Nur mit Referenz

## Ziel

Die Grenze des Rückgabewerts **erleben**: `return` liefert genau
**einen** Wert. Was, wenn eine Funktion **zwei** Ergebnisse liefern
soll? Kopien als Parameter kommen nicht zurück — es geht **nur mit
Referenzen**.

## Aufgabe

Lies **eine ganze Zahl** `n` ein. Das Skelett hat zwei Funktionen als
TODO:

1. **Teil A** — `vervielfaeltigen(n, faktor)`: liefert `n * faktor`
   **per return** zurück. Das geht ganz ohne Referenzen — ein
   Ergebnis, ein Rückgabewert.
2. **Teil B** — `quadraKubik(n, quadrat, kubik)`: liefert **zwei**
   Ergebnisse (n² und n³) auf einmal. Die Signatur ist vorgegeben:

   ```cpp
   void quadraKubik(int n, int& quadrat, int& kubik);
   ```

**Eingabe** (Beispiel):

```
3
```

**Ausgabe** (Beispiel):

```
Fuenffach: 15
Quadrat: 9
Kubik: 27
```

## Hinweise

- **Warum nicht return?** `return` kann nur **einen** Wert liefern.
  Du könntest zweimal eine Funktion aufrufen — aber **ein einziger
  Aufruf, der beide Werte füllt**, geht nur über Referenzen.
- **Warum nicht `int quadrat` ohne `&`?** Genau die Kopie-Falle aus
  Lektion 03: Die Funktion füllt ihre private Kopie — in `main` kommt
  nichts an. Führe dir das vor Augen, dann siehst du, warum das `&`
  hier **unverzichtbar** ist.
- Die Referenz-Mechanik selbst kennst du aus `05-referenzen` (Aliase,
  „rein als `const T&`, raus als `T&`"). Hier zählt der Blick auf die
  **Funktionssignatur**: Rückgabewert für ein Ergebnis, Referenz-
  parameter für jedes weitere.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test funktionen/04`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run funktionen/04`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
