#include <iostream>
using namespace std;

class Queue { // circular linked list implementation
private: 
    struct Node { // node structure
        int data; // data field
        Node* next; // pointer to next node
    };
    Node* rear; // points to last node
    int count; // number of elements in the queue

public: // constructor
    Queue() { // initialize an empty queue
        rear = nullptr; // rear points to last node
        count = 0; // initialize count to 0
    }

    ~Queue() { // destructor to free memory
        while (!empty()) dequeue(); // dequeue all elements to free memory
    }

    void enqueue(int e) { // add element to rear of queue
        Node* newNode = new Node; // create new node
        newNode->data = e; // set data

        if (rear == nullptr) { // empty queue
            rear = newNode; // rear points to new node  
            rear->next = rear; // circular link to itself
        } else {
            newNode->next = rear->next; // new node points to front (rear->next)
            rear->next = newNode; // rear points to new node
            rear = newNode; // update rear to new node
        }
        count++; // increment count
    }

    int dequeue() { // remove element from front of queue
        if (empty()) return -1; // return -1 if queue is empty

        Node* front = rear->next; // front node is rear->next
        int value = front->data; /// store value to return

        if (rear == front) { // only one element
            delete front; // free memory
            rear = nullptr; // queue is now empty
        } else {
            rear->next = front->next; // rear points to new front
            delete front; // free memory of old front
        }
        count--; // decrement count
        return value; // return dequeued value
    }

    bool empty() { // check if queue is empty
        return rear == nullptr; // empty if rear is nullptr
    }

    int size() { // return number of elements in queue
        return count; // return count of elements
    }

    int frontElement() { // return front element without removing it
        if (empty()) return -1; // return -1 if queue is empty
        return rear->next->data; // front element is rear->next
    }
};

// Simplified Josephus problem: only display every nn-th eliminated person up to n/nn
void josephusSimplified() {
    int n, nn;
    cout << "Input Sequence:\n";
    cout << "n: ";
    cin >> n;
    cout << "nn: ";
    cin >> nn;

    Queue q;

    // enqueue people 1 to n
    for (int i = 1; i <= n; i++) { // enqueue people numbered 1 to n
        q.enqueue(i); // add person i to the queue
    }

    cout << "Output Sequence:\n"; // display every nn-th eliminated person

    int eliminatedCount = 0; // count of eliminated people displayed
    int totalEliminated = n / nn; // only display every nn-th up to n/nn

    bool first = true; // flag to manage comma separation in output

    // simulate Josephus
    int counter = 1; // counter to track position in elimination
    while (!q.empty() && eliminatedCount < totalEliminated) { // continue until queue is empty or we've displayed n/nn eliminated people
        int person = q.dequeue(); // get next person from queue

        if (counter % nn == 0) { // if this person is the nn-th to be
            if (!first) cout << ", "; // add comma before next output if it's not the first one
            cout << person; // display the eliminated person
            eliminatedCount++; // increment count of displayed eliminated
            first = false; // after first output, set flag to false for comma separation
        } else { 
            q.enqueue(person); // put back in queue
        }

        counter++; // increment counter for next person
    }

    cout << endl; // end output with a newline
}

// Main function to run the Josephus problem simulation
int main() {
    cout << " Exercise 2: Josephus Problem\n\n";
    josephusSimplified();
    return 0;
}