#pragma once
#include <string>
namespace dsa {
struct LinkedList {
  struct Node {
    int value;
    Node* next = nullptr;
    Node(int value);
  };

  Node* head = nullptr;
  size_t size = 0;

  LinkedList(int value);
  LinkedList();

  LinkedList(const LinkedList&) = delete;
  LinkedList& operator=(const LinkedList&) = delete;

  void append(int value);
  void prepend(int value);
  void insert(int value, size_t index);
  int pop(size_t index);
  void remove(size_t index);
  int get(size_t index);
  std::string toString();
  ~LinkedList();
};
}  // namespace dsa
