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
    Node *current = head;
    Node *prev = NULL;
    Node *next = NULL;

    while (current != NULL) {
      next = current->prev;
      current->prev = prev;
      prev = current;
      current = next;
    }

    head = prev;
  }

public:
  Stack() { head = NULL; }

  Stack(const Stack &s) {
    head = NULL;

    Node *temp = s.head;

    while (temp != NULL) {
      push(temp->data);
      temp = temp->prev;
    }

    reverse_stack();
  }

  void push(int data) {
    Node *node = new Node(data);
    node->prev = head;
    head = node;
  }

  status_t pop(int &data) {
    if (head == NULL)
      return ERROR;

    Node *temp = head;
    data = temp->data;
    head = head->prev;

    delete temp;
    return OK;
  }

  status_t Top(int &data) {
    if (head == NULL)
      return ERROR;

    data = head->data;
    return OK;
  }

  bool IsEmpty() { return head == NULL; }

  void clear() {
    int temp;
    while (pop(temp) != ERROR)
      ;
  }

  ~Stack() { clear(); }
};

class Queue {
private:
  Stack StackIn;
  Stack StackOut;
  int Count;

public:
  Queue() { Count = 0; }

  Queue(const Queue &q) : StackIn(q.StackIn), StackOut(q.StackOut) {
    Count = q.Count;
  }

  void EnQueue(int num) {
    StackIn.push(num);
    Count++;
  }

  status_t DeQueue(int &data) {
    if (IsEmpty())
      return ERROR;

    if (StackOut.IsEmpty()) {
      int temp;

      while (StackIn.pop(temp) == OK) {
        StackOut.push(temp);
      }
    }

    StackOut.pop(data);
    Count--;

    return OK;
  }

  status_t GetFront(int &data) {
    if (IsEmpty())
      return ERROR;

    if (StackOut.IsEmpty()) {
      int temp;

      while (StackIn.pop(temp) == OK) {
        StackOut.push(temp);
      }
    }

    return StackOut.Top(data);
  }

  status_t GetRear(int &data) {
    if (IsEmpty())
      return ERROR;

    if (!StackIn.IsEmpty()) {
      return StackIn.Top(data);
    }

    Stack tempStack;
    int temp;

    while (StackOut.pop(temp) == OK) {
      tempStack.push(temp);
    }

    if (tempStack.pop(data) == ERROR)
      return ERROR;

    StackOut.push(data);

    while (tempStack.pop(temp) == OK) {
      StackOut.push(temp);
    }

    return OK;
  }

  bool IsEmpty() { return Count == 0; }

  int Size() { return Count; }

  void Clear() {
    StackIn.clear();
    StackOut.clear();
    Count = 0;
  }

  ~Queue() { Clear(); }
};

int main() {
  Queue Q;
  int value;

  cout << "===== Queue Using Two Stacks =====" << endl;

  Q.EnQueue(10);
  Q.EnQueue(20);
  Q.EnQueue(30);

  cout << "Size: " << Q.Size() << endl;

  if (Q.GetFront(value) == OK)
    cout << "Front: " << value << endl;

  if (Q.GetRear(value) == OK)
    cout << "Rear: " << value << endl;

  cout << "\nDeQueue:" << endl;

  if (Q.DeQueue(value) == OK)
    cout << "Removed: " << value << endl;

  if (Q.GetFront(value) == OK)
    cout << "Front: " << value << endl;

  if (Q.GetRear(value) == OK)
    cout << "Rear: " << value << endl;

  cout << "\nDeQueue all:" << endl;

  while (Q.DeQueue(value) == OK) {
    cout << value << " ";
  }

  cout << endl;

  cout << "Is Empty: " << (Q.IsEmpty() ? "Yes" : "No") << endl;

  cout << "\nDeQueue from empty queue: ";

  if (Q.DeQueue(value) == ERROR)
    cout << "ERROR" << endl;

  return 0;
}
