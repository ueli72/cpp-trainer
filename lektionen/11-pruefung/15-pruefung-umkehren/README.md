# Prüfungsfragen 15 — Reverse Vector

## Ziel

Prüfungsklassiker: einen Vektor **in place umkehren** — call by
reference in der Praxis.

## Aufgabe

In `functions.h` ist `reverse` vorgegeben:

- **PRE:** —
- **POST:** die Reihenfolge der Elemente in `vec` ist umgedreht
  (**in place** — kein Rückgabewert, der übergebene Vektor ändert sich!)
  - `[1, 2, 3] ~~> [3, 2, 1]`
  - `[3, 4, 4, 3, 1] ~~> [1, 3, 4, 4, 3]`

Der Harness (fertig) liest Zahlen bis `-1`, ruft `reverse` auf und gibt
`reverse = |<umgekehrter Vektor>|` aus.

**Eingabe** (Beispiel):

```
1 2 3 -1
```

**Ausgabe** (Beispiel):

```
reverse = |3 2 1|
```

## Hinweise

- Zwei Zeiger: einer vorne, einer hinten; tauschen, dann aufeinander
  zulaufen lassen, bis sie sich treffen.
- Bei der hinteren Grenze aufpassen: `vec.size()` ist unsigned —
  bei der **leeren** Liste `size() - 1` überlaufen zu lassen ist
  gefährlich. Lieber `int` verwenden oder den Überlauf abfangen.
- Ausgabe der leeren Liste: `||`.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/15`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/15`
