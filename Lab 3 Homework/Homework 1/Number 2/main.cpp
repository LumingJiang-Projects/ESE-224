#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

template <typename E> // E can be int (for year) or string (for town)
class Node_Temp // Node for the linked list
{
public: // Made public for simplicity
    string title; // song title
    string artist; // artist name
    E extraData; // additional data (year or town)
    Node_Temp<E>* next; // pointer to the next node

    Node_Temp(string t, string a, E e) // Constructor
    {
        title = t; // Initialize title
        artist = a; // Initialize artist
        extraData = e; // Initialize extra data
        next = nullptr; // Initialize next pointer to null
    }
};


template <typename E> // Linked list class to manage the nodes
class LinkedList_Temp // E can be int (for year) or string (for town)
{
private: // Pointer to the head of the list
    Node_Temp<E>* head; // Pointer to the head of the list

public: // Constructor and Destructor
    LinkedList_Temp() // Constructor initializes head to null
    {
        head = nullptr; // Initialize head to null
    }

    ~LinkedList_Temp() // Destructor to clean up memory
    {
        while (head != nullptr) // Loop to delete all nodes
        {
            Node_Temp<E>* temp = head; // Store current head in temp
            head = head->next; // Move head to the next node
            delete temp; // Delete the old head node
        }
    }

    void addAlphabetically(string title, string artist, E data) // Method to add a new node in alphabetical order
    {
        Node_Temp<E>* newNode = new Node_Temp<E>(title, artist, data); // Create a new node with the given title, artist, and extra data

        if (head == nullptr || title < head->title) // If the list is empty or the new title should be the new head
        {
            newNode->next = head; // Point new node to the current head
            head = newNode; // Update head to the new node
            return; // Exit the method after adding the new head
        }

        Node_Temp<E>* p1 = head; // Pointer to traverse the list, starting at the head
        Node_Temp<E>* p2 = head->next; // Pointer to the next node, starting at the second node

        while (p2 != nullptr && p2->title <= title) // Traverse the list until we find the correct position for the new node
        {
            p1 = p2; // Move p1 to the next node
            p2 = p2->next; // Move p2 to the next node
        }

        p1->next = newNode; // Point p1 to the new node
        newNode->next = p2; // Point the new node to p2, which is the next node in the list
    }

    void display() // Method to display the contents of the list
    {
        Node_Temp<E>* temp = head; // Pointer to traverse the list, starting at the head
        cout << "======================================\n"; // Print a separator line
        while (temp != nullptr) // Loop through the list until we reach the end
        {
            cout << temp->title << " - " << temp->artist << endl; // Print the title and artist of the current node
            temp = temp->next; // Move to the next node in the list
        }
        cout << "======================================\n"; // Print a separator line after displaying the list
    }
};


class EarningsList // Class to manage the earnings of songs and artists
{
private: // Two linked lists: one for songs and one for artists

    // Node for songs (sorted by decreasing earnings)
    struct SongNode // Node structure for songs
    {
        string title; // song title
        string artist; // artist name
        float earnings; // earnings for the song
        SongNode* next; // pointer to the next song node
    };

    // Node for artists (total earnings)
    struct ArtistNode // Node structure for artists
    {
        string artist; // artist name
        float totalEarnings; // total earnings for the artist
        ArtistNode* next; // pointer to the next artist node
    };

    SongNode* songHead; // pointer to the head of the song list
    ArtistNode* artistHead; // pointer to the head of the artist list

public:
    EarningsList() // Constructor initializes both heads to null
    {
        songHead = nullptr; // Initialize song head to null
        artistHead = nullptr; // Initialize artist head to null
    }

    ~EarningsList() // Destructor to clean up memory for both lists
    {
        // Clean up songs
        while (songHead != nullptr) // Loop to delete all song nodes
        {
            SongNode* temp = songHead; // Store current song head in temp
            songHead = songHead->next; // Move song head to the next node
            delete temp; // Delete the old song head node
        }
        // Clean up artists
        while (artistHead != nullptr) // Loop to delete all artist nodes
        {
            ArtistNode* temp = artistHead; // Store current artist head in temp
            artistHead = artistHead->next; // Move artist head to the next node
            delete temp; // Delete the old artist head node
        }
    }

    void addSong(string title, string artist, float earnings) // Method to add a new song and update the artist's total earnings
    { 
        SongNode* newSong = new SongNode{title, artist, earnings, nullptr}; // Create a new song node with the given title, artist, and earnings

        // Insert into song list (descending order)
        if (songHead == nullptr || earnings > songHead->earnings) // If the song list is empty or the new song has higher earnings than the current head
        {
            newSong->next = songHead; // Point new song to the current head
            songHead = newSong; // Update song head to the new song
        }
        else
        {
            SongNode* temp = songHead; // Pointer to traverse the song list, starting at the head
            while (temp->next != nullptr && 
                   temp->next->earnings >= earnings) // Traverse the song list until we find the correct position for the new song
            {
                temp = temp->next; // Move to the next song node
            }
            newSong->next = temp->next; // Point new song to the next node in the list
            temp->next = newSong; // Point the current node to the new song, inserting it into the list
        }

        // Update artist totals
        updateArtist(artist, earnings);
    }

    void updateArtist(string artist, float earnings) // Method to update the total earnings for an artist or add a new artist if they don't exist
    {
        ArtistNode* temp = artistHead; // Pointer to traverse the artist list, starting at the head
        ArtistNode* prev = nullptr; // Pointer to keep track of the previous node while traversing

        // Check if artist exists
        while (temp != nullptr && temp->artist != artist) // Traverse the artist list to find the artist
        {
            prev = temp; // Update previous pointer to the current node
            temp = temp->next; // Move to the next artist node
        }

        if (temp != nullptr) // If the artist is found, update their total earnings
        {
            temp->totalEarnings += earnings; // Add the new earnings to the existing total
        }
        else
        {
            ArtistNode* newArtist =
                new ArtistNode{artist, earnings, artistHead}; // Create a new artist node with the given artist name and earnings, and point it to the current head of the artist list
            artistHead = newArtist; // Update artist head to the new artist, effectively adding it to the front of the list
        }

        sortArtists(); // Sort the artist list after updating the earnings to maintain descending order
    }

    // Method to sort the artist list by total earnings in descending order using bubble sort
    void sortArtists()
    {
        if (!artistHead) return; // If the artist list is empty, no sorting is needed

        for (ArtistNode* i = artistHead; i != nullptr; i = i->next) // Outer loop to traverse the artist list
        { 
            for (ArtistNode* j = i->next; j != nullptr; j = j->next) // Inner loop to compare the current artist with the next artists in the list
            {
                if (j->totalEarnings > i->totalEarnings) // If the next artist has higher total earnings than the current artist, swap their data
                {
                    swap(i->artist, j->artist); // Swap artist names
                    swap(i->totalEarnings, j->totalEarnings); // Swap total earnings
                }
            }
        }
    }


    void displaySongs() // Method to display the list of songs sorted by decreasing earnings
    {
        cout << "\n>>> Songs by Decreasing Earnings <<<\n"; // Print a header for the song list
        if (songHead == nullptr) // If the song list is empty, print a message indicating that there are no songs in the database
        {
            cout << "No songs in the database.\n"; // Print message for empty song list
        }
        else
        {
            SongNode* temp = songHead; // Pointer to traverse the song list, starting at the head
            while (temp != nullptr) // Loop through the song list until we reach the end
            {
                cout << left << setw(30) << temp->title // Print the song title, left-aligned with a width of 30 characters
                     << " - $" << fixed << setprecision(2) // Print the earnings for the song, formatted to 2 decimal places
                     << temp->earnings << endl; // Move to the next song node in the list
                temp = temp->next; // Move to the next song node in the list
            }
        }
    }

// Method to display the list of artists sorted by total earnings in descending order
    void displayArtists()
    {
        cout << "\n>>> Artist by Total Earnings <<<\n"; // Print a header for the artist list
        if (artistHead == nullptr) // If the artist list is empty, print a message indicating that there are no artists in the database
        {
            cout << "No artists in the database.\n"; // Print message for empty artist list
        }
        else
        {
            ArtistNode* temp = artistHead; // Pointer to traverse the artist list, starting at the head
            while (temp != nullptr) // Loop through the artist list until we reach the end
            {
                cout << left << setw(30) << temp->artist // Print the artist name, left-aligned with a width of 30 characters
                     << " - $" << fixed << setprecision(2) // Print the total earnings for the artist, formatted to 2 decimal places
                     << temp->totalEarnings << endl; // Move to the next artist node in the list
                temp = temp->next; // Move to the next artist node in the list
            }
        }
    }
};


// Helper function to parse input in format 'title','Author','Earnings'
bool parseEarningsInput(string line, string& title, string& artist, float& earnings)
{
    // Find the single quotes
    int q1 = line.find('\''); // Find the first single quote for the title
    if (q1 == string::npos) return false; // If the first single quote is not found, return false (invalid format)
    
    int q2 = line.find('\'', q1 + 1); // Find the second single quote for the title
    if (q2 == string::npos) return false; // If the second single quote is not found, return false (invalid format)
    
    title = line.substr(q1 + 1, q2 - q1 - 1); // Extract the title from the input string using the positions of the single quotes

    int q3 = line.find('\'', q2 + 1); // Find the first single quote for the artist, starting after the title
    if (q3 == string::npos) return false; // If the first single quote for the artist is not found, return false (invalid format)
    
    int q4 = line.find('\'', q3 + 1); // Find the second single quote for the artist, starting after the first artist quote
    if (q4 == string::npos) return false; // If the second single quote for the artist is not found, return false (invalid format)
    
    artist = line.substr(q3 + 1, q4 - q3 - 1); // Extract the artist from the input string using the positions of the single quotes

    // Find the earnings value (after the last comma and quotes)
    int comma = line.rfind(','); // Find the last comma in the input string, which should be before the earnings value
    if (comma == string::npos) return false; // If the comma is not found, return false (invalid format)
    
    try
    {
        earnings = stof(line.substr(comma + 1)); // Extract the earnings value from the input string and convert it to a float using stof
    }
    catch (...) // Catch any exceptions that may occur during the conversion of the earnings value
    {
        return false; // If the conversion fails (e.g., if the earnings value is not a valid number), return false (invalid format)
    }

    return true;
}

int main()
{

    EarningsList earningsDB; // Create an instance of the EarningsList class to manage the songs and artists


    cout << "\nEnter songs in format: 'Title','Author','Earnings'\n"; // Prompt the user to enter songs in the specified format
   
   // Loop to read user input for songs until an empty line is entered
    int songCount = 0;
    while (true)
    {
        string line;
        cout << "Enter song: ";
        getline(cin, line);

        if (line.empty())
        {
            break;
        }

        string title, artist; // Variables to hold the parsed title and artist from the user input
        float earnings; // Variable to hold the parsed earnings value from the user input

        if (parseEarningsInput(line, title, artist, earnings)) // If the input is successfully parsed, validate the data and add the song to the earnings database
        {
            if (title.empty() || artist.empty())
            {
                cout << "  Error: Title and Author cannot be empty.\n";
                continue;
            }
            if (earnings < 0)
            {
                cout << "  Error: Earnings must be non-negative.\n";
                continue;
            }
            earningsDB.addSong(title, artist, earnings);
            songCount++;
        
        }
        else
        {
            cout << "  Error: Invalid format. Use: 'Title','Author','Earnings'\n";
        }
    }

    if (songCount == 0) // If no songs were added, print a message and exit the program
    {
        cout << "\nNo songs were added.\n";
        return 0;
    }

    // Display the earnings lists
    earningsDB.displaySongs(); // Display the list of songs sorted by decreasing earnings
    earningsDB.displayArtists(); // Display the list of artists sorted by total earnings in descending order


    return 0;
}