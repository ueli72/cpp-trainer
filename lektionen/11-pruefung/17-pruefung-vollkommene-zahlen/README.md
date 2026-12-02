# Prüfungsfragen 17 — Perfect Numbers

## Ziel

Klassiker mit einer kleinen mathematischen Wendung: **vollkommene
Zahlen** erkennen und ihre Teiler liefern.

## Aufgabe

In `task.cpp` ist `perfect_number` vorgegeben:

- **PRE:** —
- **POST:** liefert einen (aufsteigenden) Vektor mit den **echten
  Teilern** von `num`, wenn diese zusammen genau `num` ergeben
  (dann heißt `num` vollkommen) — sonst einen **leeren** Vektor
  - `6 = 1 + 2 + 3` ~~> `{1, 2, 3}`
  - `28 = 1 + 2 + 4 + 7 + 14` ~~> `{1, 2, 4, 7, 14}`
  - `8` (1+2+4 = 7 ≠ 8) ~~> `{}`

Der Harness (fertig) liest `num` und gibt entweder
`|num = 1+2+3|` oder `|num is not a perfect number|` aus
(Teiler werden dort noch einmal sortiert).

**Eingabe** (Beispiel):

```
28
```

**Ausgabe** (Beispiel):

```
|28 = 1+2+4+7+14|
```

## Hinweise

- Echte Teiler von `num`: alle `d` mit `1 <= d < num` und
  `num % d == 0`.
- Teiler einsammeln **und** dabei die Summe mitführen — am Ende mit
  `num` vergleichen; passt die Summe nicht, Vektor leeren.
- Randfälle: `0` und `1` sind **nicht** vollkommen (keine echten Teiler).
- Nach dem großen nächsten vollkommenen? `496` ist einer.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/17`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/17`
