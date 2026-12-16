#include <iostream>
#include <stack>
#include <cctype>
#include <string>
using namespace std;

// Node structure
struct Node {
    bool isOperator;
    char op;
    int value;
    Node* left;
    Node* right;

    // Constructor for number
    Node(int val) {
        isOperator = false;
        value = val;
        left = right = nullptr;
    }

    // Constructor for operator
    Node(char oper) {
        isOperator = true;
        op = oper;
        left = right = nullptr;
    }
};

// Check operator precedence
int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Build expression tree from infix
Node* buildTree(string expr) {
    stack<Node*> values;
    stack<char> ops;
    int i = 0;

    while (i < expr.length()) {
        char ch = expr[i];

        if (ch == ' ') {
            i++;
            continue;
        }

        // If digit, read full number
        if (isdigit(ch)) {
            int num = 0;
            while (i < expr.length() && isdigit(expr[i])) {
                num = num * 10 + (expr[i] - '0');
                i++;
            }
            values.push(new Node(num));
            continue;
        }

        // If '('
        if (ch == '(') {
            ops.push(ch);
            i++;
        }
        // If ')'
        else if (ch == ')') {
            while (!ops.empty() && ops.top() != '(') {
                char op = ops.top(); ops.pop();

                Node* right = values.top(); values.pop();
                Node* left = values.top(); values.pop();

                Node* newNode = new Node(op);
                newNode->left = left;
                newNode->right = right;

                values.push(newNode);
            }
            if (!ops.empty()) ops.pop(); // remove '('
            i++;
        }
        // If operator
        else {
            while (!ops.empty() && precedence(ops.top()) >= precedence(ch)) {
                char op = ops.top(); ops.pop();

                Node* right = values.top(); values.pop();
                Node* left = values.top(); values.pop();

                Node* newNode = new Node(op);
                newNode->left = left;
                newNode->right = right;

                values.push(newNode);
            }
            ops.push(ch);
            i++;
        }
    }

    // Remaining operators
    while (!ops.empty()) {
        char op = ops.top(); ops.pop();

        Node* right = values.top(); values.pop();
        Node* left = values.top(); values.pop();

        Node* newNode = new Node(op);
        newNode->left = left;
        newNode->right = right;

        values.push(newNode);
    }

    return values.top();
}

// Postorder traversal (print)
void postorder(Node* root) {
    if (!root) return;

    postorder(root->left);
    postorder(root->right);

    if (root->isOperator)
        cout << root->op;
    else
        cout << root->value;
}

// Evaluate tree (postorder)
int evaluate(Node* root) {
    if (!root->isOperator) return root->value;

    int left = evaluate(root->left);
    int right = evaluate(root->right);

    switch (root->op) {
        case '+': return left + right;
        case '-': return left - right;
        case '*': return left * right;
        case '/': return left / right;
    }
    return 0;
}

// Main
int main() {
    string expr;

    cout << "Enter expression: ";
    getline(cin, expr);

    Node* root = buildTree(expr);

    cout << "Postorder: ";
    postorder(root);
    cout << endl;

    cout << "Result: " << evaluate(root) << endl;

    return 0;
}