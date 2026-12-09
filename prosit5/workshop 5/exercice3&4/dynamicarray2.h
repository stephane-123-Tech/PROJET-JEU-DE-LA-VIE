#pragma once
#include <iostream>
#include <string>
using namespace std;

template <typename T>
class dynamicarray2 {
private:
  int count;
  int size;
  T* els; 

  const float REFIT_THRESHOLD = 0.8;
  const float RESIZE_THRESHOLD = 0.8;

  void resize(int newSize);
  void fit();

public:
  dynamicarray2(int size = 1);
  int add(T el); 
  T remove(int i);
  T get(int i);
  void print();
};


template <typename T>
void dynamicarray2<T>::resize(int newSize) {
  T* temp = new T[newSize];
  for (int i = 0; i < count; i++) temp[i] = els[i];
  delete[] els;
  els = temp;
  size = newSize;
}

template <typename T>
void dynamicarray2<T>::fit() { resize(count); }

template <typename T>
dynamicarray2<T>::dynamicarray2(int s) {
  count = 0;
  size = s;
  els = new T[size];
}

template <typename T>
int dynamicarray2<T>::add(T el) {
  if (count >= RESIZE_THRESHOLD * size) resize(size * 2);
  els[count] = el;
  return count++;
}

template <typename T>
T dynamicarray2<T>::remove(int i) {
  T val = els[i];
  els[i] = els[--count];
  if (count < REFIT_THRESHOLD * size) fit();
  return val;
}

template <typename T>
T dynamicarray2<T>::get(int i) { return els[i]; }

template <typename T>
void dynamicarray2<T>::print() {
  cout << "[";
  for (int i = 0; i < count; i++) {
    cout << els[i];
    if (i < count - 1) cout << ", ";
  }
  cout << "]" << endl;
}