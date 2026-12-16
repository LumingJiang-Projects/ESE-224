#include <iostream>
#include <string>
using namespace std;

// ================= NODE =================
struct Node {
    string manufacturer, type;
    int year;
    float price, miles;

    Node* firstChild;
    Node* nextSibling;

    Node(string m, int y, float p, float mi, string t) {
        manufacturer = m;
        year = y;
        price = p;
        miles = mi;
        type = t;
        firstChild = nextSibling = nullptr;
    }
};

// ================= TREE =================
class Tree {
private:
    Node* root;

    void preorder(Node* node, float V) {
        if (!node) return;

        if (node != root && node->price < V)
            printNode(node);

        preorder(node->firstChild, V);
        preorder(node->nextSibling, V);
    }

    void postorder(Node* node, int Y) {
        if (!node) return;

        postorder(node->firstChild, Y);

        if (node != root && node->year > Y)
            printNode(node);

        postorder(node->nextSibling, Y);
    }

    int count(Node* node) {
        if (!node) return 0;
        int c = (node != root ? 1 : 0);
        return c + count(node->firstChild) + count(node->nextSibling);
    }

    void printNode(Node* n) {
        cout << n->manufacturer << ", "
             << n->year << ", "
             << n->price << ", "
             << n->miles << ", "
             << n->type << endl;
    }

    void findRemove(Node* parent, Node* node,
                    string m, string t, float miles,
                    Node*& best, Node*& bestParent) {

        if (!node) return;

        if (node->manufacturer == m &&
            node->type == t &&
            node->miles <= miles) {

            if (!best || node->price < best->price) {
                best = node;
                bestParent = parent;
            }
        }

        findRemove(node, node->firstChild, m, t, miles, best, bestParent);
        findRemove(parent, node->nextSibling, m, t, miles, best, bestParent);
    }

public:
    Tree() {
        root = new Node("Root", 0, 0, 0, "");
    }

    void add(string m, int y, float p, float mi, string t) {
        Node* newNode = new Node(m, y, p, mi, t);

        if (!root->firstChild)
            root->firstChild = newNode;
        else {
            Node* temp = root->firstChild;
            while (temp->nextSibling)
                temp = temp->nextSibling;
            temp->nextSibling = newNode;
        }
    }

    void listPre(float V) {
        preorder(root, V);
    }

    void listPost(int Y) {
        postorder(root, Y);
    }

    void removeVehicle(string m, string t, float miles) {
        Node* best = nullptr;
        Node* bestParent = nullptr;

        findRemove(root, root->firstChild, m, t, miles, best, bestParent);

        if (best) {
            cout << "Removed vehicle:\n";
            printNode(best);

            if (bestParent->firstChild == best)
                bestParent->firstChild = best->nextSibling;
            else {
                Node* temp = bestParent->firstChild;
                while (temp->nextSibling != best)
                    temp = temp->nextSibling;
                temp->nextSibling = best->nextSibling;
            }

            delete best;
        }
    }

    void printTree() {
        cout << "Root\n";
        Node* temp = root->firstChild;
        while (temp) {
            printNode(temp);
            temp = temp->nextSibling;
        }
    }

    void inventoryCount() {
        cout << "Output: " << count(root) << endl;
    }
};

// ================= MAIN =================
int main() {
    Tree tree;

    // ✅ Initial Tree
    tree.add("Ford", 2008, 8000, 40000, "Sedan");
    tree.add("Chevy", 2010, 10000, 35000, "Truck");
    tree.add("Ford", 2013, 12000, 50000, "Truck");
    tree.add("BMW", 2020, 100000, 2000, "Electric");

    // PRINT INITIAL TREE
    cout << "Initial Tree\n";
    tree.printTree();

    char cmd;

    while (true) {
        cout << "\nEnter command (A, L, M, R, I, Q to quit): ";
        cin >> cmd;

        if (cmd == 'Q') break;

        // ================= A =================
        if (cmd == 'A') {
            cout << "Command A — Add a vehicle\n";
            cout << "Input: ";

            string m, t;
            int y;
            float p, mi;

            cin >> m >> y >> p >> mi >> t;

            tree.add(m, y, p, mi, t);

            cout << "Tree after A:\n";
            tree.printTree();
        }

        // ================= L =================
        else if (cmd == 'L') {
            cout << "Command L — List preorder, price < V\n";
            cout << "Input: ";

            float V;
            cin >> V;

            cout << "Output (preorder, price < " << V << "):\n";
            tree.listPre(V);
        }

        // ================= M =================
        else if (cmd == 'M') {
            cout << "Command M — List postorder, year > Y\n";
            cout << "Input: ";

            int Y;
            cin >> Y;

            cout << "Output (postorder, year > " << Y << "):\n";
            tree.listPost(Y);
        }

        // ================= R =================
        else if (cmd == 'R') {
            cout << "Command R — Remove cheapest matching vehicle\n";
            cout << "Input: ";

            string m, t;
            float mi;

            cin >> m >> t >> mi;

            tree.removeVehicle(m, t, mi);

            cout << "Tree after R:\n";
            tree.printTree();
        }

        // ================= I =================
        else if (cmd == 'I') {
            cout << "Command I — Inventory count\n";
            tree.inventoryCount();
        }
    }

    return 0;
}