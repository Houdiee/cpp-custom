#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP

#include <stdexcept>
#include <string>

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
  ~LinkedList();
  LinkedList(const LinkedList<T> &other);
  LinkedList<T> &operator=(const LinkedList<T> &other);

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
};

template <typename T> void LinkedList<T>::throwNegativeBounds(int index) {
  throw std::out_of_range("Negative number " + std::to_string(index) + " is out of range");
}

template <typename T> void LinkedList<T>::throwBounds(int index) {
  throw std::out_of_range("Index " + std::to_string(index) + " is out of range");
}

template <typename T> void LinkedList<T>::throwBounds(int index, int length) {
  throw std::out_of_range("Index " + std::to_string(index) + " is out of range for length " + std::to_string(length));
}

template <typename T> LinkedList<T>::LinkedList() {
  head = nullptr;
  tail = nullptr;
  size = 0;
}

template <typename T> LinkedList<T>::~LinkedList() {
  auto curr = this->head;
  while (curr != nullptr) {
    auto next = curr->next;
    delete curr;
    curr = next;
  }
}

template <typename T> LinkedList<T>::LinkedList(const LinkedList<T> &other) {
  head = nullptr;
  tail = nullptr;
  size = 0;
  auto curr = other.head;
  while (curr != nullptr) {
    insertTail(curr->value);
    curr = curr->next;
  }
}

template <typename T> LinkedList<T> &LinkedList<T>::operator=(const LinkedList<T> &other) {
  if (this == &other) {
    return *this;
  }
  while (this->head != nullptr) {
    removeHead();
  }
  auto curr = other.head;
  while (curr != nullptr) {
    insertTail(curr->value);
    curr = curr->next;
  }
  return *this;
}

template <typename T> Node<T> *LinkedList<T>::getHead() { return this->head; }

template <typename T> Node<T> *LinkedList<T>::getTail() { return this->tail; }

template <typename T> Node<T> *LinkedList<T>::getIndex(int index) {
  if (index < 0) {
    throwNegativeBounds(index);
  }
  if (this->head == nullptr || index >= (int)this->size) {
    throwBounds(index, this->size);
  }

  int i = 0;
  for (auto curr = this->head; curr != nullptr; curr = curr->next) {
    if (i == index) {
      return curr;
    }
    i++;
  }
  throwBounds(index, this->size);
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
  auto newNode = new Node<T>(value);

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
  if (index > (int)this->size) {
    throwBounds(index, this->size);
  }
  if (index == 0) {
    return insertHead(value);
  }
  if (index == (int)this->size) {
    return insertTail(value);
  }

  auto *curr = this->head;
  for (int i = 0; i < index - 1; i++) {
    curr = curr->next;
  }

  auto newNode = new Node<T>(value);
  newNode->next = curr->next;
  curr->next = newNode;
  this->size++;
  return *this;
}

template <typename T> LinkedList<T> &LinkedList<T>::removeAt(int index) {
  if (index < 0) {
    throwNegativeBounds(index);
  }
  if (index >= (int)this->size) {
    throwBounds(index, this->size);
  }
  if (index == 0) {
    return removeHead();
  }
  if (index == (int)this->size - 1) {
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
      return *this;
    }
    i++;
  }

  throwBounds(index, this->size);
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
#endif
