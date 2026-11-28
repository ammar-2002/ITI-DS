#include <iostream>

using namespace std;

template <typename T> class MyVector {
private:
  T *arr;
  int size;
  int capacity;

  void resizeCapacity() {
    int newCapacity = capacity * 2;
    T *newArr = new T[newCapacity];
    for (int i = 0; i < size; i++) {
      newArr[i] = arr[i];
    }

    delete[] arr;
    arr = newArr;
    capacity = newCapacity;
  }

public:
  MyVector() {
    capacity = 2;
    size = 0;
    arr = new T[capacity];
  }

  MyVector(const MyVector &other) {
    size = other.size;
    capacity = other.capacity;
    arr = new T[capacity];
    for (int i = 0; i < size; i++) {
      arr[i] = other.arr[i];
    }
  }

  MyVector &operator=(const MyVector &other) {
    if (this == &other)
      return *this;

    T *newArr = new T[other.capacity];
    for (int i = 0; i < other.size; i++) {
      newArr[i] = other.arr[i];
    }

    delete[] arr;
    arr = newArr;
    size = other.size;
    capacity = other.capacity;
    return *this;
  }

  ~MyVector() { delete[] arr; }

  void push_back(const T &value) {
    if (size == capacity)
      resizeCapacity();

    arr[size] = value;
    size++;
  }

  void pop_back() {
    if (size == 0) {
      cout << "Vector is empty!" << endl;
      return;
    }

    size--;
  }

  void clear() { size = 0; }

  T &operator[](int index) {
    if (index < 0 || index >= size)
      throw out_of_range("Invalid Vector index");

    return arr[index];
  }

  const T &operator[](int index) const {
    if (index < 0 || index >= size)
      throw out_of_range("Invalid Vector index");

    return arr[index];
  }

  int getSize() const { return size; }

  int getCapacity() const { return capacity; }

  bool empty() const { return size == 0; }

  void display() const {
    if (size == 0) {
      cout << "Vector is empty!" << endl;
      return;
    }

    for (int i = 0; i < size; i++) {
      cout << arr[i] << "\t";
    }
    cout << endl;
  }
};

class Customer {
private:
  int id;
  string name;
  double balance;

public:
  Customer() {
    id = 0;
    name = "";
    balance = 0.0;
  }

  Customer(int id, string name, double balance) {
    this->id = id;
    this->name = name;
    this->balance = balance;
  }

  void display() const {
    cout << "ID: " << id << " | Name: " << name << " | Balance: " << balance
         << endl;
  }
};

ostream &operator<<(ostream &out, const Customer &c) {
  c.display();
  return out;
}

int main() {

  // =========================================
  // Test 1: int
  // =========================================

  cout << "========== INT VECTOR ==========" << endl;

  MyVector<int> numbers;

  cout << "Initial Size: " << numbers.getSize() << endl;
  cout << "Initial Capacity: " << numbers.getCapacity() << endl;

  numbers.push_back(10);
  numbers.push_back(20);

  cout << "\nAfter inserting 2 elements:" << endl;
  numbers.display();

  cout << "Size: " << numbers.getSize() << endl;
  cout << "Capacity: " << numbers.getCapacity() << endl;

  // Capacity should double from 2 to 4
  numbers.push_back(30);

  cout << "\nAfter inserting 3rd element:" << endl;
  numbers.display();

  cout << "Size: " << numbers.getSize() << endl;
  cout << "Capacity: " << numbers.getCapacity() << endl;

  numbers.push_back(40);
  numbers.push_back(50);

  // Capacity should double from 4 to 8
  cout << "\nAfter inserting 5 elements:" << endl;
  numbers.display();

  cout << "Size: " << numbers.getSize() << endl;
  cout << "Capacity: " << numbers.getCapacity() << endl;

  // =========================================
  // Test 2: Operator []
  // =========================================

  cout << "\n========== OPERATOR [] ==========" << endl;

  cout << "numbers[0] = " << numbers[0] << endl;
  cout << "numbers[2] = " << numbers[2] << endl;

  // Modify an element
  numbers[2] = 999;

  cout << "\nAfter modifying numbers[2]:" << endl;
  numbers.display();

  // =========================================
  // Test 3: pop_back()
  // =========================================

  cout << "\n========== POP BACK ==========" << endl;

  numbers.pop_back();

  numbers.display();

  cout << "Size: " << numbers.getSize() << endl;
  cout << "Capacity: " << numbers.getCapacity() << endl;

  // =========================================
  // Test 4: clear()
  // =========================================

  cout << "\n========== CLEAR ==========" << endl;

  numbers.clear();

  numbers.display();

  cout << "Size: " << numbers.getSize() << endl;
  cout << "Capacity: " << numbers.getCapacity() << endl;

  // =========================================
  // Test 5: double
  // =========================================

  cout << "\n========== DOUBLE VECTOR ==========" << endl;

  MyVector<double> prices;

  prices.push_back(10.5);
  prices.push_back(20.75);
  prices.push_back(99.99);

  prices.display();

  cout << "prices[1] = " << prices[1] << endl;

  prices[1] = 50.25;

  cout << "After modification:" << endl;
  prices.display();

  // =========================================
  // Test 6: string
  // =========================================

  cout << "\n========== STRING VECTOR ==========" << endl;

  MyVector<string> names;

  names.push_back("Ammar");
  names.push_back("Wael");
  names.push_back("Ahmed");

  names.display();

  names[1] = "Ali";

  cout << "\nAfter modification:" << endl;
  names.display();

  // =========================================
  // Test 7: Customer
  // =========================================

  cout << "\n========== CUSTOMER VECTOR ==========" << endl;

  MyVector<Customer> customers;

  customers.push_back(Customer(1, "Ammar", 1500.50));
  customers.push_back(Customer(2, "Wael", 2500.75));
  customers.push_back(Customer(3, "Ahmed", 3000.00));

  customers.display();

  // =========================================
  // Test 8: Copy constructor
  // =========================================

  cout << "\n========== COPY CONSTRUCTOR ==========" << endl;

  MyVector<int> copiedNumbers;

  copiedNumbers.push_back(100);
  copiedNumbers.push_back(200);
  copiedNumbers.push_back(300);

  MyVector<int> copy(copiedNumbers);

  cout << "Original:" << endl;
  copiedNumbers.display();

  cout << "Copy:" << endl;
  copy.display();

  // Modify the copy
  copy[0] = 999;

  cout << "\nAfter modifying the copy:" << endl;

  cout << "Original:" << endl;
  copiedNumbers.display();

  cout << "Copy:" << endl;
  copy.display();

  // =========================================
  // Test 9: Assignment operator
  // =========================================

  cout << "\n========== ASSIGNMENT OPERATOR ==========" << endl;

  MyVector<int> anotherVector;

  anotherVector = copiedNumbers;

  anotherVector.display();

  return 0;
}