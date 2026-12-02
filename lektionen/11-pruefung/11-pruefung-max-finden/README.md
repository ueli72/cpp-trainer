# Prüfungsfragen 11 — find_max (Functions Task 1)

## Ziel

Die kleinste Prüfungsaufgabe der neuen Serie: das **Maximum einer
Vektorliste** finden — perfekt zum Aufwärmen für die Prüfungsfragen.

## Aufgabe

In `functions.h` ist `find_max` vorgegeben:

- **PRE:** `v` ist ein nicht-leerer Vektor mit (im Original) lauter
  verschiedenen positiven Zahlen
- **POST:** liefert die größte Zahl im Vektor

Der Harness (fertig) liest Zahlen bis zur `0` und gibt
`find_max = <Ergebnis>` aus. (Die `0` selbst landet noch im Vektor —
stört das Maximum aber nicht, solange positive Zahlen dabei sind.)

**Eingabe** (Beispiel):

```
3 1 2 0
```

**Ausgabe** (Beispiel):

```
find_max = 3
```

## Hinweise

- Merker auf den ersten Wert setzen, dann durchlaufen: ist der
  aktuelle Wert größer, Merker nachziehen.
- Achtung Typ: der Vektor enthält `unsigned int` — `return -1;`
  (das alte Skelett) liefert eine riesige Zahl, kein Fehlerwert.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/11`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/11`
