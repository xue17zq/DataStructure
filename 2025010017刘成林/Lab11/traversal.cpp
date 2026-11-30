#include <iostream>
#include <queue>  /* 层次遍历使用，与课堂示例一致 */

#include "binNode.h"

using Node = BinNode<char>;

/* 学生完成：先序遍历（根 -> 左 -> 右），递归实现，访问即输出。 */
void preorder(Node* root) {
    if (root == nullptr) {
        return;              /* 空树是唯一递归出口 */
    }
    std::cout << root->data << ' ';  /* 先访问根 */
    preorder(root->lc);      /* 再遍历左子树 */
    preorder(root->rc);      /* 最后遍历右子树 */
}

/* 学生完成：中序遍历（左 -> 根 -> 右），递归实现，访问即输出。 */
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->lc);       /* 先遍历左子树 */
    std::cout << root->data << ' ';  /* 左子树完成后访问根 */
    inorder(root->rc);       /* 最后遍历右子树 */
}

/* 学生完成：后序遍历（左 -> 右 -> 根），递归实现，访问即输出。 */
void postorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    postorder(root->lc);     /* 先遍历左子树 */
    postorder(root->rc);     /* 再遍历右子树 */
    std::cout << root->data << ' ';  /* 两棵子树完成后才访问根 */
}

/* 学生完成：层次遍历，借助先进先出队列实现，访问即输出。 */
void levelOrder(Node* root) {
    if (root == nullptr) {
        return;              /* 空树直接返回 */
    }
    std::queue<Node*> Q;
    Q.push(root);            /* 根节点入队 */
    while (!Q.empty()) {
        Node* p = Q.front(); /* 取队头 */
        Q.pop();
        std::cout << p->data << ' ';  /* 出队即访问 */
        if (p->lc != nullptr) {
            Q.push(p->lc);   /* 先左孩子入队 */
        }
        if (p->rc != nullptr) {
            Q.push(p->rc);   /* 后右孩子入队 */
        }
    }
}

/* 教师提供：按“先左右子树、后根”的顺序释放整棵树，调用一次即可避免内存泄漏。 */
void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    destroyTree(root->lc);
    destroyTree(root->rc);
    delete root;
}

int main() {
    /* 第一步：逐个 new 出六个节点（默认构造已把 lc、rc 置空） */
    Node* A = new Node;
    Node* B = new Node;
    Node* C = new Node;
    Node* D = new Node;
    Node* E = new Node;
    Node* F = new Node;

    /* 第二步：给每个节点的 data 赋值 */
    A->data = 'A';
    B->data = 'B';
    C->data = 'C';
    D->data = 'D';
    E->data = 'E';
    F->data = 'F';

    /* 第三步：按树形图指定父子关系；C 只有右孩子 F */
    A->lc = B;
    A->rc = C;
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

    Node* root = A;  /* 根指针交给下方输出框架 */

    /* 以下输出框架由教师提供：四种遍历各占一行，先打印标签，再由遍历函数输出序列。 */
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
