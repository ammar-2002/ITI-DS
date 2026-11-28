#include <iostream>

using namespace std;

class Node {
public:
  Node *prev;
  Node *next;
  int data;

  Node(int data) {
    this->data = data;
    this->next = NULL;
    this->prev = NULL;
  }
};

class LinkedList {
private:
  Node *head;
  Node *tail;
  int index;

  Node *getNodeUsingData(int data) {
    Node *current = head;
    while (current != NULL) {
      if (current->data == data) {
        return current;
      }
      current = current->next;
    }
    return NULL;
  }

public:
  LinkedList() {
    head = tail = NULL;
    index = -1;
  }

  int GetCount() { return index + 1; }

  void add(int data) {
    Node *node = new Node(data);
    index++;
    if (head == NULL) {
      head = tail = node;
    } else {
      tail->next = node;
      node->prev = tail;
      tail = node;
    }
  }

  void InsertAfter(int data, int afterData) {
    Node *target = getNodeUsingData(afterData);
    if (target == NULL) {
      cout << "Node containing " << afterData << " not found!" << endl;
      return;
    }

    Node *node = new Node(data);
    if (target == tail) {
      tail->next = node;
      node->prev = tail;
      tail = node;
    } else {
      Node *nextNode = target->next;
      node->next = nextNode;
      node->prev = target;
      target->next = node;
      nextNode->prev = node;
    }
    index++;
  }

  void InsertBefore(int data, int beforeData) {
    Node *target = getNodeUsingData(beforeData);
    if (target == NULL) {
      cout << "Node containing " << beforeData << " not found!" << endl;
      return;
    }

    Node *node = new Node(data);
    if (target == head) {
      node->next = head;
      head->prev = node;
      head = node;
    } else {
      Node *prevNode = target->prev;
      node->prev = prevNode;
      node->next = target;
      prevNode->next = node;
      target->prev = node;
    }
    index++;
  }

  Node *getNodeUsingIndex(int idx) {
    if (idx < 0 || idx > index)
      return NULL;

    Node *current;
    if (idx <= index / 2) {
      current = head;
      for (int i = 0; i < idx; i++) {
        current = current->next;
      }
    } else {
      current = tail;
      for (int i = index; i > idx; i--) {
        current = current->prev;
      }
    }

    return current;
  }

  int GetDataByIndex(int idx) {
    Node *node = getNodeUsingIndex(idx);
    if (node == NULL)
      throw out_of_range("Invalid LinkedList index");

    return node->data;
  }

  int &operator[](int idx) {
    Node *node = getNodeUsingIndex(idx);
    if (node == NULL)
      throw out_of_range("Invalid LinkedList index");

    return node->data;
  }

  void display() {
    Node *current = head;
    if (current == NULL) {
      cout << "Linked list Empty" << endl;
      return;
    }

    while (current != NULL) {
      cout << current->data << "\t";
      current = current->next;
    }
    cout << endl;
  }

  bool searchNodeBydata(int data) {
    Node *node = getNodeUsingData(data);
    return node != NULL;
  }

  void removeNode(int data) {
    Node *node = getNodeUsingData(data);
    if (node == NULL) {
      cout << "Element Not found to delete" << endl;
      return;
    }

    if (head == tail) {
      head = tail = NULL;
    } else if (node == head) {
      head = head->next;
      head->prev = NULL;
    } else if (node == tail) {
      tail = tail->prev;
      tail->next = NULL;
    } else {
      Node *B = node->prev;
      Node *C = node->next;
      B->next = C;
      C->prev = B;
    }

    index--;
    delete node;
  }

  ~LinkedList() {
    Node *current = head;
    while (current != NULL) {
      Node *nextNode = current->next;
      delete current;
      current = nextNode;
    }

    head = tail = NULL;
    index = -1;
  }
};

int main() {
  LinkedList mylist;

  cout << "========== Add ==========" << endl;

  mylist.add(10);
  mylist.add(20);
  mylist.add(30);
  mylist.add(40);
  mylist.add(50);

  mylist.display();

  cout << "\nCount = " << mylist.GetCount() << endl;

  cout << "\n========== InsertAfter ==========" << endl;

  // Insert 25 after 20
  mylist.InsertAfter(25, 20);

  // Insert 35 after 30
  mylist.InsertAfter(35, 30);

  // Insert 60 after tail (50)
  mylist.InsertAfter(60, 50);

  mylist.display();

  cout << "Count = " << mylist.GetCount() << endl;

  cout << "\n========== InsertBefore ==========" << endl;

  // Insert 5 before head (10)
  mylist.InsertBefore(5, 10);

  // Insert 15 before 20
  mylist.InsertBefore(15, 20);

  // Insert 45 before 50
  mylist.InsertBefore(45, 50);

  mylist.display();

  cout << "Count = " << mylist.GetCount() << endl;

  cout << "\n========== GetDataByIndex ==========" << endl;

  for (int i = 0; i < mylist.GetCount(); i++) {
    cout << "Index " << i << " = " << mylist.GetDataByIndex(i) << endl;
  }

  cout << "\n========== Operator [] ==========" << endl;

  cout << "mylist[0] = " << mylist[0] << endl;
  cout << "mylist[3] = " << mylist[3] << endl;
  cout << "mylist[6] = " << mylist[6] << endl;

  cout << "\n========== Modify using [] ==========" << endl;

  // Change the value at index 0
  mylist[0] = 100;

  // Change the value at index 3
  mylist[3] = 200;

  mylist.display();

  cout << "\n========== Search ==========" << endl;

  if (mylist.searchNodeBydata(35)) {
    cout << "35 Found" << endl;
  } else {
    cout << "35 Not Found" << endl;
  }

  if (mylist.searchNodeBydata(999)) {
    cout << "999 Found" << endl;
  } else {
    cout << "999 Not Found" << endl;
  }

  cout << "\n========== Remove ==========" << endl;

  // Remove head
  mylist.removeNode(100);

  // Remove middle node
  mylist.removeNode(25);

  // Remove tail
  mylist.removeNode(60);

  mylist.display();

  cout << "Count = " << mylist.GetCount() << endl;

  cout << "\n========== Final Index Test ==========" << endl;

  for (int i = 0; i < mylist.GetCount(); i++) {
    cout << "mylist[" << i << "] = " << mylist[i] << endl;
  }

  return 0;
}