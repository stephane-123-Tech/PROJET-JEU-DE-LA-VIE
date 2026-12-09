#include <iostream>
#include <vector>
using namespace std;

    void tri_insertion(vector<int>&l)
       {
        for (int i = 1; i < l.size(); i++)
        {
            int v =l[i];
            int j =i;
        while ( j > 0 && l[j-1] > v)
        {
            l[j] = l[j - 1];
            j--;
        }
        l[j]=v;
       }
       }
    int main()
    {
        vector<int> l={15,2,39};
        tri_insertion(l);

    for (int x : l)
    {
        cout << x << " ";
    }

    cout << endl;
        return 0;
    }