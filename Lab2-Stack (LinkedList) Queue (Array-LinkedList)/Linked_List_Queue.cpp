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

  ~Queue() {
    int temp;

    while (DeQueue(temp) != ERROR)
      ;
  }
};

int main() {
  Queue Q;
  int value;

  cout << "===== Linked List Queue Test =====" << endl;

  // Enqueue elements
  Q.EnQueue(10);
  Q.EnQueue(20);
  Q.EnQueue(30);

  if (Q.GetFront(value) == OK)
    cout << "Front: " << value << endl;

  if (Q.GetRear(value) == OK)
    cout << "Rear: " << value << endl;

  cout << "Size: " << Q.Size() << endl;

  // Dequeue one element
  cout << "\nDeQueue:" << endl;

  if (Q.DeQueue(value) == OK)
    cout << "Removed: " << value << endl;
  else
    cout << "Queue is empty!" << endl;

  if (Q.GetFront(value) == OK)
    cout << "Front: " << value << endl;

  if (Q.GetRear(value) == OK)
    cout << "Rear: " << value << endl;

  // Remove remaining elements
  cout << "\nDeQueue all elements:" << endl;

  while (Q.DeQueue(value) == OK) {
    cout << value << " ";
  }

  cout << "\nIs Empty: " << (Q.IsEmpty() ? "Yes" : "No") << endl;

  // Test empty dequeue
  cout << "\nDeQueue from empty queue: ";

  if (Q.DeQueue(value) == ERROR)
    cout << "ERROR" << endl;

  // Test empty Front and Rear
  cout << "\nGetFront from empty queue: ";

  if (Q.GetFront(value) == ERROR)
    cout << "ERROR" << endl;

  cout << "GetRear from empty queue: ";

  if (Q.GetRear(value) == ERROR)
    cout << "ERROR" << endl;

  // Test copy constructor
  cout << "\n===== Copy Constructor Test =====" << endl;

  Q.EnQueue(100);
  Q.EnQueue(200);

  Queue Q2(Q);

  Q2.EnQueue(300);

  if (Q.GetRear(value) == OK)
    cout << "Original Queue Rear: " << value << endl;

  if (Q2.GetRear(value) == OK)
    cout << "Copied Queue Rear: " << value << endl;

  cout << "Original Queue Size: " << Q.Size() << endl;
  cout << "Copied Queue Size: " << Q2.Size() << endl;

  return 0;
}
