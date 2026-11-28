#include <iostream>
#include <vector>
#include <string>
#include <utility>
using namespace std;

template<typename T>
void move_vectors(vector<T>& source, vector<T>& dest) {
    dest = move(source);
}

int main() {
    vector<string> one = { "test_string1", "test_string2" };
    vector<string> two;
    move_vectors(one, two);

    cout << "one size: " << one.size() << endl;
    for (const auto& i : two) {
        cout << i << " ";
    }
    return 0;
}
