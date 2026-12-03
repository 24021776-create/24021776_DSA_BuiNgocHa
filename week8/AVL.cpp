
#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    int height;
    Node *left, *right;
};

Node* taoNut(int x) {
    Node* p = new Node;
    p->data = x;
    p->height = 1;
    p->left = p->right = NULL;
    return p;
}

int chieuCao(Node* p) {
    if (p == NULL) return 0;
    return p->height;
}

int heSoCanBang(Node* p) {
    if (p == NULL) return 0;
    return chieuCao(p->left) - chieuCao(p->right);
}

Node* xoayPhai(Node* y) {
    Node* x = y->left;
    Node* T = x->right;

    x->right = y;
    y->left = T;

    y->height = 1 + max(chieuCao(y->left),
                        chieuCao(y->right));

    x->height = 1 + max(chieuCao(x->left),
                        chieuCao(x->right));

    return x;
}

Node* xoayTrai(Node* x) {
    Node* y = x->right;
    Node* T = y->left;

    y->left = x;
    x->right = T;

    x->height = 1 + max(chieuCao(x->left),
                        chieuCao(x->right));

    y->height = 1 + max(chieuCao(y->left),
                        chieuCao(y->right));

    return y;
}

Node* them(Node* root, int x) {

    // Buoc 1: Them nhu BST
    if (root == NULL)
        return taoNut(x);

    if (x < root->data)
        root->left = them(root->left, x);

    else if (x > root->data)
        root->right = them(root->right, x);

    else
        return root;

    // Buoc 2: Cap nhat chieu cao
    root->height = 1 + max(chieuCao(root->left),
                           chieuCao(root->right));

    // Buoc 3: Tinh he so can bang
    int bf = heSoCanBang(root);

    // Truong hop LL
    if (bf > 1 && x < root->left->data)
        return xoayPhai(root);

    // Truong hop RR
    if (bf < -1 && x > root->right->data)
        return xoayTrai(root);

    // Truong hop LR
    if (bf > 1 && x > root->left->data) {
        root->left = xoayTrai(root->left);
        return xoayPhai(root);
    }

    // Truong hop RL
    if (bf < -1 && x < root->right->data) {
        root->right = xoayPhai(root->right);
        return xoayTrai(root);
    }

    return root;
}

// Duyet cay theo thu tu giua
void inorder(Node* root) {
    if (root == NULL) return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;

    int n, x;
    cout << "Nhap so nut: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> x;
        root = them(root, x);
    }

    cout << "Cay AVL (Inorder): ";
    inorder(root);

    return 0;
}
