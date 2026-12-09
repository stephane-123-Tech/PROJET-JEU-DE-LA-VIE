#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class SortedList
{
private:
    stack<int> sorted;
    vector<int> values;

public:
    SortedList(const vector<int>& v)
        : values(v)
    {
    }

    void sort()
    {
        stack<int> orig;

        for (int x : values)
        {
            orig.push(x);
        }

        while (!orig.empty())
        {
            int current = orig.top();
            orig.pop();

            while (!sorted.empty() &&
                   sorted.top() > current)
            {
                orig.push(sorted.top());
                sorted.pop();
            }

            sorted.push(current);
        }
    }

    void print()
    {
        stack<int> temp = sorted;

        cout << "Contenu de la pile triee :" << endl;

        while (!temp.empty())
        {
            cout << temp.top() << " ";
            temp.pop();
        }

        cout << endl;
    }
};

int main()
{
    vector<int> data = {1, 11, 3, 7, 5};

    SortedList s(data);

    s.sort();
    s.print();

    return 0;
}