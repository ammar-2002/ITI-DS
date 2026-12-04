#include <iostream>

using namespace std;

class Node {
public:
  int data;
  Node *next;

  Node(int value) {
    data = value;
    next = nullptr;
  }
};

class Array {
private:
  Node *head;
  int size;

public:
  Array() {
    head = nullptr;
    size = 0;
  }

  void insert(int index, int value) {
    if (index < 0 || index > size) {
      cout << "Invalid index\n";
      return;
    }

    Node *newNode = new Node(value);

    if (index == 0) {
      newNode->next = head;
      head = newNode;
    } else {
      Node *temp = head;

      for (int i = 0; i < index - 1; i++) {
        temp = temp->next;
      }

      newNode->next = temp->next;
      temp->next = newNode;
    }

    size++;
  }

  void remove(int index) {
    if (index < 0 || index >= size) {
      cout << "Invalid index\n";
      return;
    }

    Node *temp = head;

    if (index == 0) {
      head = head->next;
      delete temp;
    } else {
      for (int i = 0; i < index - 1; i++) {
        temp = temp->next;
      }

      Node *deletedNode = temp->next;
      temp->next = deletedNode->next;
      delete deletedNode;
    }

    size--;
  }

  int get(int index) {
    if (index < 0 || index >= size) {
      cout << "Invalid index\n";
      return -1;
    }

    Node *temp = head;

    for (int i = 0; i < index; i++) {
      temp = temp->next;
    }

    return temp->data;
  }

  void set(int index, int value) {
    if (index < 0 || index >= size) {
      cout << "Invalid index\n";
      return;
    }

    Node *temp = head;

    for (int i = 0; i < index; i++) {
      temp = temp->next;
    }

    temp->data = value;
  }

  void display() {
    Node *temp = head;

    cout << "[ ";

    while (temp != nullptr) {
      cout << temp->data << " ";
      temp = temp->next;
    }

    cout << "]\n";
  }

  int &operator[](int index) {
    if (index < 0 || index >= size) {
      throw out_of_range("Invalid index");
    }

    Node *temp = head;

    for (int i = 0; i < index; i++) {
      temp = temp->next;
    }

    return temp->data;
  }

  void bubbleSortMethod() {
    int n = this->getSize();

    for (int i = 0; i < n - 1; i++) {
      for (int j = 0; j < n - i - 1; j++) {

        if ((*this)[j] > (*this)[j + 1]) {
          int temp = (*this)[j];

          (*this)[j] = (*this)[j + 1];
          (*this)[j + 1] = temp;
        }
      }
    }
  }

  void selectionSortMethod() {
    int n = this->getSize();

    for (int i = 0; i < n - 1; i++) {
      int minIndex = i;

      for (int j = i + 1; j < n; j++) {
        if ((*this)[j] < (*this)[minIndex]) {
          minIndex = j;
        }
      }

      if (minIndex != i) {
        int temp = (*this)[i];
        (*this)[i] = (*this)[minIndex];
        (*this)[minIndex] = temp;
      }
    }
  }

  int getSize() { return size; }

  bool isEmpty() { return head == nullptr; }

  ~Array() {
    Node *temp;

    while (head != nullptr) {
      temp = head;
      head = head->next;
      delete temp;
    }
  }
};

void selectionSortFunction(Array &arr) {
  int n = arr.getSize();

  for (int i = 0; i < n - 1; i++) {
    int minIndex = i;

    for (int j = i + 1; j < n; j++) {
      if (arr[j] < arr[minIndex]) {
        minIndex = j;
      }
    }

    if (minIndex != i) {
      int temp = arr[i];
      arr[i] = arr[minIndex];
      arr[minIndex] = temp;
    }
  }
}

int main() {
  // Test 1: Selection Sort as a standalone function
  Array arr1;

  arr1.insert(0, 5);
  arr1.insert(1, 3);
  arr1.insert(2, 8);
  arr1.insert(3, 1);
  arr1.insert(4, 2);

  cout << "===== Bubble Sort Function =====" << endl;

  cout << "Before sorting: ";
  arr1.display();

  selectionSortFunction(arr1);

  cout << "After sorting:  ";
  arr1.display();

  // Test 2: Bubble Sort as a class method
  Array arr2;

  arr2.insert(0, 9);
  arr2.insert(1, 4);
  arr2.insert(2, 7);
  arr2.insert(3, 2);
  arr2.insert(4, 6);

  cout << "\n===== Selection Sort Method =====" << endl;

  cout << "Before sorting: ";
  arr2.display();

  arr2.selectionSortMethod();

  cout << "After sorting:  ";
  arr2.display();

  return 0;
}