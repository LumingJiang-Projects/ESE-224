#include <iostream>
using namespace std;

class NodeList {
private:
    struct Node {
        int data;
        Node* next;
        Node* prev;

        Node(int d = 0) : data(d), next(nullptr), prev(nullptr) {}
    };

    Node* header;
    Node* trailer;
    int n;

public:
    class Iterator {
    private:
        Node* v;

    public:
        Iterator(Node* u = nullptr) { v = u; }

        int& operator*() { return v->data; }

        bool operator==(const Iterator& p) const { return v == p.v; }

        bool operator!=(const Iterator& p) const { return v != p.v; }

        Iterator& operator++() {
            v = v->next;
            return *this;
        }

        Iterator& operator--() {
            v = v->prev;
            return *this;
        }

        friend class NodeList;
    };

    NodeList() {
        header = new Node();
        trailer = new Node();
        header->next = trailer;
        trailer->prev = header;
        n = 0;
    }

    int size() const { return n; }

    bool empty() const { return n == 0; }

    Iterator begin() const { return Iterator(header->next); }

    Iterator end() const { return Iterator(trailer); }

    void insert(const Iterator& p, int value) {
        Node* w = p.v;
        Node* u = w->prev;
        Node* newNode = new Node(value);

        newNode->next = w;
        newNode->prev = u;
        u->next = newNode;
        w->prev = newNode;

        n++;
    }

    void erase(const Iterator& p) {
        Node* v = p.v;
        Node* u = v->prev;
        Node* w = v->next;

        u->next = w;
        w->prev = u;

        delete v;
        n--;
    }

    void InsertFront(int value) {
        insert(begin(), value);
    }

    void InsertBack(int value) {
        insert(end(), value);
    }

    void eraseFront() {
        if (!empty()) erase(begin());
    }

    void eraseBack() {
        if (!empty()) {
            Iterator temp = end();
            --temp;
            erase(temp);
        }
    }

    void display() {
        for (Iterator it = begin(); it != end(); ++it)
            cout << *it << " ";
        cout << endl;
    }
};

int main() {
    NodeList list;

    // Input
    cout << "Enter input sequence: ";
    for (int i = 0; i < 10; i++) {
        int x;
        cin >> x;
        list.InsertBack(x);
    }

    // Iterator test
    NodeList::Iterator it = list.begin();

    cout << "\nOperation Sequence: Iterator = begin(), ++Iterator, *Iterator, --Iterator, *Iterator\n";
    ++it;
    cout << "Output: ";
    cout << *it << " ";
    --it;
    cout << *it << endl;

    cout << "\nOperation: Iterator == end()\n";
    cout << "Output: " << (it == list.end() ? "True" : "False") << endl;

    cout << "\nOperation: Iterator != begin()\n";
    cout << "Output: " << (it != list.begin() ? "True" : "False") << endl;

    // Initial list
    cout << "\nInitial list (after inserting 0..9):\n";
    list.display();

    // InsertFront
    list.InsertFront(99);
    cout << "After InsertFront(99):\n";
    list.display();

    // InsertBack
    list.InsertBack(100);
    cout << "After InsertBack(100):\n";
    list.display();

    // eraseFront
    list.eraseFront();
    cout << "After eraseFront():\n";
    list.display();

    // eraseBack
    list.eraseBack();
    cout << "After eraseBack():\n";
    list.display();

    // erase at position 4
    NodeList::Iterator pos = list.begin();
    for (int i = 0; i < 4; i++) ++pos;

    list.erase(pos);
    cout << "After erase(Iterator at position 4):\n";
    list.display();

    cout << "size() after erase: " << list.size() << endl;
    cout << "empty() on non-empty list: "
         << (list.empty() ? "True" : "False") << endl;

    // remove all
    while (!list.empty()) {
        list.eraseFront();
    }

    cout << "\nAfter erasing all elements one by one:\n";
    cout << "size(): " << list.size() << endl;
    cout << "empty(): " << (list.empty() ? "True" : "False") << endl;

    return 0;
}