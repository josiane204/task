#include <iostream>
#include <string>
using namespace std;

class Stack {
private:
    char* data;
    int topIndex;
    int capacity;

    void resize() {
        capacity *= 2;
        char* newData = new char[capacity];
        for (int i = 0; i <= topIndex; i++)
            newData[i] = data[i];
        delete[] data;
        data = newData;
    }

    static int precedence(char op) {
        if (op == '^') return 3;
        if (op == '*' || op == '/' || op == '%') return 2;
        if (op == '+' || op == '-') return 1;
        return 0;
    }

    static bool isRightAssociative(char op) {
        return op == '^';
    }

    static bool isOperand(char c) {
        return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
    }

public:
    Stack(int cap = 10) : topIndex(-1), capacity(cap) {
        data = new char[capacity];
    }
    ~Stack() { delete[] data; }
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    bool isEmpty() const { return topIndex == -1; }

    void push(char c) {
        if (topIndex == capacity - 1) resize();
        data[++topIndex] = c;
    }

    char pop() { return data[topIndex--]; }

    char peek() const { return data[topIndex]; }

    // Infix -> Postfix conversion (member function of Stack)
    string infixToPostfix(const string& infix) {
        topIndex = -1;            // start with an empty stack
        string postfix = "";

        for (size_t i = 0; i < infix.length(); i++) {
            char c = infix[i];

            if (c == ' ') continue;

            if (isOperand(c)) {
                postfix += c;                       // operand goes straight to output
            }
            else if (c == '(') {
                push(c);
            }
            else if (c == ')') {
                while (!isEmpty() && peek() != '(')
                    postfix += pop();
                if (isEmpty()) return "Error: mismatched parentheses";
                pop();                              // discard '('
            }
            else {                                  // operator
                while (!isEmpty() && peek() != '(' &&
                       (precedence(peek()) > precedence(c) ||
                        (precedence(peek()) == precedence(c) && !isRightAssociative(c)))) {
                    postfix += pop();
                }
                push(c);
            }
        }

        while (!isEmpty()) {
            if (peek() == '(') return "Error: mismatched parentheses";
            postfix += pop();
        }
        return postfix;
    }
};

int main() {
    Stack s;
    string tests[] = {
        "A+B*C",
        "(A+B)*C",
        "A+B*C-D/E",
        "A*(B+C)/D",
        "A^B^C",
        "(A+B)*(C-D)/(E+F)",
        "((A+B)",
        "A - B - C"
    };

    for (const string& t : tests)
        cout << "Infix:   " << t << "\nPostfix: " << s.infixToPostfix(t) << "\n\n";

    return 0;
}
