#include <iostream>
#include <string>
using namespace std;

struct Node { // Node structure for doubly linked list
    string data; // Store string data
    Node* prev; // Pointer to previous node
    Node* next; // Pointer to next node

    Node(string s) { // Constructor to initialize node
        data = s; // Set data
        prev = nullptr; // Initialize previous pointer
        next = nullptr; // Initialize next pointer
    }
};

class DoublyLinkedList { // Class for doubly linked list
private: // Pointers to head and tail of the list
    Node* head; // Pointer to the head of the list
    Node* tail; // Pointer to the tail of the list

public:
    // Constructor 
    DoublyLinkedList() { // Initialize head and tail to nullptr
        head = nullptr; // Initialize head pointer
        tail = nullptr; // Initialize tail pointer
    }

    // Destructor
    ~DoublyLinkedList() { // Clean up memory by deleting all nodes
        Node* current = head; // Start from the head
        while (current != nullptr) { // Traverse the list
            Node* temp = current; // Store current node in temp
            current = current->next; // Move to the next node
            delete temp; // Delete the current node
        }
    }

    bool empty() const { // Check if the list is empty
        return head == nullptr; // Return true if head is nullptr, indicating the list is empty
    }

    // Insert in alphabetical order
    void insertSorted(string value) { // Create a new node with the given value 
        Node* newNode = new Node(value); // Create a new node with the given value

        // Case 1: Empty list
        if (empty()) { // If the list is empty, set head and tail to the new node
            head = tail = newNode; // Set head and tail to the new node
            return; // Exit the function after inserting the first node
        }

        Node* current = head; // Start from the head to find the correct position for insertion

        // Find correct position
        while (current != nullptr && current->data < value) { // Traverse the list until we find a node with data greater than or equal to the value
            current = current->next; // Move to the next node
        }

        // Insert at beginning
        if (current == head) { // If the current node is the head, insert the new node before the head
            newNode->next = head; // Set the next pointer of the new node to the current head
            head->prev = newNode; // Set the previous pointer of the current head to the new node
            head = newNode; // Update the head pointer to the new node
        }
        // Insert at end
        else if (current == nullptr) { // If we have reached the end of the list, insert the new node at the end
            tail->next = newNode; // Set the next pointer of the current tail to the new node
            newNode->prev = tail; // Set the previous pointer of the new node to the current tail
            tail = newNode; // Update the tail pointer to the new node
        }
        // Insert in middle
        else {
            newNode->next = current; // Set the next pointer of the new node to the current node
            newNode->prev = current->prev; // Set the previous pointer of the new node to the previous node of the current node
            current->prev->next = newNode; // Set the next pointer of the previous node to the new node
            current->prev = newNode; // Set the previous pointer of the current node to the new node
        }
    }

    // Display list
    void display() const { // Traverse the list and print each node's data
        Node* current = head; // Start from the head of the list
        while (current != nullptr) { // Traverse the list until we reach the end
            cout << current->data << endl; // Print the data of the current node
            current = current->next; // Move to the next node
        }
    }

    // Get head pointer (used for merging)
    Node* getHead() const { // Return the head pointer of the list
        return head; // Return the head pointer of the list
    }
};


DoublyLinkedList mergeLists(DoublyLinkedList& list1, DoublyLinkedList& list2) { // Merge two sorted lists into a new sorted list
    DoublyLinkedList merged; // Create a new list to hold the merged result

    Node* p1 = list1.getHead(); // Get the head pointer of the first list
    Node* p2 = list2.getHead(); // Get the head pointer of the second list

    while (p1 != nullptr && p2 != nullptr) { // Traverse both lists until we reach the end of one
        if (p1->data < p2->data) { // If the data in the first list is smaller, insert it into the merged list
            merged.insertSorted(p1->data); // Insert the data from the first list into the merged list
            p1 = p1->next; // Move to the next node in the first list
        } else {
            merged.insertSorted(p2->data); // Insert the data from the second list into the merged list
            p2 = p2->next; // Move to the next node in the second list
        }
    }

    while (p1 != nullptr) { // If there are remaining nodes in the first list, insert them into the merged list
        merged.insertSorted(p1->data); // Insert the remaining data from the first list into the merged list
        p1 = p1->next; // Move to the next node in the first list
    }

    while (p2 != nullptr) { // If there are remaining nodes in the second list, insert them into the merged list
        merged.insertSorted(p2->data); // Insert the remaining data from the second list into the merged list
        p2 = p2->next; // Move to the next node in the second list
    }

    return merged; // Return the merged list
}

int main() {

    DoublyLinkedList list1; // Create the first doubly linked list
    DoublyLinkedList list2; // Create the second doubly linked list
    string input; // Variable to hold user input

    // First list input
    cout << "Input for First List:\n"; // Prompt the user for input for the first list
    while (true) { // Continuously read input until an empty line is entered
        getline(cin, input); // Read a line of input from the user
        if (input == "") // If the input is an empty line, break the loop
            break; // Exit the loop if an empty line is entered
        list1.insertSorted(input);// Insert the input into the first list in sorted order
    }

    cout << "\nFirst List (Sorted):\n"; // Display the first list after all inputs have been entered
    list1.display(); // Display the contents of the first list

    // Second list input
    cout << "\nInput for Second List:\n"; // Prompt the user for input for the second list
    while (true) { // Continuously read input until an empty line is entered
        getline(cin, input); // Read a line of input from the user
        if (input == "") // If the input is an empty line, break the loop
            break; // Exit the loop if an empty line is entered
        list2.insertSorted(input); // Insert the input into the second list in sorted order
    }

    cout << "\nSecond List (Sorted):\n"; // Display the second list after all inputs have been entered
    list2.display(); // Display the contents of the second list

    // Merge
    DoublyLinkedList merged = mergeLists(list1, list2); // Merge the two lists into a new sorted list

    cout << "\nMerged List (Sorted):\n"; // Display the merged list after merging the two lists
    merged.display(); // Display the contents of the merged list

    return 0; // Exit the program
}