# Prüfungsfragen 29 — Priority Queue (Q15)

## Ziel

Eine **Prioritätswarteschlange** als verkettete Liste: Kunden mit
höherem Gewicht rücken nach vorne, bei Gleichgewicht entscheidet die
kleinere Ticketnummer. Mit Speicherleck-Prüfung wie in der Prüfung.

## Aufgabe

In `tasks.hpp` sind vier Funktionen vorgegeben (`PriorityQueue` ist
eine einfach verkettete Liste mit `head`; der vorderste Knoten ist
der "erste"):

1. `Node::before(other)` — `true`, wenn dieser Knoten vor `other`
   gehört: **höheres Gewicht zuerst**, bei Gleichstand die **kleinere
   Ticketnummer** zuerst
2. `~PriorityQueue()` — alle Knoten freigeben (sonst meldet `exit`
   ein Speicherleck!)
3. `pop()` — Ticketnummer des ersten Knotens liefern, Knoten
   entfernen und freigeben
4. `insert(weight, ticket_no)` — neuen Knoten **an der richtigen
   Stelle** einfügen (Liste bleibt nach `before` sortiert)

Der Harness (fertig) kennt: `before <W1> <T1> <W2> <T2>` (gibt
`true`/`false` aus und beendet), `create <L>` (baut eine Liste mit L
Zufallsknoten, deterministisch), `insert <W> <T>` (`i`), `pop` (`p`),
`show` (`s`) und `exit` (`e`, prüft das Speicherleck).

**Eingabe** (Beispiel):

```
i 5 1
i 3 2
i 4 3
s
e
```

**Ausgabe** (Beispiel):

```
Queue=[(W=5,T=1),(W=4,T=3),(W=3,T=2)]
```

## Hinweise

- `before` ist das Fundament — zuerst schreiben, dann in `insert`
  wiederverwenden.
- `insert` mit **Vorgänger** laufen: wenn der neue Knoten vor dem Kopf
  gehört, Kopf austauschen; sonst laufen, bis der Nachfolger des
  Vorgängers hinter den neuen Knoten gehört, dann zwischenfügen.
- `pop` nur am Kopf arbeiten: Ticket merken, Kopf weiterziehen,
  alten Knoten `delete`n.
- Destructor: Knoten für Knoten `delete`n — das Leck-Protokoll im
  Harness zählt alle `new`/`delete` mit.

## Testen

- **In der App:** 🧪 Testen — die Testfälle liegen sichtbar in `tests/`
- **Im Terminal:** `./trainer test pruefung/29`
- **Ausprobieren:** ▶ Starten (App) bzw. `./trainer run pruefung/29`
