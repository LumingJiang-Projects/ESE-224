#include <iostream>
using namespace std;

class Stack { 
private:
    struct Node {
        int data;   // store integer (0 or 1 for binary)
        Node* next;
    };
    Node* topNode;

public:
    // Constructor
    Stack() {
        topNode = nullptr;
    }

    // Destructor: free all nodes
    ~Stack() {
        while (!empty()) {
            pop();
        }
    }

    // Push element onto stack
    void push(int e) {
        Node* newNode = new Node;
        newNode->data = e;
        newNode->next = topNode;
        topNode = newNode;
    }

    // Pop element from stack
    int pop() {
        if (empty()) {
            return -1; // stack empty
        }
        Node* temp = topNode;
        int value = temp->data;
        topNode = topNode->next;
        delete temp;
        return value;
    }

    // Return top element without removing
    int top() {
        if (empty()) return -1;
        return topNode->data;
    }

    // Check if stack is empty
    bool empty() {
        return topNode == nullptr;
    }
};

// void function to convert integers to binary numbers 
void convertToBinary(int number) {
    Stack s;

    // Edge case: 0
    if (number == 0) {
        cout << "Binary: 0\n";
        return;
    }

    // Push remainders onto stack
    while (number > 0) {
        int remainder = number % 2;
        s.push(remainder);
        number /= 2;
    }

    // Pop from stack to print binary number
    cout << "Binary: ";
    while (!s.empty()) {
        cout << s.pop();
    }
    cout << endl;
}
// Main function that prints the integer in binary representation
int main() {
    int num;
    cout << "Enter a positive integer: "; // Prompts for user input 
    cin >> num;

// Only accepts positive integer checker 
    if (num < 0) {
        cout << "Please enter a positive integer!\n";
        return 1;
    }

    convertToBinary(num);

    return 0;
}