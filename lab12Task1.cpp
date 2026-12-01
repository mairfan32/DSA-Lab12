#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct Node {
    int data, height;
    Node *left, *right;

    Node(int x) {
        data = x;
        height = 1;
        left = right = nullptr;
    }
};

int height(Node* n) {
    return n ? n->height : 0;
}

int bf(Node* n) {
    return height(n->left) - height(n->right);
}

void update(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

Node* rightRotate(Node* n) {
    Node* x = n->left;
    n->left = x->right;
    x->right = n;

    update(n);
    update(x);
    return x;
}

Node* leftRotate(Node* n) {
    Node* x = n->right;
    n->right = x->left;
    x->left = n;

    update(n);
    update(x);
    return x;
}

// Handle all four rotation cases
Node* balance(Node* n) {
    update(n);

    if (bf(n) > 1) {
        if (bf(n->left) < 0)
            n->left = leftRotate(n->left);

        return rightRotate(n);
    }

    if (bf(n) < -1) {
        if (bf(n->right) > 0)
            n->right = rightRotate(n->right);

        return leftRotate(n);
    }

    return n;
}

// Insert and balance
Node* insert(Node* n, int x) {
    if (!n)
        return new Node(x);

    if (x < n->data)
        n->left = insert(n->left, x);
    else
        n->right = insert(n->right, x);

    return balance(n);
}

// Delete and balance
Node* remove(Node* n, int x) {
    if (!n)
        return nullptr;

    if (x < n->data)
        n->left = remove(n->left, x);

    else if (x > n->data)
        n->right = remove(n->right, x);

    else {
        if (!n->left || !n->right) {
            Node* temp = n->left ? n->left : n->right;
            delete n;
            return temp;
        }

        Node* temp = n->right;

        while (temp->left)
            temp = temp->left;

        n->data = temp->data;
        n->right = remove(n->right, temp->data);
    }

    return balance(n);
}

// Print tree sideways
void print(Node* n, int space = 0) {
    if (!n)
        return;

    print(n->right, space + 4);
    cout << string(space, ' ') << n->data << endl;
    print(n->left, space + 4);
}

// Find K largest or smallest elements
void topK(Node* n, int k, bool largest, vector<int>& v) {
    if (!n || v.size() >= k)
        return;

    topK(largest ? n->right : n->left, k, largest, v);

    if (v.size() < k)
        v.push_back(n->data);

    topK(largest ? n->left : n->right, k, largest, v);
}

int main() {
    Node* root = nullptr;
    int n, x, k, choice;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> x;
        root = insert(root, x);

        cout << "Tree after insertion:\n";
        print(root);
    }

    cout << "Enter K: ";
    cin >> k;

    cout << "1. Maximum\n2. Minimum\n3. Maximum Sum\n";
    cin >> choice;

    vector<int> v;
    topK(root, k, choice != 2, v);

    long long sum = 0;

    cout << "Top K elements: ";
    for (int x : v) {
        cout << x << " ";
        sum += x;
    }

    if (choice == 3)
        cout << "\nSum: " << sum;

    for (int x : v) {
        root = remove(root, x);
        cout << "\nTree after deleting " << x << ":\n";
        print(root);
    }

    return 0;
}