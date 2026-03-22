#include <iostream>

#include "LinkedList.hpp"
int main() {
  dsa::LinkedList linkedList;

  linkedList.append(5);
  linkedList.append(10);
  linkedList.append(15);
  linkedList.append(20);
  linkedList.append(25);
  std::cout << linkedList.toString() << std::endl;
  std::cout << "Length: " << linkedList.size << std::endl;

  return 0;
}
