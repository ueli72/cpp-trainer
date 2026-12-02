# Prüfungsfragen 31 — Lisp Calculator

## Ziel

Die schwere Parser-Aufgabe der neuen Serie: ein **Lisp-Rechner** nach
EBNF. Gegeben sind die Hilfsfunktionen (`ebnf_helpers.hpp`) und die
festen Regeln (`calculator_fixed.hpp`): `number`, `expression` und
`list`. Zu implementieren sind die drei Listen-Regeln.

## Aufgabe

In `calculator.hpp` sind drei Funktionen vorgegeben:

```
division_list = '/' expression expression
minus_list    = '-' expression [expression]
other_list    = ('+' | '*') expression expression { expression }
```

- Der **Befehl** wählt die oberste Regel — die Formel im Harness kommt
  **ohne äußere Klammern**: `o + 1 2 3`, `m - 10 3`, `d / 8 4`,
  `e (* 2 (+ 1 2) 4)`.
- `division_list` — erste durch zweite teilen
- `minus_list` — mit einem Operanden: **negieren** (`m - 5` → `-5`);
  mit zweitem: Differenz (`m - 10 3` → `7`)
- `other_list` — `+` oder `*` mit **mindestens zwei** Operanden, von
  links nach rechts zusammenrechnen (`o + 1 2 3` → `6`)

Fehler im Ausdruck beendet das gegebene `error()` sofort mit der
Ausgabe `error|`.

**Eingabe** (Beispiel):

```
e (* 2 (+ 1 2) 4)
end
```

**Ausgabe** (Beispiel):

```
|24|
```

## Hinweise

- `expression` ist gegeben: unterscheidet `(` (→ `list`) und Ziffer
  (→ `number`) — die Listen-Regeln rufen also einfach `expression`
  für ihre Operanden auf.
- Starts eines Ausdrucks erkennen: `lookahead` liefert `(` oder eine
  Ziffer — genau dafür entscheidet `minus_list`, ob der optionale
  zweite Operand da ist (Hilfsfunktion `starts_expression` selbst
  schreiben).
- `consume(input, x)` gibt `true`/`false` zurück — für das vorausgesetzte
  Vorzeichen reicht der Aufruf (die PRE-Bedingung garantiert es).
- `other_list`: nach den ersten beiden Operanden **while**-Schleife,
  solange weitere Ausdrücke folgen.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/31`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/31`
