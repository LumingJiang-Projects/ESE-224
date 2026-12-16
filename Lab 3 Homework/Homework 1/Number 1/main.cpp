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

    // Adds a new song to the list in INVERSE alphabetical order by title (Z to A)
    void addAlphabetically(string title, string artist, int year)
    {
        Node* newNode = new Node(title, artist, year); // Create a new node with the given song details

        // If list is empty OR should go at front (Z comes before A)
        if (head == nullptr || title > head->title) // Check if the list is empty or if the new song should be placed at the front (inverse alphabetical order)
        {
            newNode->next = head; // Point the new node's next to the current head
            head = newNode; // Update the head to the new node
            return; // Exit the function after adding the new node at the front
        }

        Node* p1 = head; // Pointer to traverse the list, starting at the head
        Node* p2 = head->next; // Pointer to the next node in the list, starting at the second node

        // Move forward until correct spot (reverse comparison)
        while (p2 != nullptr && p2->title >= title) // Traverse the list until we find the correct spot for the new node (inverse alphabetical order)
        {
            p1 = p2; // Move p1 to the next node
            p2 = p2->next; // Move p2 to the next node
        }

        // Insert between p1 and p2
        p1->next = newNode; // Point p1's next to the new node
        newNode->next = p2; // Point the new node's next to p2, effectively inserting the new node between p1 and p2
    }

    // NEW METHOD
    // Returns the number of songs authored by a given artist
    int countByArtist(string artist) // Method to count the number of songs by a specific artist
    {
        int count = 0; // Initialize a counter to keep track of the number of songs by the specified artist
        Node* temp = head; // Start traversing the list from the head

        while (temp != nullptr) // Loop through the linked list until we reach the end (null)
        {
            if (temp->artist == artist) // Check if the current node's artist matches the specified artist
            {
                count++; // If it matches, increment the counter
            }
            temp = temp->next; // Move to the next node in the list
        }

        return count; // Return the total count of songs by the specified artist
    }

    void remove(string title) // Method to remove a song from the list by its title
    {
        if (head == nullptr) // Check if the list is empty
        {
            cout << "Warning: list is empty\n"; // If the list is empty, print a warning message and return
            return; // Exit the function since there are no songs to remove
        }

        if (head->title == title) // Check if the song to be removed is at the head of the list
        {
            Node* temp = head; // Store the current head in a temporary variable
            head = head->next; // Move the head pointer to the next node, effectively removing the current head from the list
            delete temp; // Delete the old head node to free memory
            return; // Exit the function after removing the head node
        }

        Node* p1 = head; // Pointer to traverse the list, starting at the head
        Node* p2 = head->next; // Pointer to the next node in the list, starting at the second node

        while (p2 != nullptr && p2->title != title) // Traverse the list until we find the node with the specified title or reach the end of the list
        {
            p1 = p2; // Move p1 to the next node 
            p2 = p2->next; // Move p2 to the next node
        }

        if (p2 == nullptr) // If we reached the end of the list without finding the song, print a warning message and return
        {
            cout << "Warning: \"" << title << "\" is not in the list\n"; // Print a warning message indicating that the song was not found in the list
            return; // Exit the function since the song to be removed was not found
        }

        p1->next = p2->next; // Update p1's next pointer to skip over p2, effectively removing p2 from the list
        delete p2; // Delete the node p2 to free memory
    }

    void display() // Method to display the titles of all songs in the list
    {
        Node* temp = head; // Start traversing the list from the head
        while (temp != nullptr) // Loop through the linked list until we reach the end (null)
        {
            cout << temp->title << endl; // Print the title of the current song (node) to the console
            temp = temp->next; // Move to the next node in the list
        }
    }
};

int main()
{
    SongList songs; // Create an instance of the SongList class to manage our list of songs

    cout << "Enter songs in format('Title', 'Author', Year):\n"; // Prompt the user to enter songs in a specific format (Title, Author, Year) until an empty title is entered to stop the input process

    while (true) // Loop indefinitely to read song details from the user until an empty title is entered
    {
        string line; // Variable to store the input line from the user
        getline(cin, line); // Read a line of input from the user

        int q1 = line.find('\''); // Find the position of the first single quote, which marks the beginning of the song title
        int q2 = line.find('\'', q1 + 1); // Find the position of the second single quote, which marks the end of the song title, starting the search from the position after the first quote
        string title = line.substr(q1 + 1, q2 - q1 - 1); // Extract the song title from the input line using the positions of the single quotes

        if (title == "") // If the extracted title is an empty string, it indicates that the user has finished entering songs, so we break out of the loop
            break; // Exit the loop if an empty title is entered

        int q3 = line.find('\'', q2 + 1); // Find the position of the third single quote, which marks the beginning of the artist's name, starting the search from the position after the second quote
        int q4 = line.find('\'', q3 + 1); // Find the position of the fourth single quote, which marks the end of the artist's name, starting the search from the position after the third quote
        string artist = line.substr(q3 + 1, q4 - q3 - 1); // Extract the artist's name from the input line using the positions of the single quotes

        int comma = line.rfind(','); // Find the position of the last comma in the input line, which separates the year from the rest of the details
        int year = stoi(line.substr(comma + 1)); // Extract the year from the input line by taking the substring after the last comma and converting it to an integer using stoi

        songs.addAlphabetically(title, artist, year); // Add the song to the SongList instance using the addAlphabetically method, which will insert the song in inverse alphabetical order based on the title
    }

    cout << "\nExpected Output — After adding all songs (inverse alphabetical order)\n"; // Print a message indicating that the following output will show the songs in inverse alphabetical order after all songs have been added to the list
    songs.display(); // Call the display method to print the titles of all songs in the list to the console

    // Example usage of new method
    cout << "\nEnter artist name to count songs:\n"; // Prompt the user to enter an artist's name to count the number of songs by that artist in the list
    string artistName; // Variable to store the artist's name entered by the user
    getline(cin, artistName); // Read the artist's name from the user input
    cout << "Number of songs by " << artistName << ": " // Print the number of songs by the specified artist by calling the countByArtist method and passing the artist's name as an argument, then outputting the result to the console
         << songs.countByArtist(artistName) << endl; // Call the countByArtist method to get the number of songs by the specified artist and print the result
 
    cout << "\nSongs to remove (Letter case sensitive):\n"; // Prompt the user to enter the titles of three songs to remove from the list, indicating that the input is case sensitive

    for (int i = 0; i < 3; i++) // Loop three times to read the titles of three songs to be removed from the user input
    {
        string title; // Variable to store the title of the song to be removed
        getline(cin, title); // Read the title of the song to be removed from the user input
        songs.remove(title); // Call the remove method to remove the specified song from the list by passing the title as an argument
    }

    cout << "\nExpected Output — After removing three songs\n"; // Print a message indicating that the following output will show the songs in the list after three songs have been removed
    songs.display(); // Call the display method again to print the titles of all remaining songs in the list to the console after the specified songs have been removed

    return 0;
}