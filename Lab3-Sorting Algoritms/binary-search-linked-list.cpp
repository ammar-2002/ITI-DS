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

  int binarySearchMethod(int target) {
    int left = 0;
    int right = getSize() - 1;

    while (left <= right) {
      int mid = left + (right - left) / 2;

      if ((*this)[mid] == target) {
        return mid;
      }

      if ((*this)[mid] < target) {
        left = mid + 1;
      } else {
        right = mid - 1;
      }
    }

    return -1;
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

int binarySearchFunction(Array &arr, int target) {
  int left = 0;
  int right = arr.getSize() - 1;

  while (left <= right) {
    int mid = left + (right - left) / 2;

    if (arr[mid] == target) {
      return mid;
    }

    if (arr[mid] < target) {
      left = mid + 1;
    } else {
      right = mid - 1;
    }
  }

  return -1;
}

int main() {
  Array arr1;

  arr1.insert(0, 9);
  arr1.insert(1, 3);
  arr1.insert(2, 11);
  arr1.insert(3, 1);
  arr1.insert(4, 7);
  arr1.insert(5, 5);

  cout << "===== Binary Search Function =====" << endl;

  cout << "Before sorting: ";
  arr1.display();

  // Sort before Binary Search
  arr1.selectionSortMethod();

  cout << "After sorting:  ";
  arr1.display();

  // Case 1: Target exists
  int target1 = 7;
  int result1 = binarySearchFunction(arr1, target1);

  if (result1 != -1) {
    cout << target1 << " found at index: " << result1 << endl;
  } else {
    cout << target1 << " not found" << endl;
  }

  // Case 2: Target does not exist
  int target2 = 20;
  int result2 = binarySearchFunction(arr1, target2);

  if (result2 != -1) {
    cout << target2 << " found at index: " << result2 << endl;
  } else {
    cout << target2 << " not found" << endl;
  }

  cout << "\n===== Binary Search Method =====" << endl;

  // Case 1: Target exists
  int target3 = 5;
  int result3 = arr1.binarySearchMethod(target3);

  if (result3 != -1) {
    cout << target3 << " found at index: " << result3 << endl;
  } else {
    cout << target3 << " not found" << endl;
  }

  // Case 2: Target does not exist
  int target4 = 15;
  int result4 = arr1.binarySearchMethod(target4);

  if (result4 != -1) {
    cout << target4 << " found at index: " << result4 << endl;
  } else {
    cout << target4 << " not found" << endl;
  }

  return 0;
}