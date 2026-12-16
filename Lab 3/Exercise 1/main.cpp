#include <iostream>
#include <string>
using namespace std;

class Node // Represents a song in the linked list
{
public:
    string title; // Song title
    string artist; // Song artist
    int year; // Year of release
    Node* next; // Pointer to the next node in the list

    Node(string t, string a, int y) // Constructor to initialize a node
    {
        title = t; // Initialize title
        artist = a; // Initialize artist
        year = y; // Initialize year
        next = nullptr; // Initialize next pointer to null
    }
};

class SongList // Manages the linked list of songs
{
private:
    Node* head; // Pointer to the head of the linked list

public: // Constructor (initializes an empty list)
    SongList() // Constructor to initialize the song list
    {
        head = nullptr; // Start with an empty list (head is null)
    }

   
    ~SongList() // Destructor to clean up memory
    {
        while (head != nullptr) // Loop through the list and delete each node
        {
            Node* temp = head; // Store the current head in a temporary variable
            head = head->next; // Move the head pointer to the next node
            delete temp; // Delete the old head node to free memory
        }
    }

    
    void addAlphabetically(string title, string artist, int year) // Adds a new song to the list in alphabetical order by title
    {
        Node* newNode = new Node(title, artist, year); // Create a new node with the given song details

        // If list is empty OR should go at front
        if (head == nullptr || title < head->title)
        {
            newNode->next = head; // Point the new node's next to the current head (which could be null)
            head = newNode; // Update head to point to the new node, making it the new first node in the list
            return; // Exit the function after adding the new node at the front
        }

        Node* p1 = head; // Pointer to track the current node (starting at head)
        Node* p2 = head->next; // Pointer to track the next node (starting at the second node)

        // Move forward until correct spot
        while (p2 != nullptr && p2->title <= title) // Loop through the list until we find the correct position for the new node (where p2's title is greater than the new node's title)
        {
            p1 = p2; // Move p1 to the next node (p2)
            p2 = p2->next; // Move p2 to the next node (p2's next)
        }

        // Insert between p1 and p2
        p1->next = newNode; // Point p1's next to the new node, inserting it into the list
        newNode->next = p2; // Point the new node's next to p2, completing the insertion between p1 and p2
    }

    
    void remove(string title) // Removes a song from the list by title
    {
        if (head == nullptr) // Check if the list is empty before attempting to remove a song
        {
            cout << "Warning: list is empty\n"; // Print a warning message if the list is empty and return without doing anything
            return;
        }

        /// If the song to remove is the head of the list
        if (head->title == title) // Check if the head node's title matches the title to be removed
        {
            Node* temp = head; // Store the current head in a temporary variable to delete it later
            head = head->next; // Move the head pointer to the next node, effectively removing the current head from the list
            delete temp; // Delete the old head node to free memory
            return; // Exit the function after removing the head node
        }

        Node* p1 = head; // Pointer to track the current node (starting at head)
        Node* p2 = head->next; // Pointer to track the next node (starting at the second node)

        while (p2 != nullptr && p2->title != title) // Loop through the list until we find the node with the matching title or reach the end of the list
        {
            p1 = p2;// Move p1 to the next node (p2)
            p2 = p2->next;// Move p2 to the next node (p2's next)
        }

        if (p2 == nullptr) // Check if we reached the end of the list without finding the song to remove
        {
            cout << "Warning: \"" << title << "\" is not in the list\n"; // Print a warning message if the song is not found in the list and return without doing anything
            return; // Exit the function if the song to remove is not found in the list
        }

        p1->next = p2->next; // Point p1's next to p2's next, effectively removing p2 from the list
        delete p2; // Delete the node p2 to free memory after it has been removed from the list
    }

   // Displays the titles of all songs in the list
    void display()
    {
        Node* temp = head;
        while (temp != nullptr)
        {
            cout << temp->title << endl;
            temp = temp->next;
        }
    }
};

// Main function to demonstrate the functionality of the SongList class
int main()
{
    SongList songs; // Create an instance of the SongList class to manage our list of songs

    cout << "Enter songs in format('Title', 'Author', Year):\n"; // Prompt the user to enter songs in a specific format (title, artist, year)

   
// Read songs from user input until an empty title is entered
    while (true)
    {
        string line;
        getline(cin, line);

        // Find first pair of quotes for title
        int q1 = line.find('\'');
        int q2 = line.find('\'', q1 + 1);
        string title = line.substr(q1 + 1, q2 - q1 - 1);

        // Stop if title is empty
        if (title == "")
            break;

        // Find second pair of quotes for artist
        int q3 = line.find('\'', q2 + 1); // Find the next quote after the title's closing quote to start looking for the artist
        int q4 = line.find('\'', q3 + 1); // Find the next quote after the artist's opening quote to find the closing quote for the artist
        string artist = line.substr(q3 + 1, q4 - q3 - 1); // Extract the artist's name from the input line using the positions of the quotes

        // Find year (after last comma)
        int comma = line.rfind(','); // Find the position of the last comma in the input line, which separates the year from the title and artist
        int year = stoi(line.substr(comma + 1)); // Extract the year from the input line by taking the substring after the last comma and converting it to an integer using stoi

        songs.addAlphabetically(title, artist, year); // Add the song to the list in alphabetical order using the addAlphabetically method of the SongList class
    }

    cout << "\nExpected Output — After adding all songs (alphabetical order)\n"; // Print a header for the expected output after adding all songs to the list in alphabetical order
    songs.display();

    cout << "\nSongs to remove (Letter case sensitive):\n"; // Prompt the user to enter the titles of the songs they want to remove from the list, indicating that the input is case sensitive

    // Always remove 3 songs (based on test case)
    for (int i = 0; i < 3; i++)
    {
        string title;
        getline(cin, title);
        songs.remove(title);
    }

    cout << "\nExpected Output — After removing three songs\n"; // Print a header for the expected output after removing the specified songs from the list
    songs.display(); // Display the remaining songs in the list after the removals using the display method of the SongList class

    return 0;
}