#include <iostream>
#include <fstream>
using namespace std;
struct Tnode {
    int value, frequency;
    Tnode* Lchild, * Rchild, * Parent, * Sibling;
};
Tnode* root = nullptr;
Tnode* newNode(int val, Tnode* par) {
    Tnode* n = new Tnode;
    n->value = val;
    n->frequency = 1;
    n->Lchild = n->Rchild = n->Sibling = nullptr;
    n->Parent = par;
    return n;
}
void fixSibling(Tnode* p) {
    if (!p) return;
    if (p->Lchild && p->Rchild) {
        p->Lchild->Sibling = p->Rchild;
        p->Rchild->Sibling = p->Lchild;
    }
    else {
        if (p->Lchild) p->Lchild->Sibling = nullptr;
        if (p->Rchild) p->Rchild->Sibling = nullptr;
    }
}
void insert(int val) {
    if (!root) { root = newNode(val, nullptr); return; }
    Tnode* cur = root;
    while (true) {
        if (val == cur->value) { cur->frequency++; return; }
        if (val < cur->value) {
            if (!cur->Lchild) { cur->Lchild = newNode(val, cur); fixSibling(cur); return; }
            cur = cur->Lchild;
        }
        else {
            if (!cur->Rchild) { cur->Rchild = newNode(val, cur); fixSibling(cur); return; }
            cur = cur->Rchild;
        }
    }
}
void readFile() {
    ifstream f("C:\\Users\\EBDA3\\Desktop\\numbers.txt");
    if (!f) { cout << "Error opening file\n"; return; }
    int v;
    while (f >> v) insert(v);
    cout << "Done.\n";
}
void inOrder(Tnode* n) {
    if (!n) return;
    inOrder(n->Lchild);
    cout << n->value << "(x" << n->frequency << ") ";
    inOrder(n->Rchild);
}
Tnode* minNode(Tnode* n) { while (n->Lchild) n = n->Lchild; return n; }
Tnode* maxNode(Tnode* n) { while (n->Rchild) n = n->Rchild; return n; }
Tnode* search(int val) {
    Tnode* cur = root;
    while (cur) {
        if (val == cur->value) return cur;
        cur = (val < cur->value) ? cur->Lchild : cur->Rchild;
    }
    return nullptr;
}
void deleteNode(Tnode* z) {
    if (!z) return;
    if (z->Lchild && z->Rchild) {
        Tnode* succ = minNode(z->Rchild);
        z->value = succ->value;
        z->frequency = succ->frequency;
        deleteNode(succ);
        return;
    }
    Tnode* child = z->Lchild ? z->Lchild : z->Rchild;
    if (!z->Parent) root = child;
    else if (z == z->Parent->Lchild) z->Parent->Lchild = child;
    else z->Parent->Rchild = child;
    if (child) child->Parent = z->Parent;
    fixSibling(z->Parent);
    delete z;
}
void deleteMax() {
    if (!root) { cout << "Tree is empty\n"; return; }
    Tnode* m = maxNode(root);
    cout << "Deleted max: " << m->value << "\n";
    deleteNode(m);
}
void deleteRoot() {
    if (!root) { cout << "Tree is empty\n"; return; }
    cout << "Deleted root: " << root->value << "\n";
    deleteNode(root);
}
void deleteParentOf(int val) {
    Tnode* n = search(val);
    if (!n) { cout << "Not found\n"; return; }
    if (!n->Parent) { cout << "Node is root, no parent\n"; return; }
    cout << "Deleted parent: " << n->Parent->value << "\n";
    deleteNode(n->Parent);
}
void showParentSibling(int val) {
    Tnode* n = search(val);
    if (!n) { cout << "Not found\n"; return; }
    if (n->Parent)  cout << "Parent:  " << n->Parent->value << "\n";
    else            cout << "Parent:  none\n";
    if (n->Sibling) cout << "Sibling: " << n->Sibling->value << "\n";
    else            cout << "Sibling: none\n";
}
void countVisits(int val) {
    Tnode* cur = root;
    int cnt = 0;
    while (cur) {
        cnt++;
        if (val == cur->value) { cout << "Found after " << cnt << " visits\n"; return; }
        cur = (val < cur->value) ? cur->Lchild : cur->Rchild;
    }
    cout << "Not found, visited " << cnt << " nodes\n";
}
void successor(int val) {
    Tnode* n = search(val);
    if (!n) { cout << "Not found\n"; return; }
    Tnode* s = nullptr;
    if (n->Rchild) { s = minNode(n->Rchild); }
    else {
        Tnode* p = n->Parent;
        while (p && n == p->Rchild) { n = p; p = p->Parent; }
        s = p;
    }
    if (s) cout << "Successor: " << s->value << "\n";
    else   cout << "Successor: none\n";
}
void predecessor(int val) {
    Tnode* n = search(val);
    if (!n) { cout << "Not found\n"; return; }
    Tnode* s = nullptr;
    if (n->Lchild) { s = maxNode(n->Lchild); }
    else {
        Tnode* p = n->Parent;
        while (p && n == p->Lchild) { n = p; p = p->Parent; }
        s = p;
    }
    if (s) cout << "Predecessor: " << s->value << "\n";
    else   cout << "Predecessor: none\n";
}
int arr[1000], arrSize = 0;
void fillDesc(Tnode* n) {
    if (!n) return;
    fillDesc(n->Rchild);
    arr[arrSize++] = n->value;
    fillDesc(n->Lchild);
}
void storeDescending() {
    arrSize = 0;
    fillDesc(root);
    for (int i = 0; i < arrSize; i++) cout << arr[i] << " ";
    cout << "\n";
}
int main() {
    int ch, v;
    string fname;
    do {
        cout << "\n1.Read file  \n2.Print  \n3.Delete max  \n4.Delete root  \n5.Delete parent\n"
            << "6.Parent and Sibling  \n7.Count visits  \n8.Successor  \n9.Predecessor  10.Desc array\n"
            << "0.Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) readFile();
        else if (ch == 2) { inOrder(root); cout << "\n"; }
        else if (ch == 3) deleteMax();
        else if (ch == 4) deleteRoot();
        else if (ch == 5) { cout << "Value: "; cin >> v; deleteParentOf(v); }
        else if (ch == 6) { cout << "Value: "; cin >> v; showParentSibling(v); }
        else if (ch == 7) { cout << "Value: "; cin >> v; countVisits(v); }
        else if (ch == 8) { cout << "Value: "; cin >> v; successor(v); }
        else if (ch == 9) { cout << "Value: "; cin >> v; predecessor(v); }
        else if (ch == 10) storeDescending();
    } while (ch != 0);
    return 0;
}
