#ifndef BINNODE_H
#define BINNODE_H

template <typename T>
struct BinNode {
    T data;
    BinNode<T>* lc;
    BinNode<T>* rc;

    BinNode() : data(T()), lc(nullptr), rc(nullptr) {
    }

    BinNode(const T& e) : data(e), lc(nullptr), rc(nullptr) {
    }
};

#endif
