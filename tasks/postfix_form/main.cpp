
#include <iostream>
#include <stack>
#include <unordered_set>

#include "string"
#include "deque"

using namespace std;

bool IsTheStringValid(const string& str) {
    if (str.empty()) return false;

    int brackets = 0;
    bool expectOperand = true;

    for (size_t i = 0; i < str.size(); i++) {
        char c = str[i];

        if (isspace(static_cast<unsigned char>(c))) continue;

        if (isdigit(static_cast<unsigned char>(c)) || c == '.') {
            if (!expectOperand) return false;

            bool dot = false;
            bool hasDigit = false;

            while (i < str.size() &&
                   (isdigit(static_cast<unsigned char>(str[i])) ||
                    str[i] == '.')) {

                if (isdigit(static_cast<unsigned char>(str[i]))) {
                    hasDigit = true;
                }
                else {
                    if (dot) return false;
                    dot = true;
                }

                i++;
                    }

            if (!hasDigit) return false;

            expectOperand = false;
            i--;
            continue;
        }

        if (c == '(') {
            if (!expectOperand) return false;

            brackets++;
            continue;
        }

        if (c == ')') {
            if (expectOperand || brackets == 0) return false;

            brackets--;
            expectOperand = false;
            continue;
        }

        if (c == '-' && expectOperand) {
            continue;
        }

        if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (expectOperand) return false;

            expectOperand = true;
            continue;
        }

        return false;
    }

    return brackets == 0 && !expectOperand;
}

int GetPriority(char c) {
    switch (c) {
        case '+':
        case '-':
            return 1;

        case '*':
        case '/':
            return 2;

        case '~':
            return 3;
    }

    return 0;
}

string ConvertPrefixToPostfix(const string& s1) {
    if (!IsTheStringValid(s1)) {
        cout << "ошибка записи инфиксной формы" << endl;
        return "";
    }

    stack<char> operations;
    string result;

    bool expectOperand = true;

    for (size_t i = 0; i < s1.size(); i++) {
        char c = s1[i];

        if (isspace(static_cast<unsigned char>(c))) continue;

        if (isdigit(static_cast<unsigned char>(c)) || c == '.') {
            while (i < s1.size() &&
                   (isdigit(static_cast<unsigned char>(s1[i])) ||
                    s1[i] == '.')) {

                result += s1[i];
                i++;
            }

            result += ' ';
            i--;
            expectOperand = false;
            continue;
        }

        if (c == '(') {
            operations.push(c);
            expectOperand = true;
            continue;
        }

        if (c == ')') {
            while (!operations.empty() &&
                   operations.top() != '(') {

                result += operations.top();
                result += ' ';
                operations.pop();
            }

            if (!operations.empty()) {
                operations.pop();
            }

            expectOperand = false;
            continue;
        }

        if (c == '-' && expectOperand) {
            operations.push('~');
            continue;
        }

        if (c == '+' || c == '-' || c == '*' || c == '/') {

            while (!operations.empty() &&
                   operations.top() != '(' &&
                   GetPriority(operations.top()) >= GetPriority(c)) {

                result += operations.top();
                result += ' ';
                operations.pop();
            }

            operations.push(c);
            expectOperand = true;
        }
    }

    while (!operations.empty()) {
        result += operations.top();
        result += ' ';
        operations.pop();
    }

    return result;
}

double EvaluatePostfix(string &s1) {
    stack<double> postStack;

    if (s1.empty()) {
        cout << "ошибка! пустая строка" << endl;
        return 0;
    }

    for (int i = 0; i < s1.size(); i++) {
        char c = s1[i];

        if (c == ' ') continue;

        if (isdigit(c) || c == '.') {
            int start = i;
            bool dot = false;
            while (i < s1.size() && (isdigit(s1[i]) || s1[i] == '.')) {
                if (s1[i] == '.') {
                    if (dot == true) {
                        cout << "ошибка! две точки в числе" << endl;
                        return 0;
                    }
                    dot = true;
                }
                ++i;
            }
            postStack.push(stod(s1.substr(start, i - start)));
            --i;
            continue;
        }

        if (c == '~') {
            if (postStack.empty()) {
                cout << "ошибка! неверная запись: ~ без операнда" << endl;
                return 0;
            }
            double temp = postStack.top();
            postStack.pop();
            postStack.push(temp * -1);
            continue;
        }

        if (c == '+' || c == '-' || c == '*' || c == '/') {
            if (postStack.size() < 2) {
                cout << "ошибка! не хватает операндов для " << c << endl;
                return 0;
            }
            double b = postStack.top();
            postStack.pop();
            double a = postStack.top();
            postStack.pop();
            switch (c) {
                case '+': postStack.push(a + b);
                    break;
                case '-': postStack.push(a - b);
                    break;
                case '*': postStack.push(a * b);
                    break;
                case '/':
                    if (b == 0.0) {
                        cout << "ошибка! деление на ноль" << endl;
                        return 0;
                    }
                    postStack.push(a / b);
                    break;
            }
            continue;
        }

        cout << "ошибка! неизвестный символ: " << c << endl;
        return 0;
    }

    if (postStack.size() != 1) {
        cout << "ошибка! неверная запись: в стеке " << postStack.size() << " значений" << endl;
        return 0;
    }

    return postStack.top();
}

int main() {

    string str1 = "73.45 ~ 51.093 ~ 27 - ~ ~ ~ + ";
    // -73.45 + ---(-51.093 - 27) = 4.643
    string str2 = "---6";

    string newStr2 = ConvertPrefixToPostfix(str2);
    //cout << EvaluatePostfix(str1);
    cout << EvaluatePostfix(newStr2);
    return 0;
}
