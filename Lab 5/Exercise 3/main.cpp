#include <iostream>
#include <string>
using namespace std;

class Deque {
private:
    // Node structure for doubly linked list
    struct Node {
        char data;   // stores character
        Node* prev;  // pointer to previous node
        Node* next;  // pointer to next node
    };

    Node* frontNode;  // pointer to the front of deque
    Node* backNode;   // pointer to the back of deque
    int count;        // number of elements in deque

public:
    // Constructor: initialize empty deque
    Deque() {
        frontNode = nullptr;
        backNode = nullptr;
        count = 0;
    }

    // Destructor: free all nodes
    ~Deque() {
        while (!empty()) {
            eraseFront(); // remove nodes one by one
        }
    }

    // Insert element at front
    void insertFront(char e) {
        Node* newNode = new Node;
        newNode->data = e;              
        newNode->prev = nullptr;        // new front has no previous
        newNode->next = frontNode;      // new front points to old front

        if (empty()) {                  // if deque was empty
            frontNode = backNode = newNode;
        } else {                        // if deque has elements
            frontNode->prev = newNode;  // old front prev points to new node
            frontNode = newNode;        // update frontNode
        }
        count++;
    }

    // Insert element at back
    void insertBack(char e) {
        Node* newNode = new Node;
        newNode->data = e;
        newNode->next = nullptr;       // new back has no next
        newNode->prev = backNode;      // new back prev points to old back

        if (empty()) {                 // if deque was empty
            frontNode = backNode = newNode;
        } else {                       // if deque has elements
            backNode->next = newNode;  // old back next points to new node
            backNode = newNode;        // update backNode
        }
        count++;
    }

    // Remove element from front
    void eraseFront() {
        if (empty()) return;           // nothing to remove

        Node* temp = frontNode;
        frontNode = frontNode->next;   // move front pointer forward

        if (frontNode != nullptr)
            frontNode->prev = nullptr; // new front has no previous
        else
            backNode = nullptr;        // deque is empty now

        delete temp;
        count--;
    }

    // Remove element from back
    void eraseBack() {
        if (empty()) return;           // nothing to remove

        Node* temp = backNode;
        backNode = backNode->prev;     // move back pointer backward

        if (backNode != nullptr)
            backNode->next = nullptr;  // new back has no next
        else
            frontNode = nullptr;       // deque is empty now

        delete temp;
        count--;
    }

    // Return front element without removing
    char front() {
        if (empty()) return '\0';
        return frontNode->data;
    }

    // Return back element without removing
    char back() {
        if (empty()) return '\0';
        return backNode->data;
    }

    // Return number of elements
    int size() {
        return count;
    }

    // Check if deque is empty
    bool empty() {
        return frontNode == nullptr;
    }

    // Display all elements from front to back
    void display() {
        Node* temp = frontNode;
        cout << "Deque elements: ";
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

// Asks for user input
void checkPalindrome() {
    string input;
    cout << "Enter a string: ";
    cin >> input;

    Deque dq;

    // Insert each character into deque
    for (char c : input) {
        dq.insertBack(toupper(c)); // convert to uppercase to ignore case
    }

    bool isPalindrome = true;

    // Compare front and back characters
    while (dq.size() > 1) {
        if (dq.front() != dq.back()) { // mismatch found
            isPalindrome = false;
            break;
        }
        dq.eraseFront();  // remove front
        dq.eraseBack();   // remove back
    }

    // Display result based on users input
    if (isPalindrome)
        cout << "Palindrome\n";
    else
        cout << "Not a palindrome\n";
}

// Main function of the program
int main() {
    cout << "Palindrome Checker Using Deque \n\n";

    checkPalindrome(); // call the palindrome checker

    return 0;
}