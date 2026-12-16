#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Node { // Node structure to hold town data
    string word; // Town name
    Node* next; // Pointer to the next node

    Node(string w) { // Constructor to initialize a node
        word = w; // Initialize town name
        next = nullptr; // Initialize next pointer to nullptr
    }
};

class LinkedList { // LinkedList class to manage the list of words
private:
    Node* head; // Pointer to the head of the list

public:
    LinkedList() { // Constructor to initialize the linked list
        head = nullptr; // Initialize head to nullptr
    }

    ~LinkedList() { // Destructor to clean up memory
        while (head != nullptr) { // Remove nodes until the list is empty
            removeEnd(); // Remove nodes from the end of the list
        }
    }

    void addBack(string word) { // Add a node at the end of the list
        Node* newNode = new Node(word); // Create a new node with the given word
        if (head == nullptr) { // If the list is empty, set head to the new node
            head = newNode; // If the list is not empty, traverse to the end and add the new node
        } else {
            Node* current = head; // Start from the head
            while (current->next != nullptr) { // Traverse to the end of the list
                current = current->next; // Move to the next node
            }
            current->next = newNode; // Add the new node at the end of the list
        }
    }


    void removeEnd() { // Remove a node from the end of the list
        if (head == nullptr) return; // If the list is empty, do nothing
        if (head->next == nullptr) { // If the list has only one node, delete it and set head to nullptr
            delete head; // Delete the single node
            head = nullptr; // Set head to nullptr to indicate the list is now empty
        } else {
            Node* current = head; // Start from the head
            while (current->next->next != nullptr) { // Traverse to the second-to-last node
                current = current->next; // Move to the next node
            }
            delete current->next; // Delete the last node
            current->next = nullptr; // Set the second-to-last node's next to nullptr, making it the new last node
        }
    }

    void displayWords() const { // Display the words in the list
        Node* current = head; // Start from the head of the list
        while (current != nullptr) { // Traverse the list until the end
            cout << current->word << endl; // Print the word of the current node
            current = current->next; // Move to the next node
        }
    }

    void checkAlphabeticalOrder() const { // Check if the words in the list are in alphabetical order
        if (head == nullptr || head->next == nullptr) { // If the list has 0 or 1 word, it is considered to be in alphabetical order
            cout << "List has 0 or 1 word: Alphabetical order exists." << endl; // If the list is empty or has only one word, it is considered to be in alphabetical order
            return;
        }

        Node* current = head; // Start from the head of the list
        bool isOrdered = true; // Flag to track if the list is in alphabetical order

        while (current->next != nullptr) { // Traverse the list until the second-to-last node
            if (current->word > current->next->word) { // Compare the current word with the next word to check for alphabetical order
                cout << "Order violation: \"" << current->word // Print the current word and the next word if they are out of order
                     << "\" comes before \"" << current->next->word << "\"" << endl; // Set the flag to false if the order is violated
                isOrdered = false; // Move to the next node
            }
            current = current->next; // Move to the next node
        }

        if (isOrdered) { // If the flag is still true after traversing the list, it means the list is in alphabetical order
            cout << "Alphabetical order exists." << endl; // Print a message indicating that the list is in alphabetical order
        }
    }
};

int main() {
    LinkedList wordList; // Create a linked list to store words
    string inputLine; // Variable to hold user input

    cout << "Enter words (one per line, empty line to finish):" << endl; // Prompt the user for input

    while (true) { // Loop to read user input until an empty line is entered
        getline(cin, inputLine); // Read a line of input from the user
        if (inputLine.empty()) break; // If the input line is empty, break the loop to end input
        wordList.addBack(inputLine); // Add the input word to the linked list using addBack
    }

    cout << "\nWords entered:" << endl; // Display the words entered by the user
    wordList.displayWords();

    cout << "\nChecking alphabetical order:" << endl; // Check if the words in the list are in alphabetical order
    wordList.checkAlphabeticalOrder();

    return 0;
}
