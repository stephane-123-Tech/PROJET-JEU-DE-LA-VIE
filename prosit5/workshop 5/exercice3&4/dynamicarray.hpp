#pragma once
#include <string>

using namespace std;

typedef int ArrayElement;

string array_element_to_string(ArrayElement *el);

class dynamicarray {
private:
  int count;
  int size;

  ArrayElement **els;

  const float REFIT_THRESHOLD = 0.8;
  const float RESIZE_THRESHOLD = 0.8;

private:
  void resize(int size);
  void fit();

public:
  dynamicarray(int size = 1);
  int add(ArrayElement *el);
  ArrayElement *remove(int i);
  ArrayElement *get(int i);
  void print();
};