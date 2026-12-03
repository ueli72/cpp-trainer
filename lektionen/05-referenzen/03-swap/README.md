# Referenzen 03 — Tauschen: Wert vs. Referenz

## Ziel

Den Unterschied **selbst sehen**: Dieselbe Tausch-Logik zweimal — einmal
mit Parametern als Kopien (`int a, int b`), einmal als Referenzen
(`int& a, int& b`). Nur die Referenz-Version kommt beim Aufrufer an.

## Aufgabe

Lies **zwei ganze Zahlen** `a` und `b` ein. Das Skelett enthält die
Kopie-Version `tauschenAlsWert` (fertig, zur Beobachtung) und als TODO
die Referenz-Version `tauschen`:

```cpp
void tauschen(int& a, int& b);   // Werte wirklich vertauschen
```

`main` ruft beide Varianten nacheinander auf — so kannst du direkt
vergleichen.

**Eingabe** (Beispiel):

```
3 7
```

**Ausgabe** (Beispiel):

```
Als Wert: 3 7
Als Referenz: 7 3
```

## Hinweise

- `tauschenAlsWert` ist **absichtlich korrekt geschrieben** — sie
  vertauscht nur leider die lokalen Kopien, und die sterben am
  Funktionsende.
- Für die Referenz-Version brauchst du eine Zwischenvariable für den
  **Wert**: `int tmp = a;` — danach `a = b;` und `b = tmp;`.
- Klassische Falle (auch bei Zeigern gesehen): die **Aliase** selbst
  „vertauschen" wollen — geht nicht, eine Referenz bindet nie um.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test referenzen/03`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run referenzen/03`
- Bei roten Tests: **Agent-Tab** („Warum schlägt mein Test fehl?") oder OpenCode im Terminal fragen
