
#include <iostream>

using namespace std;

enum status_t { OK = 0, ERROR = 1 };

class CircularList {
private:
  static const int SIZE = 5;

  int Q[SIZE];
  int Head;
  int Tail;
  int Count;

public:
  CircularList() {
    Head = -1;
    Tail = -1;
    Count = 0;
  }

  void EnQueue(int num) {
    if (IsFull())
      return;

    if (IsEmpty()) {
      Head = 0;
      Tail = 0;
    } else {
      Tail = (Tail + 1) % SIZE;
    }

    Q[Tail] = num;
    Count++;
  }

  status_t DeQueue(int &data) {
    if (IsEmpty())
      return ERROR;

    data = Q[Head];

    if (Count == 1) {
      Head = -1;
      Tail = -1;
    } else {
      Head = (Head + 1) % SIZE;
    }

    Count--;

    return OK;
  }

  int Front() {
    if (IsEmpty())
      return -1;

    return Q[Head];
  }

  int Back() {
    if (IsEmpty())
      return -1;

    return Q[Tail];
  }

  bool IsEmpty() { return Count == 0; }

  bool IsFull() { return Count == SIZE; }

  int Size() { return Count; }
};

int main() {
  CircularList Q;
  int value;

  cout << "===== Circular Queue Test =====" << endl;

  Q.EnQueue(10);
  Q.EnQueue(20);
  Q.EnQueue(30);

  cout << "Front: " << Q.Front() << endl;
  cout << "Back: " << Q.Back() << endl;
  cout << "Size: " << Q.Size() << endl;

  cout << "\nDeQueue:" << endl;

  if (Q.DeQueue(value) == OK)
    cout << "Removed: " << value << endl;
  else
    cout << "Queue is empty!" << endl;

  cout << "Front: " << Q.Front() << endl;
  cout << "Back: " << Q.Back() << endl;

  Q.EnQueue(40);
  Q.EnQueue(50);
  Q.EnQueue(60);

  cout << "\nIs Full: " << (Q.IsFull() ? "Yes" : "No") << endl;

  cout << "\nDeQueue all elements:" << endl;

  while (Q.DeQueue(value) == OK) {
    cout << value << " ";
  }

  cout << "\nIs Empty: " << (Q.IsEmpty() ? "Yes" : "No") << endl;

  return 0;
}
