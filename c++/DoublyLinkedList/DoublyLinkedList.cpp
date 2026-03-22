#include <iostream>
using namespace std;

class DoublyLinkedList {
 private:
  class Node {
   public:
    Node* previous;
    string* value;
    Node* next;

    Node(string value)
        : value(new string(value)), previous(nullptr), next(nullptr) {}

    ~Node() { delete value; }
  };

 public:
  Node* head;
  Node* tail;
  size_t size = 0;

  DoublyLinkedList(string value)
      : head(new Node(value)), tail(new Node(value)) {};

  DoublyLinkedList() : head(nullptr), tail(nullptr) {};

  void insert(size_t index, string value) {
    if (index < 0 || index > size) {
      throw out_of_range("Index given: " + to_string(index) +
                         " | List size: " + to_string(size));
    }

    Node* node = new Node(value);

    if (!head || !tail) {
      head = node;
      tail = node;
      size++;
      return;
    }

    if (index == 0) {
      node->next = head;
      head->previous = node;
      head = node;
      size++;
      return;
    }

    if (index == size) {
      node->previous = tail;
      tail->next = node;
      tail = node;
      size++;
      return;
    }

    Node* current;

    if (index <= size / 2) {
      current = head;
      for (size_t i = 0; i < index; i++) {
        current = current->next;
      }

    } else {
      current = tail;
      for (size_t i = size - 1; i > index; i--) {
        current = current->previous;
      }
    }

    Node* previous = current->previous;
    previous->next = node;
    current->previous = node;
    node->previous = previous;
    node->next = current;

    size++;
  }

  int find(string value) {
    Node* current = head;
    size_t currentIndex = 0;
    while (current) {
      if (*(current->value) == value) {
        return currentIndex;
      }

      current = current->next;
      currentIndex++;
    }
    return -1;
  }

  void remove(size_t index) {
    if (index < 0 || index >= size) {
      throw out_of_range("Index given: " + to_string(index) +
                         " | List size: " + to_string(size));
    }

    if (!head || !tail) {
      return;
    }

    if (index == 0) {
      Node* headNext = head->next;
      delete head;
      headNext->previous = nullptr;
      head = headNext;
      size--;
      return;
    }

    if (index == size - 1) {
      Node* tailPrevious = tail->previous;
      delete tail;
      tailPrevious->next = nullptr;
      tail = tailPrevious;
      size--;
      return;
    }

    Node* current;

    if (index <= size / 2) {
      current = head;
      for (size_t i = 0; i < index; i++) {
        current = current->next;
      }

    } else {
      current = tail;
      for (size_t i = size - 1; i > index; i--) {
        current = current->previous;
      }
    }

    Node* previous = current->previous;
    Node* next = current->next;

    previous->next = next;
    next->previous = previous;

    delete current;

    size--;
  }

  void display() {
    Node* current = head;
    while (current) {
      cout << *(current->value) << " -> ";
      current = current->next;
    }
    cout << "nullptr" << endl;
  }

  ~DoublyLinkedList() {
    Node* current = head;
    while (current) {
      delete current;
      current = current->next;
    }
  }
};

int main() {
  DoublyLinkedList dll;

  dll.insert(0, "A");
  dll.insert(1, "B");
  dll.insert(2, "C");
  dll.insert(3, "D");
  dll.insert(4, "E");

  dll.insert(3, "Z");
  dll.insert(1, "V");

  dll.display();

  cout << dll.find("E") << endl;

  dll.remove(0);
  dll.display();

  dll.remove(5);
  dll.display();

  dll.remove(2);
  dll.display();

  return 0;
}
