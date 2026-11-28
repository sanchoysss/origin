#include <iostream>
#include <string>
#include <algorithm>
#include <utility>
using namespace std;

class big_integer {
private:
    string val_;

public:
    big_integer(string val = "0") : val_(move(val)) {}

    big_integer(const big_integer&) = default;
    big_integer& operator=(const big_integer&) = default;

    big_integer(big_integer&& other) noexcept : val_(move(other.val_)) {}

    big_integer& operator=(big_integer&& other) noexcept {
        if (this != &other) {
            val_ = move(other.val_);
        }
        return *this;
    }

    big_integer operator+(const big_integer& other) const {
        string res;
        int i = static_cast<int>(val_.size()) - 1;
        int j = static_cast<int>(other.val_.size()) - 1;
        int perenos = 0;

        while (i >= 0 || j >= 0 || perenos > 0) {
            int sum = perenos;
            if (i >= 0) {
                sum += val_[i--] - '0';
            }
            if (j >= 0) {
                sum += other.val_[j--] - '0';
            }
            res.push_back(static_cast<char>((sum % 10) + '0'));
            perenos = sum / 10;
        }
        reverse(res.begin(), res.end());
        return big_integer(move(res));
    }

    big_integer operator*(int multiplier) const {
        if (multiplier == 0 || val_ == "0") {
            return big_integer("0");
        }

        string res;
        long long carry = 0;

        for (int i = static_cast<int>(val_.size()) - 1; i >= 0 || carry > 0; --i) {
            long long current = carry;
            if (i >= 0) {
                current += static_cast<long long>(val_[i] - '0') * multiplier;
            }
            res.push_back(static_cast<char>((current % 10) + '0'));
            carry = current / 10;
        }

        reverse(res.begin(), res.end());
        return big_integer(move(res));
    }

    friend ostream& operator<<(ostream& os, const big_integer& num) {
        os << num.val_;
        return os;
    }
};

int main() {
    auto number1 = big_integer("114575");
    auto number2 = big_integer("78524");
    auto result = number1 + number2;
    cout << result << "\n";

    auto mult_result = number1 * 3;
    cout << mult_result << "\n";

    big_integer moved_num = move(result);
    cout << moved_num << "\n";

    big_integer assigned_num("0");
    assigned_num = move(mult_result);
    cout << assigned_num << "\n";

    return 0;
}
