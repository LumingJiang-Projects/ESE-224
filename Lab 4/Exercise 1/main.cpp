#include <iostream>
#include <string>
using namespace std;

struct Node { // Node structure
    string name; // Student name
    float gpa; // Student GPA
    Node* next; // Pointer to next node

    Node(string n, float g) { // Constructor
        name = n; // Initialize name 
        gpa = g; // Initialize GPA
        next = nullptr; // Initialize next pointer to null
    }
};

// Linked List class
class LinkedList {
private:
    Node* head; // Pointer to the head of the list

public:
    // Constructor
    LinkedList() { // Initialize head to null
        head = nullptr; // Initialize head to null
    }

    // Destructor (free memory)
    ~LinkedList() { // Free all nodes
        while (head != nullptr) { // While there are nodes to delete
            removeFront(); // Remove the front node
        }
    }

    // Add node at the end
    void addBack(string name, float gpa) { // Create new node
        Node* newNode = new Node(name, gpa); // Create new node

        if (head == nullptr) { // If list is empty, new node becomes head
            head = newNode; // Set head to new node
        } else {
            Node* temp = head; // Traverse to the end of the list
            while (temp->next != nullptr) { // Move to the next node
                temp = temp->next; // Move to the next node
            }
            temp->next = newNode; // Link the last node to the new node
        }
    }

    // Remove node from front
    void removeFront() { // If list is empty, do nothing
        if (head == nullptr) // If list is empty, do nothing
            return; // Store the current head in a temporary variable

        Node* temp = head; // Move head to the next node
        head = head->next; // Delete the old head node
        delete temp; // Delete the old head node
    }

    // Display list
    void display() { // Traverse the list and print each node's data
        Node* temp = head; // Start from the head

        while (temp != nullptr) { // While there are nodes to display
            cout << temp->name << ", " << temp->gpa << endl; // Print the current node's name and GPA
            temp = temp->next; // Move to the next node
        }
    }
};

int main() {
    LinkedList list; // Create linked list instance

    string name; // Variable to store student name
    float gpa; // Variable to store student GPA

    // Input loop
    while (true) { // Prompt user for name and GPA
        cout << "Enter name: "; // Prompt user for name
        getline(cin, name); // Read the name (allows spaces)

        if (name == "") // If name is empty, break the loop
            break; // Prompt user for GPA

        cout << "Enter GPA: "; // Prompt user for GPA
        cin >> gpa; // Read the GPA
        cin.ignore(); // clear newline

        list.addBack(name, gpa); // Add the new node to the end of the list
    }

    // Display all nodes
    cout << "\nOutput Sequence 1:\n"; // Display the list of students and their GPAs
    list.display(); // Display the list of students and their GPAs

    // Ask for n
    int n; // Variable to store the number of nodes to remove from the front
    cout << "\nInput n: "; // Prompt user for the number of nodes to remove from the front
    cin >> n; // Read the number of nodes to remove from the front

    // Remove n nodes from front
    for (int i = 0; i < n; i++) { // Remove the front node n times
        list.removeFront(); // Remove the front node n times
    }

    // Display remaining nodes
    cout << "\nOutput Sequence 2:\n";
    list.display(); // Display the remaining list of students and their GPAs

    return 0;
}