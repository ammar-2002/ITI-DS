#include <iostream>

using namespace std;

enum status_t { OK = 0, ERROR = 1 };

class Node {
public:
  int data;
  Node *next;

  Node(int data) {
    this->data = data;
    this->next = NULL;
  }
};

class Queue {
private:
  Node *Front;
  Node *Rear;
  int Count;

public:
  Queue() {
    Front = NULL;
    Rear = NULL;
    Count = 0;
  }

  Queue(const Queue &q) {
    Front = NULL;
    Rear = NULL;
    Count = 0;

    Node *temp = q.Front;

    while (temp != NULL) {
      EnQueue(temp->data);
      temp = temp->next;
    }
  }

  Queue &operator=(const Queue &q) = delete;

  void EnQueue(int num) {
    Node *node = new Node(num);

    if (IsEmpty()) {
      Front = node;
      Rear = node;
    } else {
      Rear->next = node;
      Rear = node;
    }

    Count++;
  }

  status_t DeQueue(int &data) {
    if (IsEmpty())
      return ERROR;

    Node *temp = Front;
    data = temp->data;

    Front = Front->next;

    delete temp;
    Count--;

    if (Front == NULL)
      Rear = NULL;

    return OK;
  }

  status_t GetFront(int &data) {
    if (IsEmpty())
      return ERROR;

    data = Front->data;
    return OK;
  }

  status_t GetRear(int &data) {
    if (IsEmpty())
      return ERROR;

    data = Rear->data;
    return OK;
  }

  bool IsEmpty() { return Front == NULL; }

  int Size() { return Count; }

  void Clear() {
    int temp;

    while (DeQueue(temp) != ERROR)
      ;
  }

  ~Queue() { Clear(); }
};

class Stack {
private:
  Queue Q1;
  Queue Q2;

public:
  Stack() {}

  Stack(const Stack &s) : Q1(s.Q1), Q2(s.Q2) {}

  void push(int data) {
    int temp;

    while (Q1.DeQueue(temp) == OK) {
      Q2.EnQueue(temp);
    }

    Q1.EnQueue(data);

    while (Q2.DeQueue(temp) == OK) {
      Q1.EnQueue(temp);
    }
  }

  status_t pop(int &data) { return Q1.DeQueue(data); }

  status_t Top(int &data) { return Q1.GetFront(data); }

  bool IsEmpty() { return Q1.IsEmpty(); }

  int Size() { return Q1.Size(); }

  void clear() {
    Q1.Clear();
    Q2.Clear();
  }

  ~Stack() { clear(); }
};

int main() {
  Stack S;
  int value;

  cout << "===== Stack Using Two Queues =====" << endl;

  // Push elements
  S.push(10);
  S.push(20);
  S.push(30);

  cout << "Size: " << S.Size() << endl;

  if (S.Top(value) == OK)
    cout << "Top: " << value << endl;

  // Pop one element
  cout << "\nPop:" << endl;

  if (S.pop(value) == OK)
    cout << "Removed: " << value << endl;
  else
    cout << "Stack is empty!" << endl;

  if (S.Top(value) == OK)
    cout << "Top: " << value << endl;

  cout << "Size: " << S.Size() << endl;

  // Pop all elements
  cout << "\nPop all elements:" << endl;

  while (S.pop(value) == OK) {
    cout << value << " ";
  }

  cout << endl;

  cout << "Is Empty: " << (S.IsEmpty() ? "Yes" : "No") << endl;

  // Test empty pop
  cout << "\nPop from empty stack: ";

  if (S.pop(value) == ERROR)
    cout << "ERROR" << endl;

  // Test empty Top
  cout << "\nTop from empty stack: ";

  if (S.Top(value) == ERROR)
    cout << "ERROR" << endl;

  // Test copy constructor
  cout << "\n===== Copy Constructor Test =====" << endl;

  S.push(100);
  S.push(200);

  Stack S2(S);

  S2.push(300);

  if (S.Top(value) == OK)
    cout << "Original Stack Top: " << value << endl;

  if (S2.Top(value) == OK)
    cout << "Copied Stack Top: " << value << endl;

  cout << "Original Stack Size: " << S.Size() << endl;
  cout << "Copied Stack Size: " << S2.Size() << endl;

  return 0;
}
