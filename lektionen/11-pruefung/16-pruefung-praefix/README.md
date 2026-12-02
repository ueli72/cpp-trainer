# Prüfungsfragen 16 — Function -- prefix

## Ziel

Kleine String-Aufgabe: ist `s1` ein **echtes Präfix** von `s2`?

## Aufgabe

In `functions.h` ist `is_prefix` vorgegeben:

- **PRE:** zwei Strings `s1` und `s2`
- **POST:** `true` genau dann, wenn `s1` ein **strict prefix** von
  `s2` ist — d.h. es gibt einen nicht-leeren String `t` mit
  `s2 = s1 + t`
  - `"hello"`, `"hello too"` ~~> `true`
  - `"hello"`, `"hel"` ~~> `false` (s1 länger als s2)
  - `"foo"`, `"foo"` ~~> `false` (kein *echtes* Präfix — gleich!)
  - `""`, `"bar"` ~~> `true` (der leere String ist echtes Präfix)

Der Harness (fertig) liest zwei Zeilen und gibt
`is_prefix = |0|` bzw. `is_prefix = |1|` aus.

**Eingabe** (Beispiel):

```
hello
hello too
```

**Ausgabe** (Beispiel):

```
is_prefix = |1|
```

## Hinweise

- Zwei Bedingungen: `s1` passt **vorne** an `s2` (z. B. mit
  `s2.compare(0, s1.size(), s1) == 0`) **und** `s2` ist **länger**
  als `s1`.
- Genau diese zweite Bedingung macht den "echten" Präfix-Fall aus —
  gleiche Strings liefern `false`.
- Der leere String passt vorne an alles an.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/16`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/16`
