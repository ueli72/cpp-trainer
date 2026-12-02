#pragma once

#include <cassert>
#include "CircularLinkedList.hpp"



// PRE:  value > 0
// POST: fügt einen neuen Knoten mit value am ANFANG der Liste ein
//       (direkt hinter den Sentinel)
void CircularLinkedList::insertAtBegin(int value) {
  assert(value > 0);
  // TODO: neuen Knoten anlegen und hinter den Sentinel hängen.
  //   Vorsicht: erst den neuen Knoten EINFÜGEN (seinen next-Zeiger
  //   setzen), dann erst sentinel->next umhängen — sonst verlierst
  //   du den Rest der Liste.
}

// PRE:  value > 0
// POST: fügt einen neuen Knoten mit value am ENDE der Liste ein
//       (direkt VOR den Sentinel)
void CircularLinkedList::insertAtEnd(int value) {
  assert(value > 0);
  // TODO: solange weiterlaufen, bis du beim Sentinel ankommst,
  //   dann den neuen Knoten einfügen.
}

// POST: Destructor: gibt ALLE Knoten der Liste frei — auch den
//       Sentinel. Sonst meldet exitSafe am Ende ein Speicherleck.
CircularLinkedList::~CircularLinkedList() {
  // TODO: Knoten für Knoten freigeben (delete), bis du wieder beim
  //   Sentinel angekommen bist — und zuletzt den Sentinel selbst.
}
