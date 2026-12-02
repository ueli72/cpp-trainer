#pragma once

// ----------------------------------------------------------------------
// NOTE: Du brauchst vor allem zu wissen: CircularLinkedList hat eine
//       Membervariable sentinel vom Typ Node*.
// ----------------------------------------------------------------------


// Die Klasse CircularLinkedList enthält eine zirkulär verkettete Liste,
// die an der Membervariable sentinel beginnt, und bietet passende
// Funktionen (z. B. Einfügen eines Elements) sowie elementares
// Speichermanagement.

#include <cassert>
#include <iostream>
#include <stdexcept>
#include "Node.hpp"

class CircularLinkedList {

public:

  // der Einfachheit halber public
  Node* sentinel;

  // Konstruktor: eine leere Liste anlegen
  CircularLinkedList() {
    sentinel = new Node(0);
    sentinel->next = sentinel;
  }

  // TODO: implementieren
  ~CircularLinkedList();

  // TODO: implementieren
  void insertAtEnd(int value);

  // TODO: implementieren
  void insertAtBegin(int value);


  // ----------------------------------------------------------------------
  // NOTE: Du musst den Code weiter unten höchstwahrscheinlich nicht
  //       lesen oder verstehen.
  // ----------------------------------------------------------------------


  void show(std::ostream& out) const {
    out << "List=[";
    Node* node = sentinel->next;
    while (node->value != 0) {
      out << *node;
      if (node->next->value != 0) out << "=>";
      node = node->next;
    }
    out << "]";
  }


  // Kopieren verhindern
  CircularLinkedList(const CircularLinkedList&) = delete;
  CircularLinkedList operator=(const CircularLinkedList&) = delete;
};

std::ostream& operator<<(std::ostream& out, const CircularLinkedList& list) {
  list.show(out);
  return out;
}
