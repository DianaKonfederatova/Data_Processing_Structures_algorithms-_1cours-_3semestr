#include <iostream>
#include <vector>
#include <algorithm>
#include <random>

using namespace std;

struct Vertex {
    int data;
    int weight;
    int height;
    Vertex* left;
    Vertex* right;
};

struct Node {
    int key;
    int weight;
};

Vertex* createNode(int key, int weight) {
    Vertex* v = new Vertex;
    v->data = key;
    v->weight = weight;
    v->height = 1;
    v->left = nullptr;
    v->right = nullptr;
    return v;
}

void insertBST(Vertex*& root, int key, int weight) {
    if (root == nullptr) { root = createNode(key, weight); return; }
    if (key < root->data) insertBST(root->left, key, weight);
    else                  insertBST(root->right, key, weight);
    int lh = root->left  ? root->left->height  : 0;
    int rh = root->right ? root->right->height : 0;
    root->height = (lh > rh ? lh : rh) + 1;
}

void buildA1(Vertex*& root, vector<Node>& nodes) {
    sort(nodes.begin(), nodes.end(), [](const Node& a, const Node& b) {
        return a.weight > b.weight;
    });
    for (int i = 0; i < (int)nodes.size(); i++)
        insertBST(root, nodes[i].key, nodes[i].weight);
}

void A2rec(Vertex*& root, vector<Node>& nodes, int L, int R) {
    if (L <= R) {
        int wes = 0;
        for (int i = L; i <= R; i++) wes += nodes[i].weight;
        int sum = 0, idx = L;
        for (int i = L; i <= R; i++) {
            if (sum < wes / 2.0 && sum + nodes[i].weight > wes / 2.0) { idx = i; break; }
            sum += nodes[i].weight;
        }
        insertBST(root, nodes[idx].key, nodes[idx].weight);
        A2rec(root, nodes, L, idx - 1);
        A2rec(root, nodes, idx + 1, R);
    }
}

void buildA2(Vertex*& root, vector<Node>& nodes) {
    sort(nodes.begin(), nodes.end(), [](const Node& a, const Node& b) {
        return a.key < b.key;
    });
    A2rec(root, nodes, 0, (int)nodes.size() - 1);
}

void inorder(Vertex* r, vector<int>& res) {
    if (!r) return;
    inorder(r->left, res);
    res.push_back(r->data);
    inorder(r->right, res);
}

int getSize(Vertex* r)    { return r ? 1 + getSize(r->left) + getSize(r->right) : 0; }
int getChecksum(Vertex* r){ return r ? r->data + getChecksum(r->left) + getChecksum(r->right) : 0; }
int getHeight(Vertex* r)  { return r ? r->height : 0; }

void getWH(Vertex* r, int d, int& sumWH, int& sumW) {
    if (!r) return;
    sumWH += r->weight * d; sumW += r->weight;
    getWH(r->left, d + 1, sumWH, sumW);
    getWH(r->right, d + 1, sumWH, sumW);
}

int main() {
    int m = 100;
    vector<int> keys, weights;
    for (int i = 1; i <= m; i++) { keys.push_back(i); weights.push_back(i); }
    mt19937 g(42);
    shuffle(keys.begin(), keys.end(), g);
    shuffle(weights.begin(), weights.end(), g);

    vector<Node> nodes;
    for (int i = 0; i < m; i++) nodes.push_back({keys[i], weights[i]});

    Vertex* rootA1 = nullptr; buildA1(rootA1, nodes);
    Vertex* rootA2 = nullptr; buildA2(rootA2, nodes);

    vector<int> in1, in2;
    inorder(rootA1, in1);
    inorder(rootA2, in2);
    
    cout << "Обход А1:\n";
    for (int x : in1) cout << x << " ";
    cout << "\n\nОбход А2:\n";
    for (int x : in2) cout << x << " ";
    cout << "\n\n";

    int sizeA1 = getSize(rootA1), sizeA2 = getSize(rootA2);
    int sumA1 = getChecksum(rootA1), sumA2 = getChecksum(rootA2);
    int hA1 = getHeight(rootA1), hA2 = getHeight(rootA2);
    int whA1 = 0, wA1 = 0; getWH(rootA1, 1, whA1, wA1);
    int whA2 = 0, wA2 = 0; getWH(rootA2, 1, whA2, wA2);

    cout << "n=" << m << "\n";
    cout << "\tРазмер\tКонтр.Сумма\tВысота\tСредн.высота\n";
    cout << "А1\t" << sizeA1 << "\t" << sumA1 << "\t\t" << hA1 << "\t" << (double)whA1 / wA1 << "\n";
    cout << "А2\t" << sizeA2 << "\t" << sumA2 << "\t\t" << hA2 << "\t" << (double)whA2 / wA2 << "\n";

    return 0;
}