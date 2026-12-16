#include <iostream>
#include <string>
#include <vector> // Used for exercise 1c because we need dynamic arrays to represent the sidings
#include <cctype> // Used for isalpha function in exercise 1a
using namespace std;


class Stack { // Stack implemented using a linked list

private: // Node structure for linked list
    struct Node { // Node structure for linked list
        char data; // Data stored in the node
        Node* next; // Pointer to the next node
    };

    Node* topNode; // Pointer to the top node of the stack
    int count; // Number of elements in the stack

public:

    Stack() { // Constructor to initialize the stack
        topNode = NULL; // Initialize topNode to NULL
        count = 0; // Initialize count to 0
    }

    ~Stack() { // Destructor to clean up memory
        while (!empty()) { // Pop all elements to free memory
            pop(); // Pop will delete the nodes
        }
    }

    // Stack operations
    void push(char e) {
        Node* newNode = new Node;
        newNode->data = e;
        newNode->next = topNode;
        topNode = newNode;
        count++;
    }

    // Pop returns the value of the popped element, or '\0' if stack is empty
    char pop() {
        if (empty()) {
            cout << "Stack is empty\n";
            return '\0';
        }
        Node* temp = topNode;
        char value = temp->data;
        topNode = topNode->next;
        delete temp;
        count--;
        return value;
    }

    // Top returns the value of the top element without removing it, or '\0' if stack is empty
    char top() {
        if (empty())
            return '\0';
        return topNode->data;
    }

    // Size, empty, and full functions
    int size() {
        return count;
    }

    // Empty checks if the stack is empty
    bool empty() {
        return topNode == NULL;
    }

    // Full checks if we can allocate a new node (not really a common stack operation, but included for completeness)
    bool full() {
        Node* temp = new(nothrow) Node;
        if (temp == NULL)
            return true;
        delete temp;
        return false;
    }

    // Display function to show stack contents (for debugging)
    void stack_display() {
        Node* temp = topNode;
        cout << "Stack elements: ";
        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

//Exercise 1a : Push/Pop Sequence
void pushPopExample() {
    Stack s;
    string input;
    cout << "Enter the sequence (letters and * separated by spaces):\n"; // Example input: A B * C * *
    getline(cin, input); // Read the entire line of input

    cout << "\nOutput Sequence:\n"; // Process the input character by character
    for (char c : input) { // Iterate through each character in the input string
        if (c == '*') { // If the character is '*', pop from the stack and print it
            cout << s.pop() << " "; // Print the popped value followed by a space
        }
        else if (isalpha(c)) { // If the character is a letter, push it onto the stack
            s.push(c); // Push the character onto the stack
        }
    }
    cout << endl; // Print a newline at the end of the output sequence
}

// Exercise 1b : Balanced Parentheses checks if the parentheses in the input string are balanced
bool isBalanced(string expr) {
    Stack s;
    for (char c : expr) {
        if (c == '(' || c == '[' || c == '{') {
            s.push(c);
        }
        else if (c == ')' || c == ']' || c == '}') {
            if (s.empty()) return false;
            char top = s.pop();
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{')) return false;
        }
    }
    return s.empty();
}

// balancedExample prompts the user for an expression and checks if it is balanced
void balancedExample() {
    string input;
    cout << "\nEnter expression: ";
    cin >> input;
    if (isBalanced(input))
        cout << "Balanced\n";
    else
        cout << "Not Balanced\n";
}

// Exercise 1c : Railroad Switching simulates the process of rearranging train cars using a stack (siding)
void printTrack(string name, vector<int> track) { // Helper function to print the contents of a track (siding)
    cout << name << ": "; // Print the name of the track
    for (int i = 0; i < track.size(); i++) { // Iterate through the track and print each car number
        cout << track[i]; // Print the car number
        if (i < track.size() - 1) cout << ", "; // Print a comma and space between car numbers, but not after the last one
    }
    cout << endl; // Print a newline at the end of the track display
}

void railroadExample() { // Main function for the railroad switching exercise
    int n;
    cout << "\nHow many cars? "; // Prompt the user for the number of cars
    cin >> n; // Read the number of cars from the user

    vector<int> starting; // Vector to represent the starting siding (input track)
    vector<int> siding2; // Vector to represent the second siding (stack used for rearranging)
    vector<int> siding3; // Vector to represent the third siding (output track where cars are arranged in order)

    cout << "Enter car numbers:\n"; // Prompt the user to enter the car numbers in the starting siding 
    for (int i = 0; i < n; i++) { // Loop to read the car numbers from the user
        int x; // Variable to hold the current car number being read
        cin >> x; // Read the car number from the user
        starting.push_back(x); // Add the car number to the starting siding vector
    }

    cout << "\nInput Sequence: "; // Print the input sequence of car numbers
    for (int i = 0; i < starting.size(); i++) { // Loop to print the car numbers in the starting siding
        cout << starting[i]; // Print the current car number
        if (i < starting.size() - 1) cout << ", "; // Print a comma and space between car numbers, but not after the last one
    }

    cout << "\nOutput Sequence:\n"; // Variable to keep track of the next expected car number in the output sequence (starting from 1)

    int expected = 1; // Loop until both the starting siding and the second siding are empty (all cars have been processed)

    while (!starting.empty() || !siding2.empty()) { // Move cars from starting siding to either siding2 or siding3 based on whether they match the expected number

        // Move car from starting siding to siding2 or siding3
        if (!starting.empty()) { // Check if there are still cars in the starting siding
            int car = starting.front(); // Get the car number at the front of the starting siding
            starting.erase(starting.begin()); // Remove the car from the starting siding (simulate moving it)

            if (car == expected) { // If the car matches the expected number, move it directly to siding3 (output track)
                siding3.push_back(car); // Add the car to siding3
                expected++; // Increment the expected number for the next car in the output sequence
            } else { // If the car does not match the expected number, move it to siding2 (the stack used for rearranging)
                siding2.push_back(car); // Add the car to siding2
            }
            // Print after every move
            printTrack("Starting Siding", starting);
            printTrack("Siding 2", siding2);
            printTrack("Siding 3", siding3);
            cout << endl;
        }

        // Move car from siding2 to siding3 if it matches expected
        while (!siding2.empty() && siding2.back() == expected) {
            siding3.push_back(siding2.back());
            siding2.pop_back();
            expected++;

            // Print after every move
            printTrack("Starting Siding", starting);
            printTrack("Siding 2", siding2);
            printTrack("Siding 3", siding3);
            cout << endl;
        }
    }

    // Final output of the arranged cars in siding3
    cout << "Result: ";
    for (int i = 0; i < siding3.size(); i++) {
        cout << siding3[i];
        if (i < siding3.size() - 1) cout << ", ";
    }
    cout << endl;
}

// Main function to run the exercises
int main() {

    // Exercise 1a: Push/Pop Sequence prompts the user for a sequence of letters and '*' characters, processes the sequence using a stack, and outputs the result
    cout << "Exercise 1a: Push/Pop Sequence\n";
    cin.ignore();
    pushPopExample();

    // Exercise 1b: Balanced Parentheses prompts the user for an expression and checks if the parentheses in the expression are balanced using a stack
    cout << "\nExercise 1b: Balanced Parentheses\n";
    balancedExample();

    // Exercise 1c: Railroad Switching simulates the process of rearranging train cars using a stack (siding) and outputs the steps taken to achieve the desired order
    cout << "\nExercise 1c: Railroad Switching\n";
    railroadExample();

    return 0; // Return 0 to indicate successful execution of the program
}
