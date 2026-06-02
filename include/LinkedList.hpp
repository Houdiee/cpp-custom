// TODO: Add Copy, Move constructor
#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP
template <typename T> class LinkedList;
template <typename T> class Node {
  friend class LinkedList<T>;

private:
  T value;
  Node<T> *next;

public:
  Node(T value);
};

template <typename T> Node<T>::Node(T value) {
  this->value = value;
  this->next = nullptr;
}

template <typename T> class LinkedList {
private:
  Node<T> *head;
  Node<T> *tail;
  unsigned int size;

  void throwNegativeBounds(int index);
  void throwBounds(int index);
  void throwBounds(int index, int length);

public:
  LinkedList();

  Node<T> *getHead();
  Node<T> *getTail();
  Node<T> *getIndex(int index);

  LinkedList<T> &insertHead(T value);
  LinkedList<T> &insertTail(T value);
  LinkedList<T> &insertAt(int index, T value);

  LinkedList<T> &removeHead();
  LinkedList<T> &removeTail();
  LinkedList<T> &removeAt(int index);

  unsigned int length();

  ~LinkedList();
};

template <typename T> LinkedList<T>::LinkedList() {
  head = nullptr;
  tail = nullptr;
  size = 0;
}

template <typename T> Node<T> *LinkedList<T>::getHead() { return this->head; }

template <typename T> Node<T> *LinkedList<T>::getTail() { return this->tail; }

template <typename T> Node<T> *LinkedList<T>::getIndex(int index) {
  if (index < 0) {
    throwNegativeBounds(index);
  }
  if (this->head == nullptr) {
    throwBounds(index);
  }

  auto i = 0;
  for (auto curr = this->head; curr != nullptr; curr = curr->next) {
    if (i == index) {
      return curr;
    }
    i++;
  }
  throwBounds(index, i + 1);
}

template <typename T> LinkedList<T> &LinkedList<T>::insertHead(T value) {
  auto newNode = new Node<T>(value);
  if (this->head == nullptr) {
    this->head = newNode;
    this->tail = newNode;
  } else {
    newNode->next = this->head;
    this->head = newNode;
  }
  this->size++;
  return *this;
}

template <typename T> LinkedList<T> &LinkedList<T>::insertTail(T value) {
  auto newNode = new Node(value);

  if (this->head == nullptr) {
    this->head = newNode;
    this->tail = newNode;
    this->size++;
    return *this;
  }

  this->tail->next = newNode;
  this->tail = newNode;
  this->size++;
  return *this;
}

template <typename T> LinkedList<T> &LinkedList<T>::insertAt(int index, T value) {
  if (index < 0) {
    throwNegativeBounds(index);
  }
  if (index == 0) {
    return insertHead(value);
  }
  if (index == this->size) {
    return insertTail(value);
  }

  auto *curr = this->head;
  for (int i = 0; i < index - 1; i++) {
    if (curr == nullptr || curr->next == nullptr) {
      throwBounds(index, this->size);
    }
    curr = curr->next;
  }

  auto newNode = new Node(value);
  newNode->next = curr->next;
  curr->next = newNode;
  this->size++;
  return *this;
}

template <typename T> LinkedList<T> &LinkedList<T>::removeAt(int index) {
  if (index < 0) {
    throwNegativeBounds(index);
  }
  if (index == 0) {
    return removeHead();
  }
  if (index == this->size) {
    return removeTail();
  }

  int i = 0;
  for (Node<T> *curr = this->head; curr->next != nullptr; curr = curr->next) {
    if (i == index - 1) {
      auto target = curr->next;
      auto successorNode = target->next;
      delete target;
      curr->next = successorNode;

      this->size--;
      if (successorNode == nullptr) {
        this->tail = curr;
      }
      return *this;
    }
    i++;
  }

  throwBounds(i, i + 1);
}

template <typename T> LinkedList<T> &LinkedList<T>::removeHead() {
  if (this->head == nullptr) {
    throwBounds(0);
  }

  auto successorHead = this->head->next;
  delete this->head;
  this->head = successorHead;
  size--;

  if (this->head == nullptr) {
    this->tail = nullptr;
  }
  return *this;
}

template <typename T> LinkedList<T> &LinkedList<T>::removeTail() {
  if (this->tail == nullptr) {
    throwBounds(0);
  }

  if (this->tail == this->head) {
    delete this->head;
    this->head = nullptr;
    this->tail = nullptr;
    this->size--;
    return *this;
  }

  auto curr = this->head;
  while (curr->next != this->tail) {
    curr = curr->next;
  }
  delete this->tail;
  curr->next = nullptr;
  this->tail = curr;
  this->size--;
  return *this;
}

template <typename T> unsigned int LinkedList<T>::length() { return this->size; }

template <typename T> LinkedList<T>::~LinkedList() {
  auto curr = this->head;
  while (curr != nullptr) {
    auto next = curr->next;
    delete curr;
    curr = next;
  }
}

#include <stdexcept>
template <typename T> void throwNegativeBounds(int index) {
  throw std::out_of_range("Negative number " + std::to_string(index) + " is out of range");
}

template <typename T> void throwBounds(int index) {
  throw std::out_of_range("Index" + std::to_string(index) + " is out of range");
}

template <typename T> void throwBounds(int index, int length) {
  throw std::out_of_range("Index" + std::to_string(index) + " is out of range for length " + std::to_string(length));
}
#endif
