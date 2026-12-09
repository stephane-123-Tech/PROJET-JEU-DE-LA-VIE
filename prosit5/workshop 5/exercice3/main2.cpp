#include "dynamicarray2.h"

int main() {
  dynamicarray2<string> array;
  array.add("Hello");
  array.add("World");
  array.print(); 

  dynamicarray2<int> notes;
  notes.add(10);
  notes.add(20);
  notes.print(); 

  return 0;
}