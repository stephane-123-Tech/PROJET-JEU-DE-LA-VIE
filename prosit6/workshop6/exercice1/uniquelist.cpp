#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

class UniqueList {
private:
    std::vector<int> values;
    std::unordered_map<int, bool> presence;

public:
    bool hasValue(int val) {
        return presence.find(val) != presence.end() && presence[val];
    }

    bool add(int val) {
        if (hasValue(val)) {
            return false;
        }

        values.push_back(val);
        presence[val] = true;
        return true;
    }

    bool remove(int val) {
        if (!hasValue(val)) {
            return false;
        }

        auto it = std::find(values.begin(), values.end(), val);

        if (it != values.end()) {
            values.erase(it);
        }

        presence.erase(val);
        return true;
    }

    void print() const {
        std::cout << "[ ";
        for (int value : values) {
            std::cout << value << " ";
        }
        std::cout << "]" << std::endl;
    }
};

int main() {
    UniqueList list;

    list.add(10);
    list.add(20);
    list.add(30);
    list.add(30);

    list.print();

    std::cout << "Ajout de 20 : "
              << (list.add(20) ? "OK" : "REFUSE") << std::endl;

    list.remove(20);
    list.print();

    std::cout << "20 présent ? "
              << (list.hasValue(20) ? "Oui" : "Non") << std::endl;

    return 0;
}