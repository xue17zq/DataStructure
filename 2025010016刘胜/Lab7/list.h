#ifndef LIST_H
#define LIST_H

/* ==========================================================================
 * 邓俊辉《数据结构（C++ 语言版）》第三章：列表 List
 *
 * 与 Lab6 的 C 版相比，结构性差别有五处：
 *   1. 单链表改成双向链表：结点多了 pred，删除不再需要"找前驱"；
 *   2. 一个头哨兵改成两个哨兵 header / trailer：
 *      空表是 header <--> trailer，任何有效结点都夹在两个哨兵之间；
 *   3. 自由函数 + 结构体指针参数  改成  类 + 成员函数（this 就是 C 版的 list）；
 *   4. 把 int 换成模板参数 T：同一个类支持 List<int>、List<double>；
 *   5. 拆成两个头文件：ListNode 与 List 各自独立。
 *
 * 空表的样子（也是本类的初始状态）：
 *
 *      header  <-->  trailer
 *
 * 装入 18、-1 之后：
 *
 *      header  <-->  [18]  <-->  [-1]  <-->  trailer
 * ========================================================================== */

#include <iostream>
#include "listNode.h"

typedef int Rank;               /* 秩：与课本一致，一个整数 */

template <typename T>
class List {
private:
    int _size;                  /* 有效元素个数，不含两个哨兵 */
    ListNode<T>* header;        /* 头哨兵：C 版的 head */
    ListNode<T>* trailer;       /* 尾哨兵：C 版没有 */

protected:
    void init();                /* 教师提供：建立两个哨兵，连成空表。对应 Lab6 的 listInit */
    int clear();                /* 删除所有有效结点，保留两个哨兵，返回删掉的个数 */

public:
    List() { init(); }          /* 教师提供：C 版的 listInit(&list) */
    ~List();                    /* 教师提供：C 版的 listDestroy(&list)，末尾的输出原样保留 */

    /* 只读接口，全部由教师提供 */
    Rank size() const { return _size; }
    bool empty() const { return _size == 0; }
    ListNode<T>* first() const { return header->succ; }
    ListNode<T>* last() const { return trailer->pred; }
    bool valid(ListNode<T>* p) const {
        return p != nullptr && p != header && p != trailer;
    }

    /* 插入：课本的名字。四个入口，最后都汇到同一个地方 */
    ListNode<T>* insertAsFirst(const T& e);   /* 教师提供：作为首元素插入 */
    ListNode<T>* insertAsLast(const T& e);    /* 教师提供：作为末元素插入 */
    ListNode<T>* insertA(ListNode<T>* p, const T& e);   /* 作为 p 的后继插入 */
    ListNode<T>* insertB(ListNode<T>* p, const T& e);   /* 作为 p 的前驱插入 */

    /* 删除 */
    T remove(ListNode<T>* p);   /* 删除结点 p，返回它保存的数据 */

    /* 查找与秩 */
    ListNode<T>* find(const T& e) const;        /* 按值查找，返回位置（不是秩） */
    ListNode<T>* operator[](Rank r) const;      /* 按秩定位，课本写法 L[r] */
    Rank rankOf(ListNode<T>* p) const;          /* 教师提供：位置折算成秩，查不到给 -1 */

    /* 下面三个课本没有，是为了让 Lab6 的 C 版能一行一行对上才补的 */
    bool insert(Rank r, const T& e);            /* 对应 listInsert */
    bool remove(Rank r, T& e);                  /* 对应 listRemove */
    bool get(Rank r, T& e) const;               /* 对应 listGet */

    void print() const;                         /* 教师提供：对应 listPrint */
    void printReverse() const;                  /* 反向遍历，只有双向链表做得到 */
};

/* --------------------------------------------------------------------------
 * 保护接口
 * -------------------------------------------------------------------------- */

/* 教师提供：建立空表。 */
template <typename T>
void List<T>::init() {
    header = new ListNode<T>();
    trailer = new ListNode<T>();
    header->succ = trailer;     /* 头哨兵的后继是尾哨兵 */
    trailer->pred = header;     /* 尾哨兵的前驱是头哨兵 */
    _size = 0;
}

/* 删除全部有效结点，保留两个哨兵。 */
template <typename T>
int List<T>::clear() {
    int oldSize = _size;
    while (_size > 0) {
        remove(header->succ);
    }
    return oldSize;
}

/* --------------------------------------------------------------------------
 * 构造与析构
 * -------------------------------------------------------------------------- */

/* 教师提供：析构函数。 */
template <typename T>
List<T>::~List() {
    int n = clear();
    delete header;
    delete trailer;
    std::cout << "(destructor: cleared " << n << " data nodes, freed 2 sentinels)\n";
}

/* --------------------------------------------------------------------------
 * 插入：四个入口，一条通路
 * -------------------------------------------------------------------------- */

/* 教师提供：作为首元素插入，插到「当前首结点」之前。 */
template <typename T>
ListNode<T>* List<T>::insertAsFirst(const T& e) {
    return insertB(first(), e);
}

/* 教师提供：作为末元素插入，插到尾哨兵之前。 */
template <typename T>
ListNode<T>* List<T>::insertAsLast(const T& e) {
    return insertB(trailer, e);
}

/* 作为 p 的后继插入。_size 由 List 维护，ListNode 只顾接链 */
template <typename T>
ListNode<T>* List<T>::insertA(ListNode<T>* p, const T& e) {
    _size++;
    return p->insertAsSucc(e);
}

/* 作为 p 的前驱插入。注意 p 允许是 trailer，也允许是首结点 */
template <typename T>
ListNode<T>* List<T>::insertB(ListNode<T>* p, const T& e) {
    _size++;
    return p->insertAsPred(e);
}

/* --------------------------------------------------------------------------
 * 删除
 * -------------------------------------------------------------------------- */

/* 删除结点 p，返回它保存的数据。p 一定是有效结点（不是两个哨兵）。 */
template <typename T>
T List<T>::remove(ListNode<T>* p) {
    T data = p->data;
    p->pred->succ = p->succ;
    p->succ->pred = p->pred;
    delete p;
    _size--;
    return data;
}

/* --------------------------------------------------------------------------
 * 查找与按秩访问
 * -------------------------------------------------------------------------- */

/* 按值查找，返回结点的"位置"（ListNode<T>*），不是秩。 */
template <typename T>
ListNode<T>* List<T>::find(const T& e) const {
    for (ListNode<T>* p = trailer->pred; p != header; p = p->pred) {
        if (p->data == e) {
            return p;
        }
    }
    return nullptr;
}

/* 按秩定位，返回秩为 r 的结点。 */
template <typename T>
ListNode<T>* List<T>::operator[](Rank r) const {
    if (r < 0 || r >= _size) {
        return nullptr;
    }
    ListNode<T>* p = header->succ;
    while (r-- > 0) {
        p = p->succ;
    }
    return p;
}

/* 教师提供：位置折算成秩。查不到（含 nullptr）给 -1 */
template <typename T>
Rank List<T>::rankOf(ListNode<T>* p) const {
    if (!valid(p)) {
        return -1;
    }
    Rank r = 0;
    for (ListNode<T>* q = first(); q != p; q = q->succ) {
        r++;
    }
    return r;
}

/* --------------------------------------------------------------------------
 * 为与 Lab6 的 C 版逐条对照而补的三个接口
 * -------------------------------------------------------------------------- */

/* 对应 C 版 listInsert，在秩 r 处插入，合法范围 0 <= r <= size。 */
template <typename T>
bool List<T>::insert(Rank r, const T& e) {
    if (r < 0 || r > _size) {
        return false;
    }
    ListNode<T>* p = (r == _size) ? trailer : (*this)[r];
    insertB(p, e);
    return true;
}

/* 对应 C 版 listRemove，删除秩 r 处的结点，数据经引用参数 e 带回。 */
template <typename T>
bool List<T>::remove(Rank r, T& e) {
    if (r < 0 || r >= _size) {
        return false;
    }
    ListNode<T>* p = (*this)[r];
    e = remove(p);
    return true;
}

/* 对应 C 版 listGet，按秩读取，失败时不修改 e */
template <typename T>
bool List<T>::get(Rank r, T& e) const {
    if (r < 0 || r >= _size) {
        return false;
    }
    e = (*this)[r]->data;
    return true;
}

/* --------------------------------------------------------------------------
 * 输出
 * -------------------------------------------------------------------------- */

/* 教师提供：遍历链表的标准写法，从首结点出发，遇到尾哨兵就停 */
template <typename T>
void List<T>::print() const {
    std::cout << "[size = " << _size << "] ";
    for (ListNode<T>* p = header->succ; p != trailer; p = p->succ) {
        std::cout << p->data << ' ';
    }
    std::cout << '\n';
}

/* 反向遍历。 */
template <typename T>
void List<T>::printReverse() const {
    std::cout << "[size = " << _size << "] reverse: ";
    for (ListNode<T>* p = trailer->pred; p != header; p = p->pred) {
        std::cout << p->data << ' ';
    }
    std::cout << '\n';
}

#endif
