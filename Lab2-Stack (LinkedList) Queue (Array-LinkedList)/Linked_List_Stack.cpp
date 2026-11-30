#include <iostream>

using namespace std;

enum status_t { OK = 0, ERROR = 1 };

class Node {
public:
  int data;
  Node *prev;

  Node(int data) {
    this->data = data;
    this->prev = NULL;
  }
};

class Stack {
private:
  Node *head;

  void reverse_stack() {
    Node *current = this->head;
    Node *prev = NULL;
    Node *next = NULL;

    while (current != NULL) {
      next = current->prev;
      current->prev = prev;
      prev = current;
      current = next;
    }

    this->head = prev;
  }

public:
  Stack() { this->head = NULL; }

  Stack(const Stack &s) {
    this->head = NULL;
    Node *temp = s.head;
    while (temp != NULL) {
      this->push(temp->data);
      temp = temp->prev;
    }

    this->reverse_stack();
  }

  void push(int data) {
    Node *node = new Node(data);
    node->prev = this->head;
    this->head = node;
  }

  status_t pop(int &data) {
    if (this->head == NULL)
      return ERROR;

    Node *temp = this->head;
    data = temp->data;
    this->head = temp->prev;
    delete temp;
    return OK;
  }

  void clear() {
    int temp;
    while (pop(temp) != ERROR)
      ;
  }

  ~Stack() {
    int temp;
    while (pop(temp) != ERROR)
      ;
  }
};

int main() {
  int value;

  // =========================
  // Test 1: Push
  // =========================
  cout << "===== Test 1: Push =====" << endl;

  Stack s1;
  s1.push(10);
  s1.push(20);
  s1.push(30);

  // Stack: 30 -> 20 -> 10

  // =========================
  // Test 2: Pop
  // =========================
  cout << "\n===== Test 2: Pop =====" << endl;

  if (s1.pop(value) == OK)
    cout << "Popped: " << value << endl; // 30

  if (s1.pop(value) == OK)
    cout << "Popped: " << value << endl; // 20

  // =========================
  // Test 3: Pop from empty stack
  // =========================
  cout << "\n===== Test 3: Empty Stack =====" << endl;

  if (s1.pop(value) == OK)
    cout << "Popped: " << value << endl;
  else
    cout << "Stack is empty. Pop failed." << endl;

  // =========================
  // Test 4: Push after empty
  // =========================
  cout << "\n===== Test 4: Push Again =====" << endl;

  s1.push(100);
  s1.push(200);

  if (s1.pop(value) == OK)
    cout << "Popped: " << value << endl; // 200

  if (s1.pop(value) == OK)
    cout << "Popped: " << value << endl; // 100

  // =========================
  // Test 5: Clear
  // =========================
  cout << "\n===== Test 5: Clear =====" << endl;

  s1.push(1);
  s1.push(2);
  s1.push(3);

  s1.clear();

  if (s1.pop(value) == ERROR)
    cout << "Stack is empty after clear." << endl;

  // =========================
  // Test 6: Copy Constructor
  // =========================
  cout << "\n===== Test 6: Copy Constructor =====" << endl;

  Stack original;
  original.push(10);
  original.push(20);
  original.push(30);

  Stack copied(original);

  cout << "Original stack pop: ";
  original.pop(value);
  cout << value << endl; // 30

  cout << "Copied stack pop: ";
  copied.pop(value);
  cout << value << endl; // 30

  // Modify original and verify copied stack is independent
  original.push(99);

  cout << "Original after modification: ";
  original.pop(value);
  cout << value << endl; // 99

  cout << "Copied remains unchanged: ";
  copied.pop(value);
  cout << value << endl; // 20

  // =========================
  // Test 7: Destructor
  // =========================
  cout << "\n===== Test 7: Destructor =====" << endl;

  {
    Stack temp;
    temp.push(5);
    temp.push(15);
    temp.push(25);

    cout << "Temporary stack created." << endl;
    cout << "Leaving scope; destructor will run." << endl;
  }

  cout << "Destructor completed." << endl;

  cout << "\n===== All Tests Completed =====" << endl;

  return 0;
}