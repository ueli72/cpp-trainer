# Prüfungsfragen 26 — Nutrients Calculator

## Ziel

Klassikaufgabe zu **Klassen**: die `Nutrients`-Klasse mit
Konstruktor, `operator+` und `operator*` vervollständigen, dazu
`Ingredient::set_quantity` und `Recipe::compute_nutrients`.

## Aufgabe

In `tasks.hpp` sind fünf Teile vorgegeben:

1. Konstruktor `Nutrients(carbs, proteins, fats)` — Member setzen
2. `Nutrients operator+(const Nutrients& other) const` — Werte paarweise addieren
3. `Nutrients operator*(double factor) const` — Werte skalieren
4. `Ingredient::set_quantity(new_quantity)` — Menge ändern und die
   Nährwerte **im gleichen Verhältnis** anpassen
   (`neue Werte = alte Werte * new_quantity / quantity`)
5. `Recipe::compute_nutrients()` — Summe der Nährwerte aller Zutaten

Die Ausgabe übernimmt der gegebene `operator<<`:
`carbs=…g, proteins=…g, fats=…g, energy=…kcals` mit
`energy = 4*(carbs+proteins) + 9*fats`.

Der Harness (fertig) kennt die Befehle `constructor`, `add`,
`multiply`, `show`, `quantity` und `recipe` (mit einer festen
Zutaten-Datenbank: butter, egg, sugar, flour, pasta).

**Eingabe** (Beispiel):

```
quantity
pasta 80
```

**Ausgabe** (Beispiel):

```
pasta (80.0g) carbs=20.0g, proteins=4.0g, fats=0.8g, energy=103.2kcals
```

## Hinweise

- `operator+` und `operator*` geben ein **neues** Objekt zurück —
  `const`-Methoden ändern nichts am eigenen Objekt.
- `set_quantity` braucht das Verhältnis neuer/alter Menge — die alten
  Werte stehen schon im Member `nutrients`.
- Für `compute_nutrients` mit einem `Nutrients(0, 0, 0)` beginnen und
  mit `operator+` die Zutaten (`.get_nutrients()`) aufaddieren.
- `Recipe.hpp` in `tasks.hpp` einbinden, sonst kennt die Datei die
  Klasse `Recipe` nicht.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/26`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/26`
