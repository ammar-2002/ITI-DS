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

status_t factorial(int num, int &result) {
  if (num == 0) {
    result = 1;
    return OK;
  }
  if (num < 0)
    return ERROR;

  Stack fact;
  for (int i = num; i > 0; i--)
    fact.push(i);

  int value = 0;
  fact.pop(value);
  result = value;
  while (fact.pop(value) != ERROR) {
    result = result * value;
  }
  return OK;
}

int main() {
  int num;
  int result;

  // =========================
  // Test 1: Factorial of 5
  // =========================
  cout << "===== Test 1: Factorial of 5 =====" << endl;

  num = 5;
  if (factorial(num, result) == OK)
    cout << num << "! = " << result << endl;
  else
    cout << "Invalid input!" << endl;

  // =========================
  // Test 2: Factorial of 0
  // =========================
  cout << "\n===== Test 2: Factorial of 0 =====" << endl;

  num = 0;
  if (factorial(num, result) == OK)
    cout << num << "! = " << result << endl;
  else
    cout << "Invalid input!" << endl;

  // =========================
  // Test 3: Factorial of 1
  // =========================
  cout << "\n===== Test 3: Factorial of 1 =====" << endl;

  num = 1;
  if (factorial(num, result) == OK)
    cout << num << "! = " << result << endl;
  else
    cout << "Invalid input!" << endl;

  // =========================
  // Test 4: Factorial of 7
  // =========================
  cout << "\n===== Test 4: Factorial of 7 =====" << endl;

  num = 7;
  if (factorial(num, result) == OK)
    cout << num << "! = " << result << endl;
  else
    cout << "Invalid input!" << endl;

  // =========================
  // Test 5: Negative input
  // =========================
  cout << "\n===== Test 5: Negative Input =====" << endl;

  num = -5;
  if (factorial(num, result) == OK)
    cout << num << "! = " << result << endl;
  else
    cout << "Error: Factorial is not defined for negative numbers." << endl;

  // =========================
  // Test 6: User Input
  // =========================
  cout << "\n===== Test 6: User Input =====" << endl;

  cout << "Enter a number: ";
  cin >> num;

  if (factorial(num, result) == OK)
    cout << num << "! = " << result << endl;
  else
    cout << "Error: Invalid input!" << endl;

  return 0;
}