# Prüfungsfragen 30 — EBNF: JSON-Arrays (Parser)

## Ziel

Prüfungs-/Übungsklassiker zum **rekursiven Abstieg**: einen
JSON-Ausdruck nach gegebener EBNF-Grammatik prüfen. Die
Hilfsfunktionen (`lookahead`, `consume`, `peek`, `isDigit`, `Digit`,
`Null`) sind in `ebnf_helpers.h` fertig gegeben.

## Aufgabe

In `ebnf.h` sind vier Regeln vorgegeben:

```
Number = Digit { Digit }
Value  = Null | Number | Array
Items  = Value | Value ',' Items
Array  = '[' ']' | '[' Items ']'
```

- `Number` — mind. eine Ziffer, dann weitere Ziffern. Achtung: eine
  Zahl darf **keine Leerzeichen** enthalten → beim Weiterlesen `peek`
  (ohne Whitespace-Überspringen) statt `lookahead` benutzen.
- `Value` — `n` (Null), Ziffer (Number) oder `[` (Array) unterscheiden
- `Items` — ein Wert, oder Wert + Komma + weitere Items
- `Array` — `[]` oder `[` Items `]` (der `consume(is, '[')`-Teil ist
  schon vorgegeben)

Der Harness (fertig) liest die Regel (`N`/`V`/`I`/`A`) und eine
Zeile, prüft sie und gibt `valid` oder `invalid` aus — **gültig nur,
wenn die ganze Eingabe verbraucht wurde** (das prüft der Harness).

**Eingabe** (Beispiel):

```
A
[1,[2,n],3]
```

**Ausgabe** (Beispiel):

```
valid
```

## Hinweise

- Struktur: `consume` gibt `true`/`false` zurück — damit die Regeln
  direkt als boolesche Ausdrücke schreiben.
- `Items`: erst `Value`; wenn danach ein `,` kommt → `consume` und
  rekursiv weiter. Das erste `[`/letzte `]` gehört zu `Array`.
- Gegenproben: `[1,2,]` (Komma zu viel) und `[1,2` (Klammer zu)
  sind **invalid**.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/30`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/30`
