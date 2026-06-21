#include <iostream>
using namespace std;

class BTreeNode {
public:
    int *keys, t, n;
    BTreeNode **C;
    bool leaf;

    BTreeNode(int t, bool leaf) : t(t), leaf(leaf) {
        keys = new int[2 * t - 1];
        C = new BTreeNode *[2 * t];
        n = 0;
    }

    void insertNonFull(int k) {
        int i = n - 1;
        if (leaf) {
            while (i >= 0 && keys[i] > k) { 
                keys[i + 1] = keys[i]; 
                i--; 
            }
            keys[i + 1] = k; n++;
        } else {
            while (i >= 0 && keys[i] > k) i--;
            if (C[i + 1]->n == 2 * t - 1) {
                splitChild(i + 1, C[i + 1]);
                if (keys[i + 1] < k) i++;
            }
            C[i + 1]->insertNonFull(k);
        }
    }

    void splitChild(int i, BTreeNode *y) {
        BTreeNode *z = new BTreeNode(y->t, y->leaf);
        z->n = t - 1;

        for (int j = 0; j < t - 1; j++) 
            z->keys[j] = y->keys[j + t];

        if (!y->leaf) 
            for (int j = 0; j < t; j++) 
                z->C[j] = y->C[j + t];

        y->n = t - 1;

        for (int j = n; j >= i + 1; j--) 
            C[j + 1] = C[j];

        C[i + 1] = z;

        for (int j = n - 1; j >= i; j--) 
            keys[j + 1] = keys[j];

        keys[i] = y->keys[t - 1]; n++;
    }
};

class BTree {
public:
    BTreeNode *root;
    int t;
    BTree(int t) : root(nullptr), t(t) {}
    void insert(int k) {
        if (!root) { 
            root = new BTreeNode(t, true); 
            root->keys[0] = k; 
            root->n = 1;
        }
        else {
            if (root->n == 2 * t - 1) {
                BTreeNode *s = new BTreeNode(t, false);
                s->C[0] = root;
                s->splitChild(0, root);
                int i = 0; if (s->keys[0] < k) i++;
                s->C[i]->insertNonFull(k);
                root = s;
            } 
            else 
                root->insertNonFull(k);
        }
    }
    void traverse(BTreeNode* r) {
        int i;
        for (i = 0; i < r->n; i++) {
            if (!r->leaf) traverse(r->C[i]);
            cout << " " << r->keys[i];
        }
        if (!r->leaf) traverse(r->C[i]);
    }
};

int main() {
    BTree t(3); 
    int arr[] = {10, 20, 5, 6, 12, 30, 7, 17};
    for(int x : arr) t.insert(x);
    
    cout << "B-Tree Traversal: ";
    t.traverse(t.root);
    cout << endl;
    return 0;
}