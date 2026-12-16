#include <iostream>
#include <string>
using namespace std;

// Node for doubly linked list
struct Node {
    string data; // Data stored in the node
    Node* prev; // Pointer to the previous node
    Node* next; // Pointer to the next node

    Node(string s) {
        data = s; // Initialize data
        prev = nullptr; // Initialize previous pointer to null
        next = nullptr; // Initialize next pointer to null
    }
};

class DoublyLinkedList { // Doubly linked list class
private:
    Node* head; // Pointer to the head of the list
    Node* tail; // Pointer to the tail of the list

public:
    // Constructor
    DoublyLinkedList() { // Initialize head and tail to null
        head = nullptr; // Initialize head to null
        tail = nullptr; // Initialize tail to null
    }

    // Destructor
    ~DoublyLinkedList() { // Free all nodes   
        Node* current = head; // Start from the head
        while (current != nullptr) { // While there are nodes to delete
            Node* temp = current; // Store the current node in a temporary variable
            current = current->next; // Move to the next node
            delete temp; // Delete the current node
        }
    }

    // Insert at front
    void insertFront(string value) { // Create new node with the given value
        Node* newNode = new Node(value); // Create new node with the given value

        if (head == nullptr) { // If list is empty, new node becomes head and tail
            head = tail = newNode; // Set head and tail to new node
        } else {
            newNode->next = head; // Link the new node to the current head
            head->prev = newNode; // Link the current head back to the new node
            head = newNode; // Update head to the new node
        }
    }

    // Display list
    void display() { // Traverse the list and print each node's data
        Node* current = head; // Start from the head
        while (current != nullptr) { // While there are nodes to display
            cout << current->data << endl; // Print the current node's data
            current = current->next; // Move to the next node
        }
    }

    // Remove a specific node
    void removeNode(Node* node) { // If node is null, do nothing
        if (node == nullptr) return; // If node is the head, update head
 
        if (node == head) { // If node is the head, update head
            head = node->next; // Update head to the next node
            if (head != nullptr) // If the new head is not null, set its previous pointer to null
                head->prev = nullptr; // If node is the tail, update tail
        }
        else if (node == tail) { // If node is the tail, update tail
            tail = node->prev; // Update tail to the previous node
            if (tail != nullptr) // If the new tail is not null, set its next pointer to null
                tail->next = nullptr; // If node is in the middle, link its previous and next nodes together
        }
        else {
            node->prev->next = node->next; // Link the previous node to the next node
            node->next->prev = node->prev; // Link the next node back to the previous node
        }

        delete node; // Delete the node
    }

    // Remove duplicates
    void removeDuplicates() { // Traverse the list and remove duplicate nodes
        Node* current = head; // Start from the head

        while (current != nullptr) { // While there are nodes to check for duplicates
            Node* runner = current->next; // Start from the next node to check for duplicates

            while (runner != nullptr) { // While there are nodes to check for duplicates
                Node* nextNode = runner->next; // Store the next node in a temporary variable

                if (runner->data == current->data) { // If a duplicate is found, remove the duplicate node
                    removeNode(runner); // Remove the duplicate node
                }

                runner = nextNode; // Move to the next node to check for duplicates
            }

            current = current->next; // Move to the next node to check for duplicates
        }
    }
};

int main() {
    DoublyLinkedList list; // Create doubly linked list instance
    string input; // Variable to store user input

    cout << "Input Sequence:\n"; // Prompt user for input sequence (one string per line, empty line to end)

    // Input loop
    while (true) { // Prompt user for input sequence (one string per line, empty line to end)
        getline(cin, input); // Read the input (allows spaces)
        if (input == "") // If input is empty, break the loop
            break; // Insert the input string at the front of the list

        list.insertFront(input); // Insert the input string at the front of the list
    }

    cout << "\nOutput Sequence 1:\n"; // Display the list of strings in the order they were entered (after inserting at the front)
    list.display(); // Display the list of strings in the order they were entered (after inserting at the front)

    list.removeDuplicates(); // Remove duplicate strings from the list

    cout << "\nOutput Sequence 2:\n"; // Display the list of strings after removing duplicates (should maintain the original order of first occurrences)
    list.display(); // Display the list of strings after removing duplicates (should maintain the original order of first occurrences)

    return 0; // End of the program
}