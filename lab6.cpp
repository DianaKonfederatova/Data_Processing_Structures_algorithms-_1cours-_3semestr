#include <iostream>
#include <algorithm>
#include <vector>
#include <random>

struct vertex{
    int data;
    int Bal;
    vertex* left;
    vertex* right;
    vertex(): data(0), Bal(0), left(nullptr), right(nullptr) {}
};

std::vector<int> A;

int VR = 1;
int HR = 1;

vertex* B2INSERT(int data, vertex* &p){
    if(p == nullptr){
        p = new vertex();
        p -> data = data;
        p -> left = nullptr;
        p -> right = nullptr;
        p -> Bal = 0;
        VR = 1;
        HR = 1;
    }else if(p -> data > data){
    B2INSERT(data,p->left);
        if(VR == 1){
            if(p -> Bal == 0){
                vertex* q = p->left;
                p->left=q->right;
                q->right = p;
                p = q;
                q -> Bal = 1;
                VR = 0;
                HR = 1;
            }else{
                p -> Bal = 0;
                VR = 1;
                HR = 0;
            }
        }else{
            HR = 0;
        }

    }else if (p -> data < data){
    B2INSERT(data, p->right);
        if(VR == 1){
            p -> Bal = 1;
            HR = 1;
            VR = 0;
        }else if(HR == 1){
            if(p -> Bal == 1){
                vertex* q = p -> right;
                p -> Bal = 0;
                q -> Bal = 0;
                p -> right = q -> left;
                q -> left = p;
                p = q;
                VR = 1;
                HR = 0;
            }else{
                HR = 0;
            }
        }
    }
    return p;
}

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

void left_to_right(vertex* node) {
    if (node == nullptr) return;
    left_to_right(node->left);
    std::cout << node->data << " ";
    left_to_right(node->right);
}

int size_tree(vertex* node) {
    if (node == nullptr) return 0;
    return 1 + size_tree(node->left) + size_tree(node->right);
}

int height(vertex* node) {
    if (node == nullptr) return 0;
    return 1 + std::max(height(node->left), height(node->right));
}

int control_sum(vertex* node) {
    if (node == nullptr) return 0;
    return node->data + control_sum(node->left) + control_sum(node->right);
}

int sum_of_path_lengths(vertex* node, int level = 1) {
    if (node == nullptr) return 0;
    return level + sum_of_path_lengths(node->left, level + 1)
               + sum_of_path_lengths(node->right, level + 1);
}

float height_middle(int size, int sum_path) {
    if (size == 0) return 0.0f;
    return float(sum_path) / size;
}

int main(){
    int m = 100;

    for(int i = 1; i <= m; i++){
        A.push_back(i);
    }
    
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(A.begin(), A.end(), g);

    vertex* root_dbd = nullptr;

    for(int i = 0; i < m; i++){
        VR = 1;
        HR = 1;
        root_dbd = B2INSERT(A[i], root_dbd);
    }

    std::cout << "Двоичное Б-дерево:\n";

    std::cout << "Обход слева направо:\n";
    left_to_right(root_dbd);
    std::cout << "\n\n";

    int size_dbd = size_tree(root_dbd);
    int ctrl_sum_dbd = control_sum(root_dbd);
    int height_dbd = height(root_dbd);
    int sum_path_dbd = sum_of_path_lengths(root_dbd);
    float avg_height_dbd = height_middle(size_dbd, sum_path_dbd);

    std::cout << "АВЛ-дерево:\n";
    vertex* root_avl = nullptr;

    for (int i = 0; i < m; i++) {
        bool Rost = false;
        add_AVL(A[i], root_avl, Rost);
    }

    std::cout << "Обход слева направо:\n";
    left_to_right(root_avl); 
    std::cout << "\n\n";

    int size_avl = size_tree(root_avl);
    int ctrl_sum_avl = control_sum(root_avl);
    int height_avl = height(root_avl);
    int sum_path_avl = sum_of_path_lengths(root_avl);
    float avg_height_avl = height_middle(size_avl, sum_path_avl);

    std::cout << "n=" << m << "\n";
    std::cout << "\tРазмер\tКонтр.Сумма\tВысота\tСредн.высота\n";
    std::cout << "АВЛ\t" << size_avl << "\t" << ctrl_sum_avl << "\t\t" << height_avl << "\t" << avg_height_avl << "\n";
    std::cout << "ДБД\t" << size_dbd << "\t" << ctrl_sum_dbd << "\t\t" << height_dbd << "\t" << avg_height_dbd << "\n";

    return 0;

}