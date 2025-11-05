#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

// Check if string is valid double-format (simple implementation)
bool isValidDouble(const std::string &str) {
    int n = str.size();
    if (n == 0) return false;
    int i = 0;
    if (str[i] == '+' || str[i] == '-') i++;
    bool decimal = false, digit = false;
    for (; i < n; ++i) {
        if (std::isdigit(str[i])) {
            digit = true;
        } else if (str[i] == '.') {
            if (decimal) return false;
            decimal = true;
        } else {
            return false;
        }
    }
    if (!digit) return false; // at least one digit required
    if (str == "+" || str == "-") return false;
    if (str.find('.') == str.length() - 1) return false; // no trailing dot
    return true;
}

// Add two valid double-like strings, manually
std::string stringAdd(const std::string &num1, const std::string &num2) {
    // Find decimal points
    auto dp1 = num1.find('.'), dp2 = num2.find('.');
    int intLen1 = dp1 == std::string::npos ? num1.size() : dp1;
    int intLen2 = dp2 == std::string::npos ? num2.size() : dp2;
    int fracLen1 = dp1 == std::string::npos ? 0 : num1.size() - dp1 - 1;
    int fracLen2 = dp2 == std::string::npos ? 0 : num2.size() - dp2 - 1;
    int maxFrac = std::max(fracLen1, fracLen2);
    int maxInt = std::max(intLen1, intLen2);

    std::string n1 = std::string(maxInt - intLen1, '0') + num1.substr(0, intLen1);
    std::string n2 = std::string(maxInt - intLen2, '0') + num2.substr(0, intLen2);

    std::string f1 = (dp1 == std::string::npos ? "" : num1.substr(dp1 + 1)) + std::string(maxFrac - fracLen1, '0');
    std::string f2 = (dp2 == std::string::npos ? "" : num2.substr(dp2 + 1)) + std::string(maxFrac - fracLen2, '0');

    std::string before = "", after = "";
    int carry = 0;

    // Add fractional part
    for (int i = maxFrac - 1; i >= 0; --i) {
        int sum = (f1.empty() ? 0 : f1[i] - '0') + (f2.empty() ? 0 : f2[i] - '0') + carry;
        after = char(sum % 10 + '0') + after;
        carry = sum / 10;
    }

    // Add whole part
    for (int i = maxInt - 1; i >= 0; --i) {
        int d1 = (n1.empty() ? 0 : n1[i] - '0');
        int d2 = (n2.empty() ? 0 : n2[i] - '0');
        int sum = d1 + d2 + carry;
        before = char(sum % 10 + '0') + before;
        carry = sum / 10;
    }
    if (carry) before = char(carry + '0') + before;

    std::string result = before + (maxFrac > 0 ? "." : "") + after;
    return result;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " testcases.txt\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Could not open file\n";
        return 1;
    }
    std::string n1, n2;
    while (file >> n1 >> n2) {
        bool v1 = isValidDouble(n1), v2 = isValidDouble(n2);
        std::cout << n1 << " + " << n2 << " = ";
        if (!v1 || !v2)
            std::cout << "Invalid input\n";
        else
            std::cout << stringAdd(n1, n2) << "\n";
    }
    return 0;
}
