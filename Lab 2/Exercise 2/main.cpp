#include <iostream>
#include <string>
#include <sstream>
using namespace std;

struct Node { // Node structure to hold town data
    string town; // Town name
    string county; // County name
    int population; // Population of the town
    Node* next; // Pointer to the next node

    Node(string t, string c, int p) { // Constructor to initialize a node
        town = t; // Initialize town name
        county = c; // Initialize county name
        population = p; // Initialize population
        next = nullptr; // Initialize next pointer to nullptr
    }
};

class LinkedList { // LinkedList class to manage the list of towns
private:
    Node* head; // Pointer to the head of the list

public:
    LinkedList() { // Constructor to initialize the linked list
        head = nullptr; // Initialize head to nullptr
    }

    ~LinkedList() { // Destructor to clean up memory
        while (head != nullptr) { // Remove nodes until the list is empty
            removeFront(); // Remove nodes from the front of the list
        }
    }

    void addFront(string town, string county, int population) { // Add a node at the front of the list
        Node* newNode = new Node(town, county, population); // Create a new node with the given data
        newNode->next = head; // Point the new node's next to the current head
        head = newNode; // Update head to the new node
    }

    void addBack(string town, string county, int population) { // Add a node at the end of the list
        Node* newNode = new Node(town, county, population); // Create a new node with the given data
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

    void removeFront() { // Remove a node from the front of the list
        if (head != nullptr) { // Check if the list is not empty
            Node* temp = head; // Store the current head in a temporary pointer
            head = head->next; // Move the head pointer to the next node
            delete temp; // Delete the old head node to free memory
        }
    }

    void splitLists(LinkedList& oddList, LinkedList& evenList) { // Split the list into two lists based on odd and even positions
        Node* current = head; // Start from the head of the list
        int position = 1; // Position counter to determine odd or even position

        while (current != nullptr) { // Traverse the list until the end
            if (position % 2 != 0) { // If the position is odd, add the node to the oddList
                oddList.addBack(current->town, current->county, current->population); // Add the current node's data to the oddList
            } else {
                evenList.addBack(current->town, current->county, current->population); // If the position is even, add the node to the evenList
            }
            current = current->next; // Move to the next node
            position++; // Increment the position counter
        }
    }

    void displayTowns() const { // Display the town names in the list
        Node* current = head; // Start from the head of the list
        while (current != nullptr) { // Traverse the list until the end
            cout << current->town << endl; // Print the town name of the current node
            current = current->next; // Move to the next node
        }
    }


    void insertByPopulation(Node* newNode) { // Insert a node into the list in decreasing order of population
        if (head == nullptr || newNode->population > head->population) { // If the list is empty or the new node has a larger population than the head, insert at the front
            newNode->next = head; // Point the new node's next to the current head
            head = newNode; // Update head to the new node
        } else {
            Node* current = head; // Start from the head
            while (current->next != nullptr && current->next->population >= newNode->population) { // Traverse the list to find the correct position for the new node
                current = current->next; // Move to the next node
            }
            newNode->next = current->next; // Point the new node's next to the current node's next
            current->next = newNode; // Point the current node's next to the new node, inserting it into the list
        }
    }

    LinkedList createPopulationSortedList() const { // Create a new linked list sorted by population in decreasing order
        LinkedList sortedList; // Create a new linked list to hold the sorted nodes
        Node* current = head; // Start from the head of the original list
        while (current != nullptr) { // Traverse the original list until the end
            Node* newNode = new Node(current->town, current->county, current->population); // Create a new node with the same data as the current node
            sortedList.insertByPopulation(newNode); // Insert the new node into the sorted list in the correct position based on population
            current = current->next; // Move to the next node in the original list
        }
        return sortedList; // Return the new linked list sorted by population
    }
};

int main() {
    LinkedList list; // Create a linked list to store town data
    string inputLine; // Variable to hold user input

    cout << "Enter town data in format: town,country,population" << endl; // Prompt the user for input
    cout << "(Enter empty string for town name to end input)" << endl; // Instructions for ending input

    while (true) { // Loop to read user input until an empty line is entered
        getline(cin, inputLine); // Read a line of input from the user
        if (inputLine.empty()) break; // If the input line is empty, break the loop to end input

        string town, county, populationStr; // Variables to hold the parsed town name, county name, and population as a string
        int population; // Variable to hold the population as an integer
        stringstream ss(inputLine); // Create a stringstream object to parse the input line

        getline(ss, town, ','); // Parse the town name from the input line
        getline(ss, county, ','); // Parse the county name from the input line
        getline(ss, populationStr, ','); // Parse the population from the input line as a string
        population = stoi(populationStr); // Convert the population string to an integer

        list.addFront(town, county, population); // Add the parsed data to the linked list using addFront
    }


    LinkedList oddList, evenList; // Create two linked lists to hold the odd and even position nodes
    list.splitLists(oddList, evenList); // Split the original list into two lists based on odd and even positions

    cout << "\nFirst list (odd positions):" << endl; // Display the odd position list
    oddList.displayTowns(); // Display the town names in the odd position list

    cout << "\nSecond list (even positions):" << endl; // Display the even position list
    evenList.displayTowns(); // Display the town names in the even position list


    LinkedList populationSortedList = list.createPopulationSortedList(); // Create a new linked list sorted by population in decreasing order

    cout << "\nTowns in decreasing order of population:" << endl; // Display the population sorted list
    populationSortedList.displayTowns(); // Display the town names in the population sorted list

    return 0;
}
