#include <iostream>
using namespace std;

class BinarySearchTree {
 private:
  class Node {
   public:
    int value;
    Node* left;
    Node* right;

    Node(int value) : value(value) {};
  };

 public:
  Node* root = new Node(5);

  void insert(int value, Node* current) {
    if (value < current->value) {
      if (!current->left) {
        current->left = new Node(value);
        return;
      }

      insert(value, current->left);

    } else if (value > current->value) {
      if (!current->right) {
        current->right = new Node(value);
        return;
      }

      insert(value, current->right);

    } else
      return;
  }

  bool find(int value, Node* current) {
    if (value == current->value) return true;

    if (current->left) {
      if (find(value, current->left)) return true;
    }

    if (current->right) {
      if (find(value, current->right)) return true;
    }

    return false;
  }

  Node* remove(int value, Node* current) {
    if (value < current->value) {
      if (current->left) {
        current->left = remove(value, current->left);
      }
    } else if (value > current->value) {
      if (current->right) {
        current->right = remove(value, current->right);
      }
    } else {
      if (!current->left && !current->right) {
        // Removing Leaf Node
        delete current;
        return nullptr;

      } else if (current->left && current->right) {
        // Removing Binary Node (2 children)
        Node* left = current->left;
        Node* right = current->right;

        delete current;
        left->right = right;
        return left;

      } else {
        // Removing Unary Node (1 child)
        Node* child;

        if (current->left)
          child = current->left;
        else
          child = current->right;

        delete current;
        return child;
      }
    }

    return current;
  }

  void printDepthFirst(Node* current) {
    cout << current->value << " ";
    if (current->left) printDepthFirst(current->left);
    if (current->right) printDepthFirst(current->right);
  }
};

int main() {
  BinarySearchTree bst;

  // Adding Nodes
  bst.insert(2, bst.root);
  bst.insert(1, bst.root);
  bst.insert(4, bst.root);
  bst.insert(6, bst.root);

  // Displaying Tree
  bst.printDepthFirst(bst.root);
  cout << endl;

  // Removing Binary Node '2'
  bst.remove(2, bst.root);

  // Displaying Tree
  bst.printDepthFirst(bst.root);
  cout << endl;

  return 0;
}
