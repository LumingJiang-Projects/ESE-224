#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;


struct Node { // Node structure for circular list
    int data; // Data stored in the node
    Node* next; // Pointer to the next node

    Node(int d) { // Constructor to initialize node
        data = d; // Initialize data
        next = nullptr; // Initialize next pointer to null
    }
};

class CircularList { // Circular linked list class
private: // Pointer to the current node (cursor)
    Node* cursor; // Pointer to the current node (cursor)

public: 
    // Constructor
    CircularList() { // Initialize cursor to null
        cursor = nullptr; // Initialize cursor to null
    }

    // Destructor
    ~CircularList() { // Free all nodes
        while (!empty()) { // While the list is not empty, remove nodes
            remove();// Remove the node after the cursor
        }
    }

    // Check if empty
    bool empty() const { // Check if the list is empty by checking if cursor is null
        return cursor == nullptr; // Return true if cursor is null (list is empty), otherwise return false
    }

    // Return front (node after cursor)
    int front() const { // If the list is empty, return -1 (or some error value)
        if (empty()) return -1; // If the list is empty, return -1 (or some error value)
        return cursor->next->data; // Return the data of the node after the cursor (the front node)
    }

    // Return back (cursor node)
    int back() const { // If the list is empty, return -1 (or some error value)
        if (empty()) return -1; // If the list is empty, return -1 (or some error value)
        return cursor->data; // Return the data of the cursor node (the back node)
    }

    // Advance cursor
    void advance() { // If the list is not empty, move the cursor to the next node
        if (!empty()) // If the list is not empty, move the cursor to the next node
            cursor = cursor->next; // Move the cursor to the next node
    }

    // Add after cursor
    void add(int e) { // Create a new node with the given data
        Node* newNode = new Node(e); // Create a new node with the given data

        if (empty()) { // If the list is empty, new node points to itself and becomes the cursor
            newNode->next = newNode; // New node points to itself (circular)
            cursor = newNode; // New node becomes the cursor
        } else {
            newNode->next = cursor->next; // Link the new node to the node after the cursor
            cursor->next = newNode; // Link the cursor to the new node
        }
    }

    // Remove node after cursor
    void remove() { // If the list is empty, do nothing
        if (empty()) return; // Store the node to be removed (the node after the cursor) in a temporary variable

        Node* old = cursor->next; // If the node to be removed is the cursor itself (only one node in the list), set cursor to null

        if (old == cursor) {   // only one node
            cursor = nullptr; // Set cursor to null (list becomes empty)
        } else { 
            cursor->next = old->next; // Link the cursor to the node after the one being removed (bypass the old node)
        }

        delete old; // Delete the old node to free memory
    }

    // Display full list once around
    void display() const { // If the list is empty, do nothing
        if (empty()) return; // Start from the node after the cursor (the front node)

        Node* start = cursor->next; // Store the starting node to know when we've completed a full circle
        Node* temp = start; // Traverse the list and print each node's data until we return to the starting node

        do { // Print the current node's data
            cout << temp->data << " "; // Move to the next node
            temp = temp->next; // Continue until we return to the starting node
        } while (temp != start); // Continue until we return to the starting node

        cout << endl; // Print a newline after displaying the list
    }
};

int main() {

    srand(time(NULL)); // Seed the random number generator with the current time

    CircularList player1; // Create circular list for player 1
    CircularList player2; // Create circular list for player 2

    // Build board 1–10
    for (int i = 1; i <= 10; i++) { // Add numbers 1 to 10 to both players' lists
        player1.add(i); // Add number i to player 1's list
        player2.add(i); // Add number i to player 2's list
    }

    // Reposition cursor so back() = 1
    while (player1.back() != 1) // Move player 1's cursor until the back node is 1
        player1.advance(); // Move player 1's cursor until the back node is 1

    while (player2.back() != 1) // Move player 2's cursor until the back node is 1
        player2.advance(); // Move player 2's cursor until the back node is 1

    cout << "Player 1's List: "; // Display player 1's list (should start with 1 at the back)
    player1.display(); // Display player 1's list (should start with 1 at the back)

    cout << "Player 2's List: "; // Display player 2's list (should start with 1 at the back)
    player2.display(); // Display player 2's list (should start with 1 at the back)

    int traversals1 = 0; // Initialize traversal count for player 1
    int traversals2 = 0; // Initialize traversal count for player 2
    int totalRolls = 0; // Initialize total dice rolls count

    // Game loop
    while (traversals1 < 3 && traversals2 < 3) { // Continue the game until either player has traversed the board 3 times

        // Player 1 turn
        int dice = 1 + rand() % 6; // Roll a six-sided die (generate a random number between 1 and 6)
        totalRolls++; // Increment total dice rolls count
        cout << "Player 1's Dice Roll: " << dice << endl; // Display player 1's dice roll

        for (int i = 0; i < dice; i++) { // Move player 1's cursor forward by the number of spaces rolled on the die
            player1.advance(); // Move player 1's cursor forward by the number of spaces rolled on the die
            if (player1.back() == 1) // If player 1's cursor lands on 1, increment player 1's traversal count
                traversals1++; // If player 1's cursor lands on 1, increment player 1's traversal count
        }

        cout << "Player 1's Traversals: " << traversals1 << endl; // Display player 1's traversal count

        if (traversals1 >= 3) // If player 1 has traversed the board 3 times, break the loop and end the game
            break; // If player 1 has traversed the board 3 times, break the loop and end the game

        // Player 2 turn
        dice = 1 + rand() % 6; // Roll a six-sided die (generate a random number between 1 and 6)
        totalRolls++; // Increment total dice rolls count
        cout << "Player 2's Dice Roll: " << dice << endl; // Display player 2's dice roll

        for (int i = 0; i < dice; i++) { // Move player 2's cursor forward by the number of spaces rolled on the die
            player2.advance(); // Move player 2's cursor forward by the number of spaces rolled on the die
            if (player2.back() == 1) // If player 2's cursor lands on 1, increment player 2's traversal count
                traversals2++; // If player 2's cursor lands on 1, increment player 2's traversal count
        }

        cout << "Player 2’s Traversals: " << traversals2 << endl; // Display player 2's traversal count
    }

    cout << "Total Dice Rolls: " << totalRolls << endl; // Display the total number of dice rolls taken in the game

    if (traversals1 >= 3)
        cout << "Winner: Player 1" << endl; // If player 1 has traversed the board 3 times, declare player 1 as the winner
    else
        cout << "Winner: Player 2" << endl; // If player 2 has traversed the board 3 times, declare player 2 as the winner

    return 0;
}