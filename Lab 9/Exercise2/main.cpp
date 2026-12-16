#include <iostream>
#include <string>
using namespace std;

struct Node {
    string label;   // Room name OR "Vertical"/"Horizontal"
    int width;
    int height;
    Node* left;
    Node* right;

    // Constructor for leaf (room)
    Node(string name, int w, int h) {
        label = name;
        width = w;
        height = h;
        left = right = nullptr;
    }

    // Constructor for cut
    Node(string cutType, Node* l, Node* r) {
        label = cutType;
        left = l;
        right = r;
        width = 0;
        height = 0;
    }
};

// Postorder traversal to compute dimensions
void compute(Node* root) {
    if (!root) return;

    // First compute children
    compute(root->left);
    compute(root->right);

    // If it's a cut node
    if (root->label == "Vertical") {
        root->width = root->left->width + root->right->width;
        root->height = max(root->left->height, root->right->height);
    }
    else if (root->label == "Horizontal") {
        root->width = max(root->left->width, root->right->width);
        root->height = root->left->height + root->right->height;
    }

    // Print result (postorder)
    cout << "Node: " << root->label
         << " Width: " << root->width
         << " Height: " << root->height << endl;
}

int main() {
    // Leaf nodes (rooms)
    Node* A = new Node("A", 8, 20);
    Node* B = new Node("B", 22, 5);
    Node* C = new Node("C", 15, 15);
    Node* D = new Node("D", 7, 15);
    Node* E = new Node("E", 10, 5);
    Node* F = new Node("F", 20, 5);

   

    Node* V1 = new Node("Vertical", C, D);
    Node* H1 = new Node("Horizontal", V1, B);
    Node* V2 = new Node("Vertical", A, H1);

    Node* V3 = new Node("Vertical", E, F);

    Node* root = new Node("Horizontal", V2, V3);

    // Compute and print
    compute(root);

    return 0;
}