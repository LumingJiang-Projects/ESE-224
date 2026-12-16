#include <iostream>
#include <string>
using namespace std;

template <typename E> // This replaces "int" (now town)
class LinkedList_Temp; // Forward declaration for friend class

template <typename E> // This replaces "int" (now town)
class Node_temp // This replaces "Node" (now Node_temp)
{
private: // Data members
    string title; // This replaces "name" (now title)
    string artist; // This replaces "population" (now artist)
    E searched;  // This replaces "year" (now town)
    Node_temp<E>* next; // This replaces "Node*" (now Node_temp<E>*)

    friend class LinkedList_Temp<E>; // This replaces "friend class LinkedList;" (now friend class LinkedList_Temp<E>;)

public:
    Node_temp(string t, string a, E s) // This replaces "Node(string n, int p, int y)" (now Node_temp(string t, string a, E s))
    {
        title = t; // This replaces "name = n;" (now title = t;)
        artist = a; // This replaces "population = p;" (now artist = a;)
        searched = s; // This replaces "year = y;" (now searched = s;)
        next = nullptr; // This replaces "next = nullptr;" (now next = nullptr;)
    }
};

template <typename E> // This replaces "class LinkedList" (now class LinkedList_Temp)
class LinkedList_Temp // This replaces "class LinkedList" (now class LinkedList_Temp)
{
private: // Data member
    Node_temp<E>* head; // This replaces "Node* head;" (now Node_temp<E>* head;)

public:
    // Constructor
    LinkedList_Temp() // This replaces "LinkedList()" (now LinkedList_Temp())
    {
        head = nullptr; // This replaces "head = nullptr;" (now head = nullptr;)
    }

    // Destructor
    ~LinkedList_Temp() // This replaces "~LinkedList()" (now ~LinkedList_Temp())
    {
        while (head != nullptr) // This replaces "while (head != nullptr)" (now while (head != nullptr))
        {
            Node_temp<E>* temp = head; // This replaces "Node* temp = head;" (now Node_temp<E>* temp = head;)
            head = head->next; // This replaces "head = head->next;" (now head = head->next;)
            delete temp; // This replaces "delete temp;" (now delete temp;)
        }
    }


    void addToList(string title, string artist, const E& e) // This replaces "void addToList(string name, int population, int year)" (now void addToList(string title, string artist, const E& e))
    {
        Node_temp<E>* newNode = new Node_temp<E>(title, artist, e); // This replaces "Node* newNode = new Node(name, population, year);" (now Node_temp<E>* newNode = new Node_temp<E>(title, artist, e);)

        // If empty OR should go at front
        if (head == nullptr || title < head->title) // This replaces "if (head == nullptr || name < head->name)" (now if (head == nullptr || title < head->title))
        {
            newNode->next = head; // This replaces "newNode->next = head;" (now newNode->next = head;)
            head = newNode; // This replaces "head = newNode;" (now head = newNode;)
            return; // This replaces "return;" (now return;)
        }

        Node_temp<E>* p1 = head; // This replaces "Node* p1 = head;" (now Node_temp<E>* p1 = head;)
        Node_temp<E>* p2 = head->next; // This replaces "Node* p2 = head->next;" (now Node_temp<E>* p2 = head->next;)

        while (p2 != nullptr && p2->title <= title) // This replaces "while (p2 != nullptr && p2->name <= name)" (now while (p2 != nullptr && p2->title <= title))
        {
            p1 = p2; // This replaces "p1 = p2;" (now p1 = p2;)
            p2 = p2->next; // This replaces "p2 = p2->next;" (now p2 = p2->next;)
        }

        p1->next = newNode; // This replaces "p1->next = newNode;" (now p1->next = newNode;)
        newNode->next = p2; // This replaces "newNode->next = p2;" (now newNode->next = p2;)
    }

    // Delete a song by title
    void deleteFromList(const string& title) // This replaces "void deleteFromList(string name)" (now void deleteFromList(const string& title))
    {
        if (head == nullptr) // This replaces "if (head == nullptr)" (now if (head == nullptr))
        {
            cout << "List is empty.\n"; // This replaces "cout << "List is empty.\n";" (now cout << "List is empty.\n";)
            return; // This replaces "return;" (now return;)
        }

        if (head->title == title) // This replaces "if (head->name == name)" (now if (head->title == title))
        {
            Node_temp<E>* temp = head; // This replaces "Node* temp = head;" (now Node_temp<E>* temp = head;)
            head = head->next; // This replaces "head = head->next;" (now head = head->next;)
            delete temp; // This replaces "delete temp;" (now delete temp;)
            return; // This replaces "return;" (now return;)
        }

        Node_temp<E>* p1 = head; // This replaces "Node* p1 = head;" (now Node_temp<E>* p1 = head;)
        Node_temp<E>* p2 = head->next; // This replaces "Node* p2 = head->next;" (now Node_temp<E>* p2 = head->next;)

        while (p2 != nullptr && p2->title != title) // This replaces "while (p2 != nullptr && p2->name != name)" (now while (p2 != nullptr && p2->title != title))
        {
            p1 = p2; // This replaces "p1 = p2;" (now p1 = p2;)
            p2 = p2->next; // This replaces "p2 = p2->next;" (now p2 = p2->next;)
        }

        if (p2 == nullptr) // This replaces "if (p2 == nullptr)" (now if (p2 == nullptr))
        {
            cout << "Song not found.\n"; // This replaces "cout << "Song not found.\n";" (now cout << "Song not found.\n";)
            return; // This replaces "return;" (now return;)
        }

        p1->next = p2->next; // This replaces "p1->next = p2->next;" (now p1->next = p2->next;)
        delete p2; // This replaces "delete p2;" (now delete p2;)
    }


    void display_alphabetical() // This replaces "void displayAlphabetical()" (now void display_alphabetical())
    {
        Node_temp<E>* temp = head; // This replaces "Node* temp = head;" (now Node_temp<E>* temp = head;)

        while (temp != nullptr) // This replaces "while (temp != nullptr)" (now while (temp != nullptr))
        {
            cout << temp->title << endl; // This replaces "cout << temp->name << endl;" (now cout << temp->title << endl;)
            temp = temp->next; // This replaces "temp = temp->next;" (now temp = temp->next;)
        }
    }

    void display_searched(const E& e) // This replaces "void displaySearched(int y)" (now void display_searched(const E& e))
    {
        Node_temp<E>* temp = head; // This replaces "Node* temp = head;" (now Node_temp<E>* temp = head;)
        bool found = false; // This replaces "bool found = false;" (now bool found = false;)

        while (temp != nullptr) // This replaces "while (temp != nullptr)" (now while (temp != nullptr))
        {
            if (temp->searched == e) // This replaces "if (temp->year == y)" (now if (temp->searched == e))
            {
                cout << temp->title << endl; // This replaces "cout << temp->name << endl;" (now cout << temp->title << endl;)
                found = true; // This replaces "found = true;" (now found = true;)
            }
            temp = temp->next; // This replaces "temp = temp->next;" (now temp = temp->next;)
        }

        if (!found) // This replaces "if (!found)" (now if (!found))
            cout << "No songs found for that town.\n"; // This replaces "cout << "No songs found for that year.\n";" (now cout << "No songs found for that town.\n";)
    }
};

int main()
{
    // Instantiate template with string (town)
    LinkedList_Temp<string> DB; // This replaces "LinkedList DB;" (now LinkedList_Temp<string> DB;)

    cout << "Enter songs in format('Title', 'Artist', 'Town'):\n"; // This replaces "Enter songs in format('Name', Population, Year):\n"; (now Enter songs in format('Title', 'Artist', 'Town'):\n;)

    while (true) // This replaces "while (true)" (now while (true))
    {
        string line; // This replaces "string line;" (now string line;)
        getline(cin, line); // This replaces "getline(cin, line);" (now getline(cin, line);)

        int q1 = line.find('\''); // This replaces "int q1 = line.find('\'');" (now int q1 = line.find('\'');)
        int q2 = line.find('\'', q1 + 1); // This replaces "int q2 = line.find('\'', q1 + 1);" (now int q2 = line.find('\'', q1 + 1);)
        string title = line.substr(q1 + 1, q2 - q1 - 1); // This replaces "string name = line.substr(q1 + 1, q2 - q1 - 1);" (now string title = line.substr(q1 + 1, q2 - q1 - 1);)

        // Stop if empty title
        if (title == "") // This replaces "if (name == "")" (now if (title == ""))
            break; // This replaces "break;" (now break;)
 
        int q3 = line.find('\'', q2 + 1); // This replaces "int q3 = line.find('\'', q2 + 1);" (now int q3 = line.find('\'', q2 + 1);)
        int q4 = line.find('\'', q3 + 1); // This replaces "int q4 = line.find('\'', q3 + 1);" (now int q4 = line.find('\'', q3 + 1);)
        string artist = line.substr(q3 + 1, q4 - q3 - 1); // This replaces "string populationStr = line.substr(q3 + 1, q4 - q3 - 1);" (now string artist = line.substr(q3 + 1, q4 - q3 - 1);)

        int q5 = line.find('\'', q4 + 1); // This replaces "int q5 = line.find('\'', q4 + 1);" (now int q5 = line.find('\'', q4 + 1);)
        int q6 = line.find('\'', q5 + 1); // This replaces "int q6 = line.find('\'', q5 + 1);" (now int q6 = line.find('\'', q5 + 1);)
        string town = line.substr(q5 + 1, q6 - q5 - 1); // This replaces "string yearStr = line.substr(q5 + 1, q6 - q5 - 1);" (now string town = line.substr(q5 + 1, q6 - q5 - 1);)

        DB.addToList(title, artist, town); // This replaces "DB.addToList(name, population, year);" (now DB.addToList(title, artist, town);)
    }

    // cout << "\nAll songs in alphabetical order:\n"; // This replaces "\nAll songs in alphabetical order:\n"; (now \nAll songs in alphabetical order:\n;)
    // DB.display_alphabetical(); // This replaces "DB.displayAlphabetical();" (now DB.display_alphabetical();)

    cout << "\nEnter town to search(Letter case sensitive):\n"; // This replaces "\nEnter year to search:\n"; (now \nEnter town to search:\n;)
    string townSearch; // This replaces "string yearSearch;" (now string townSearch;)
    getline(cin, townSearch); // This replaces "getline(cin, yearSearch);" (now getline(cin, townSearch);)

    cout << "\nSongs by artists based in " << townSearch << ":\n"; // This replaces "\nSongs from " << yearSearch << ":\n"; (now \nSongs by artists based in " << townSearch << ":\n";)
    DB.display_searched(townSearch); // This replaces "DB.displaySearched(yearSearch);" (now DB.display_searched(townSearch);)

    return 0;
}