#include <iostream>
#include <clocale> 
#include <algorithm>
#include <vector>
#include <random>

struct vertex {
    int data;
    int Bal;
    vertex* left;
    vertex* right;
};

std::vector<int> A;
bool decreased;
vertex* q;
bool found;

void add_AVL(int data, vertex*& p, bool& Rost) {
    if (p == nullptr) {
        p = new vertex;
        p->data = data;
        p->left = nullptr;
        p->right = nullptr;
        p->Bal = 0;
        Rost = true;
    }
    else if (p->data > data) {
        add_AVL(data, p->left, Rost);

        if (Rost == true) {
            if (p->Bal > 0) {
                p->Bal = 0;
                Rost = false;
            }
            else if (p->Bal == 0) {
                p->Bal = -1;
                Rost = true;
            }
            else {
                if (p->left->Bal < 0) {
                    vertex* q = p->left;
                    p->Bal = 0;
                    q->Bal = 0;
                    p->left = q->right;
                    q->right = p;
                    p = q;
                    Rost = false;
                }
                else {
                    vertex* q = p->left;
                    vertex* r = q->right;

                    if (r->Bal < 0) {
                        p->Bal = 1;
                    } else {
                        p->Bal = 0;
                    }

                    if (r->Bal > 0) {
                        q->Bal = -1;
                    } else {
                        q->Bal = 0;
                    }

                    r->Bal = 0;
                    q->right = r->left;
                    p->left = r->right;
                    r->left = q;
                    r->right = p;
                    p = r;

                    Rost = false;
                }
            }
        }
    }
    else if (p->data < data) {
        add_AVL(data, p->right, Rost);

        if (Rost == true) {
            if (p->Bal < 0) {
                p->Bal = 0;
                Rost = false;
            } else if (p->Bal == 0) {
                p->Bal = 1;
                Rost = true;
            } else {
                if (p->right->Bal > 0) {
                    vertex* g = p->right;
                    p->Bal = 0;
                    g->Bal = 0;
                    p->right = g->left;
                    g->left = p;
                    p = g;

                    Rost = false;
                } else {
                    vertex* q = p->right;
                    vertex* r = q->left;

                    if (r->Bal < 0) {
                        p->Bal = 1;
                    } else {
                        p->Bal = 0;
                    }

                    if (r->Bal > 0) {
                        q->Bal = -1;
                    } else {
                        q->Bal = 0;
                    }

                    r->Bal = 0;
                    q->left = r->right;
                    p->right = r->left;
                    r->right = q;
                    r->left = p;
                    p = r;

                    Rost = false;
                }
            }
        }
    }
}

void LL1(vertex*& p){
    vertex* q = p -> left;
    if(q -> Bal == 0){
        q -> Bal = 1;
        p -> Bal = -1;
        decreased = false;
    }else{
        q -> Bal = 0;
        p -> Bal = 0;
    }

    p -> left = q -> right;
    q -> right = p;
    p = q;
}

void RR1(vertex*& p) {
    vertex* q_node = p->right;
    if (q_node->Bal == 0) {
        q_node->Bal = -1;
        p->Bal = 1;
        decreased = false;
    } else {
        q_node->Bal = 0;
        p->Bal = 0;
    }
    p->right = q_node->left;
    q_node->left = p;
    p = q_node;
}

void LR(vertex*& p) {
    vertex* q_node = p->left;
    vertex* r = q_node->right;

    if (r->Bal < 0) {
        p->Bal = 1;
    } else {
        p->Bal = 0;
    }

    if (r->Bal > 0) {
        q_node->Bal = -1;
    } else {
        q_node->Bal = 0;
    }

    r->Bal = 0;
    q_node->right = r->left;
    p->left = r->right;
    r->left = q_node;
    r->right = p;
    p = r;
}

void RL(vertex*& p) {
    vertex* q_node = p->right;
    vertex* r = q_node->left;

    if (r->Bal < 0) {
        p->Bal = 1;
    } else {
        p->Bal = 0;
    }

    if (r->Bal > 0) {
        q_node->Bal = -1;
    } else {
        q_node->Bal = 0;
    }

    r->Bal = 0;
    q_node->left = r->right;
    p->right = r->left;
    r->right = q_node;
    r->left = p;
    p = r;
}

void BL(vertex*& p){
    if(p -> Bal == -1){
        p -> Bal = 0;
    }else if(p -> Bal == 0){
        p -> Bal = 1;
        decreased = false;
    }else if (p -> Bal == 1){
        if(p -> right -> Bal >= 0){
            RR1(p);
        }else{
            RL(p);
        }
    }
}

void BR(vertex*& p){
    if (p -> Bal == 1){
        p -> Bal = 0;
    }else if(p -> Bal == 0){
        p -> Bal = -1;
        decreased = false;
    }else if(p -> Bal == -1){
        if(p -> left -> Bal <= 0){
            LL1(p);
        }else{
            LR(p);
        }
    }
}

void del(vertex*& r) {
    if (r->right != nullptr) {
        del(r->right);
        if (decreased == true) BR(r);
    }
    else {
        q->data = r->data;
        q = r;
        r = r->left;
        decreased = true;
    }
}

void delete_node(int key, vertex*& p){
    if(p == nullptr){
        
    }else if(key < p->data){
        delete_node(key, p->left);
        if(decreased == true){
            BL(p);
        }
    }else if (key > p -> data){
        delete_node(key, p -> right);
        if (decreased == true){
            BR(p);
        }
    }else{
        found = true;
        q = p;
        if(p -> left == nullptr){
            p = q -> right;
            decreased = true;
        }else if(q -> right == nullptr){
            p = q -> left;
            decreased = true;
        }else{
            del(q -> left);
            if (decreased == true){
                BL(p);
            }
        }
        delete(q);
    }
}

void left_to_right(vertex* node) {
    if (node == nullptr) return;
    left_to_right(node->left);
    std::cout << node->data << " ";
    left_to_right(node->right);
}

int main(){
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int m = 100;

    for(int i = 1; i <= m; i++){
        A.push_back(i);
    }
    
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(A.begin(), A.end(), g);

    vertex* root = nullptr;

    for (int i = 0; i < m; i++) {
        bool Rost = false;
        add_AVL(A[i], root, Rost);
    }

    std::cout << "АВЛ-дерево:\n";

    std::cout << "Обход слева направо:\n";
    left_to_right(root); 
    std::cout << "\n\n";

    int deleted_count = 0;
    while (deleted_count < 10) {
        int x;
        std::cout << "Введите вершину для удаления: ";
        std::cin >> x;

        decreased = false;
        found = false; 
        delete_node(x, root);

        if (found == false) {
            std::cout << "Вершина " << x << " отсутствует в дереве\n\n";
        } else {
            std::cout << "После удаления " << x << ":\n";
            left_to_right(root);
            std::cout << "\n\n";
            deleted_count++;
        }
    }

    return 0;
}