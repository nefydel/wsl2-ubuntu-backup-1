#include "LinkedList.hpp"

#include <stdexcept>
namespace dsa {
LinkedList::Node::Node(int value) : value(value) {};
LinkedList::LinkedList(int value) : head(new Node(value)) {}
LinkedList::LinkedList() {};

void LinkedList::append(int value) {
  Node* node = new Node(value);
  size++;

  if (!head) {
    head = node;
    return;
  };

  Node* current = head;
  while (current->next) current = current->next;
  current->next = node;
}

void LinkedList::prepend(int value) {
  Node* node = new Node(value);
  node->next = head;
  head = node;
  size++;
}

void LinkedList::insert(int value, size_t index) {
  if (index > size || index < 0)
    throw std::out_of_range("Index given: " + std::to_string(index) +
                            " | List size: " + std::to_string(size));

  if (index == size) {
    append(value);
    return;
  }

  if (index == 0) {
    prepend(value);
    return;
  };

  size++;

  Node* node = new Node(value);
  Node* current = head;
  for (size_t i = 0; i < index - 1; i++, current = current->next);
  node->next = current->next;
  current->next = node;
}

int LinkedList::pop(size_t index) {
  if (index >= size || index < 0 || !head)
    throw std::out_of_range("Index given: " + std::to_string(index) +
                            " | List size: " + std::to_string(size));

  size--;

  if (index == 0) {
    int headValue = head->value;
    Node* headNext = head->next;
    delete head;
    head = headNext;
    return headValue;
  }

  Node* current = head;
  for (size_t i = 0; i < index - 1; i++, current = current->next);
  Node* toPop = current->next;
  int toPopValue = current->next->value;
  current->next = toPop->next;
  delete toPop;
  return toPopValue;
}

void LinkedList::remove(size_t index) {
  if (index >= size || index < 0 || !head)
    throw std::out_of_range("Index given: " + std::to_string(index) +
                            " | List size: " + std::to_string(size));

  size--;

  if (index == 0) {
    Node* headNext = head->next;
    delete head;
    head = headNext;
    return;
  }

  Node* current = head;
  for (size_t i = 0; i < index - 1; i++, current = current->next);
  Node* toPop = current->next;
  current->next = toPop->next;
  delete toPop;
}

int LinkedList::get(size_t index) {
  if (index >= size || index < 0 || !head)
    throw std::out_of_range("Index given: " + std::to_string(index) +
                            " | List size: " + std::to_string(size));

  if (index == 0) return head->value;

  Node* current = head;
  for (size_t i = 0; i < index; i++, current = current->next);
  return current->value;
}

std::string LinkedList::toString() {
  std::string linkedListString = "";
  Node* current = head;

  while (current) {
    linkedListString.append(std::to_string(current->value) + " -> ");
    current = current->next;
  }

  linkedListString.append("nullptr");
  return linkedListString;
}

LinkedList::~LinkedList() {
  Node* current = head;
  while (current) {
    Node* currentNext = current->next;
    delete current;
    current = currentNext;
  }
}
};  // namespace dsa
