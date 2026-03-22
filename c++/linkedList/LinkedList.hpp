# ifndef LINKEDLIST_HPP
# define LINKEDLIST_HPP

# include <stdexcept>
# include <sstream>

template <typename T>
class LinkedList {
private:
    class Node {
    public:
        T value;
        Node* next;
        Node(T val) : value(val), next(nullptr) {}
    };

    Node* head;
    int size;

public:
    LinkedList() : head(nullptr), size(0) {}
    LinkedList(T value) {
        head = new Node(value);
        size = 1;
    }

    ~LinkedList() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    LinkedList<T>* prepend(T value) {
        Node* node = new Node(value);
        node->next = head;
        head = node;
        size++;
        return this;
    }

    LinkedList<T>* append(T value) {
        Node* node = new Node(value);
        if (!head) {
            head = node;
        } else {
            Node* current = head;
            while (current->next) current = current->next;
            current->next = node;
        }
        size++;
        return this;
    }

    LinkedList<T>* insert(int index, T value) {
        if (index < 0 || index > size) throw std::out_of_range("Index out of range");
        if (index == 0) return prepend(value);

        Node* node = new Node(value);
        Node* current = head;
        for (int i = 0; i < index - 1; i++) current = current->next;
        node->next = current->next;
        current->next = node;
        size++;
        return this;
    }

    LinkedList<T>* set(int index, T value) {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
        Node* current = head;
        for (int i = 0; i < index; i++) current = current->next;
        current->value = value;
        return this;
    }

    LinkedList<T>* remove(int index) {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
        Node* toDelete;
        if (index == 0) {
            toDelete = head;
            head = head->next;
        } else {
            Node* current = head;
            for (int i = 0; i < index - 1; i++) current = current->next;
            toDelete = current->next;
            current->next = toDelete->next;
        }
        delete toDelete;
        size--;
        return this;
    }

    T get(int index) {
        if (index < 0 || index >= size) throw std::out_of_range("Index out of range");
        Node* current = head;
        for (int i = 0; i < index; i++) current = current->next;
        return current->value;
    }

    int getSize() { return size; }

    std::string toString() {
        std::ostringstream oss;
        Node* current = head;
        while (current) {
            oss << current->value << " -> ";
            current = current->next;
        }
        oss << "nullptr";
        return oss.str();
    }    

    LinkedList<T>* reversed() {
        Node* prev = nullptr;
        Node* current = head;
        Node* next = nullptr;
        while (current) {
            next = current->next;
            current->next = prev;
            prev = current;
            current = next;
        }
        head = prev;
        return this;
    }
};

# endif
