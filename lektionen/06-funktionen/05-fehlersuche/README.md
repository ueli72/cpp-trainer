# Funktionen 05 — Fehlersuche: Funktionen

## Ziel

Funktions-Code debuggen: Der Compiler zeigt dir die ersten zwei
Stellen, die Testfälle zeigen dir, was danach noch falsch läuft.

## Aufgabe

Das Programm liest **zwei ganze Zahlen** `a` und `b` ein und ruft
fünf Funktionen auf:

**SOLL-Ausgabe** (Eingabe `3 8`):

```
Produkt: 24
Differenz: -5
Mittel: 5.5
Halbiert: 4
Getauscht: 4 3
```

Es enthält **5 eingebaute Fehler** (2 Compiler, 3 Logik).

## Hinweise

- **Compilerfehler 1:** In einer `void`-Funktion darfst du keinen
  **Wert** zurückgeben — `halbiere` soll ihren Referenz-Parameter
  stattdessen einfach **ändern**.
- **Compilerfehler 2:** Im Körper von `produkt` fehlt ein Satzzeichen —
  die Fehlermeldung zeigt oft erst auf die **nächste** Zeile.
- **Logik 1:** `differenz` berechnet `d`, aber vergisst es
  **zurückzugeben** — der Compiler warnt: „no return statement".
- **Logik 2:** `mittel` hat Rückgabetyp `double`, teilt aber mit
  **int**-Regeln: `(1 + 2) / 2` liefert 1, nicht 1.5.
- **Logik 3:** `tauschen` hat das `&` verloren — ohne Referenzen
  vertauscht sie nur lokale **Kopien** (bekannt aus 03 und aus
  `05-referenzen`).
- Achtung Kontrast: `halbiere` **darf** ganzzahlig teilen (`n / 2` ist
  für `int` richtig) — nur `mittel` muss ein `double` herausgeben.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test funktionen/05`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run funktionen/05`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
