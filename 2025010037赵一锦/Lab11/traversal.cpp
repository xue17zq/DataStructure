#include <iostream>
#include <queue>

#include "binNode.h"

using Node = BinNode<char>;

void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    std::cout << root->data << ' ';
    preorder(root->lc);
    preorder(root->rc);
}

void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->lc);
    std::cout << root->data << ' ';
    inorder(root->rc);
}

void postorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    postorder(root->lc);
    postorder(root->rc);
    std::cout << root->data << ' ';
}

void levelOrder(Node* root) {
    if (root == nullptr) {
        return;
    }
    std::queue<Node*> Q;
    Q.push(root);
    while (!Q.empty()) {
        Node* p = Q.front();
        Q.pop();
        std::cout << p->data << ' ';
        if (p->lc != nullptr) {
            Q.push(p->lc);
        }
        if (p->rc != nullptr) {
            Q.push(p->rc);
        }
    }
}

void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    destroyTree(root->lc);
    destroyTree(root->rc);
    delete root;
}

int main() {
    Node* root = new Node;
    Node* B = new Node;
    Node* C = new Node;
    Node* D = new Node;
    Node* E = new Node;
    Node* F = new Node;

    root->data = 'A';
    B->data = 'B';
    C->data = 'C';
    D->data = 'D';
    E->data = 'E';
    F->data = 'F';

    root->lc = B;
    root->rc = C;
    B->lc = D;
    B->rc = E;
    C->lc = nullptr;
    C->rc = F;
    D->lc = nullptr;
    D->rc = nullptr;
    E->lc = nullptr;
    E->rc = nullptr;
    F->lc = nullptr;
    F->rc = nullptr;

    std::cout << "先序遍历（根-左-右）：";
    preorder(root);
    std::cout << '\n';

    std::cout << "中序遍历（左-根-右）：";
    inorder(root);
    std::cout << '\n';

    std::cout << "后序遍历（左-右-根）：";
    postorder(root);
    std::cout << '\n';

    std::cout << "层次遍历（从上到下、从左到右）：";
    levelOrder(root);
    std::cout << '\n';

    destroyTree(root);
    return 0;
}
