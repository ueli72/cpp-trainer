# Referenzen 05 — Fehlersuche: Referenzen

## Ziel

Referenz-Code debuggen: Der Compiler zeigt dir die ersten zwei Stellen,
die Testfälle zeigen dir, was danach noch falsch läuft.

## Aufgabe

Das Programm liest **zwei ganze Zahlen** `a` und `b` ein und gibt mit
Hilfe von drei Funktionen aus:

1. `add(summe, a, b)` — Summe in `summe` (per Referenz-Parameter),
2. `tauschen(a, b)` — vertauscht `a` und `b`,
3. `verdoppeln(a)` — verdoppelt `a` (nach dem Tausch),
4. `naechste(b)` — liefert den Nachfolger von `b`.

**SOLL-Ausgabe** (Eingabe `3 7`):

```
Summe: 10
Getauscht: 7 3
Verdoppelt: 14
Naechste: 4
```

Es enthält **5 eingebaute Fehler** (2 Compiler, 3 Logik/Falle).

## Hinweise

- **Compilerfehler 1:** Eine Referenz ist ein Alias — sie muss beim
  Anlegen **sofort initialisiert werden**. Die globale Zeile ist für
  das Programm gar nicht gebraucht: lösch sie.
- **Compilerfehler 2:** `verdoppeln` soll `n` ja ändern — wie kann das
  mit `const int& n` je funktionieren?
- **Logik 1:** `add` berechnet die Summe in einen Parameter, der nur
  eine **Kopie** ist — das Ergebnis erreicht `main` nie.
- **Logik 2:** In `tauschen` landet `tmp` nie wieder irgendwo — der
  Tausch ist unvollständig.
- **Falle:** `naechste` gibt eine **Referenz auf eine lokale Variable**
  zurück — die stirbt am Funktionsende (dangling reference). Was muss
  der Rückgabetyp stattdessen sein? (Der Kompiler warnt dich schon.)

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test referenzen/05`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run referenzen/05`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
