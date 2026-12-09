#include <iostream>
#include "dynamicarray.hpp"

using namespace std;

int main() {
  dynamicarray arr;

  int a = 2, b = 3, c = 5;

  arr.add(&a);
  arr.add(&b);
  arr.add(&c);

  arr.remove(1);

  arr.print(); // Affiche [2, 5]

  return 0;
}