#include "dynamicarray2.h"
#include <iostream>

using namespace std;

string array_element_to_string(ArrayElement *el) {
  return to_string(*el);
}

void dynamicarray2::resize(int size) {
  try {
    ArrayElement **temp;

    this->size = size;
    temp = new ArrayElement *[size];
    for (int i = 0; i < count; i++) {
      temp[i] = els[i];
    }

    delete[] els;
    els = temp;
  } catch (std::bad_alloc e) {
    size = size / 2;
  }
}

void dynamicarray2::fit() {
  resize(count);
}

dynamicarray2::dynamicarray(int size) {
  count = 0;
  this->size = size; 
  els = new ArrayElement *[size];
}

int dynamicarray2::add(ArrayElement *el) {
  if (count >= RESIZE_THRESHOLD * size) {
    resize(size * 2);
  }

  els[count] = el;

  return count++;
}

ArrayElement *dynamicarray2::remove(int i) {
  ArrayElement *ptr = nullptr;

  if (0 <= i && i < count) { 
    ptr = els[i];
    els[i] = els[--count];

    if (count < REFIT_THRESHOLD * size) {
      fit();
    }
  }

  return ptr;
}

ArrayElement *dynamicarray2::get(int i) {
  return els[i];
}

void dynamicarray2::print() {
  cout << "[";
  if (count > 0) {
    for (int i = 0; i < count - 1; i++) {
      cout << array_element_to_string(els[i]) << ", ";
    }
    cout << array_element_to_string(els[count - 1]);
  }
  cout << "]";
}