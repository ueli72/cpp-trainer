# Funktionen 03 — Übergabeparameter

## Ziel

Die **Übergabeparameter** verstehen: Sie sind die Eingaben der Funktion —
ihre **Anzahl und Reihenfolge** sind ein Vertrag mit dem Aufruf. Und:
Normale Parameter sind **Kopien** — was die Funktion drinnen damit
macht, sieht der Aufrufer **nicht**.

## Aufgabe

Lies **zwei ganze Zahlen** `basis` und `exponent` ein (mit
`exponent >= 0`). Das Skelett hat eine Funktion als TODO:

1. `potenz(basis, exponent)` — liefert `basis` hoch `exponent`
   (Schleife).

Fertig dabei (Beobachtung, kein TODO): `verhunsten(basis)` setzt
seinen Parameter auf 0 — und trotzdem ändert sich `basis` in `main`
**nicht**. Warum? Kopie!

**Eingabe** (Beispiel):

```
2 10
```

**Ausgabe** (Beispiel):

```
Basis nach verhunsten: 2
Potenz: 1024
```

## Hinweise

- Die Reihenfolge ist entscheidend: `potenz(3, 2)` liefert 9,
  `potenz(2, 3)` liefert 8 — **vertauschte Argumente kompilieren oft
  trotzdem** und liefern nur falsche Ergebnisse!
- Startwert des Produkts ist `1` (nicht `0`!), dann `exponent`-mal mit
  `basis` multiplizieren.
- `verhunsten` verändert nur ihre **lokale Kopie** von `x` — die stirbt
  am Funktionsende. Erinnerung: Nur mit Referenzen (`int& x`) landen
  Änderungen beim Aufrufer (Thema `05-referenzen`).

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test funktionen/03`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run funktionen/03`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
