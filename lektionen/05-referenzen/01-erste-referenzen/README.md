# Referenzen 01 — Erste Referenzen

## Ziel

Referenzen verstehen: Eine Referenz ist ein **Alias** — ein zweiter Name
für dieselbe Variable. `int& r = x;` legt **kein neues Kästchen** an:
`r` und `x` sind dasselbe Kästchen. Schreibst du über `r`, landet der
Wert in `x` — ganz ohne `*` und `&`, wie sie der Zeiger braucht.

## Aufgabe

Lies **zwei ganze Zahlen** `x` und `wert` ein. Das Skelett zeigt zuerst
einen Alias im eigenen Block (schon fertig) und hat zwei Funktionen
als TODO:

1. `setze(x, wert)` setzt `x` auf `wert` — über einen
   **Referenz-Parameter** `int& r`.
2. `hochzaehlen(x)` erhöht `x` um 1 — ebenfalls per Referenz.

Beide Funktionen geben **nichts zurück** — ihr „Ergebnis" landet
dadurch im Aufrufer, dass der Parameter ein Alias ist.

**Eingabe** (Beispiel):

```
5 7
```

**Ausgabe** (Beispiel):

```
Nach Alias: 99
Nach setze: 7
Nach hochzaehlen: 8
```

## Hinweise

- Im Funktionskörper brauchst du **keinen Stern**: `r = wert;` schreibt
  direkt in die Variable des Aufrufers.
- Die Zeile `int& alias = x;` im Skelett ist kein neues Kästchen —
  `alias = 99;` verändert `x`. Beobachte die erste Ausgabezeile.
- Vergleich zu `10-zeiger`: Dort war ein Zeiger eine **Kopie der
  Adresse** und du hast über `*p` zugreifen müssen. Die Referenz ist
  der komfortablere Weg für dasselbe Ziel.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test referenzen/01`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run referenzen/01`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
