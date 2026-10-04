#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <iomanip>


struct vertex{
    int data;
    vertex *left;
    vertex *right;
    vertex(int value): data(value), left(nullptr), right(nullptr) {}
};

void clear(vertex* node) {
    if (node == nullptr) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

void add_vertex_double_indirectness(int D, vertex** p){

    while(*p != nullptr){
        if(D < (*p)-> data){
            p = &((*p)->left);
        }else if (D > (*p)-> data){
            p = &((*p)->right);
        }else{
            return;
        }
        
    }

    if(*p == NULL){
        *p = new vertex(D);
        (*p)->data = D;
        (*p)->left = nullptr;
        (*p)->right = nullptr;
        
    }
};

void add_vertex_recursion(int D, vertex*& p){
    if(p == nullptr){
        p = new vertex(D);
        p->data = D;
        p->left = nullptr;
        p->right = nullptr;
    }else if (D < p->data){
        add_vertex_recursion(D, p->left);
    }else if (D > p->data){
        add_vertex_recursion(D, p->right);
    }else{
        return;
    }
  
}

void left_to_right(vertex* node) {
    if (node == nullptr) return;
    left_to_right(node->left);
    std::cout << node->data << " ";
    left_to_right(node->right);
}

void top_down(vertex* node){

    if(node == nullptr){
        return;
    }

    std::cout << node -> data << " ";
    top_down(node -> left);
    top_down(node -> right);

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
    std::vector<int> A;
    
    for (int i = 1; i <= 100; i++){
        A.push_back(i);
    }

    std::shuffle(A.begin(), A.end(), std::mt19937(std::random_device{}()));

    vertex* root = nullptr;

    for(int j = 0; j < 100; j++){
        int number = A[j];
        add_vertex_double_indirectness(number, &root);
    }

    std::cout <<"\nДВОЙНАЯ КОСВЕННОСТЬ СДП\n";
    std::cout << "Обход сверху вниз:\n";
    top_down(root);
    std::cout << "\n";

    std::cout << "Обход дерева слева направо:\n";
    left_to_right(root);
    std::cout << "\n\n";

    int s1 = size_tree(root);
    int c1 = control_sum(root);
    int h1 = height(root);
    int p1 = sum_of_path_lengths(root);
    float a1 = height_middle(s1, p1);
    clear(root);

    root = nullptr;

    for(int j = 0; j < 100; j++){
        int number = A[j];
        add_vertex_recursion(number, root);
    }


    std::cout <<"\nРЕКУРСИЯ СДП\n";
    std::cout << "Обход сверху вниз:\n";
    top_down(root);
    std::cout << "\n";

    std::cout << "Обход дерева слева направо:\n";
    left_to_right(root);
    std::cout << "\n\n";

    int s2 = size_tree(root);
    int c2 = control_sum(root);
    int h2 = height(root);
    int p2 = sum_of_path_lengths(root);
    float a2 = height_middle(s2, p2);

    clear(root);

    std::cout << "\n\n";
    
    std::cout << "n=100\t\tРазмер\t\tКонтр. сумма\tВысота\t\tСредн.высота\n";
    std::cout << "--------------------------------------------------------------------------------\n";

    
    std::cout << "ИСДП\t\t" << "100\t\t" << "5050\t\t" << "7\t\t" << "5.80\t\t" <<"\n";

    // двойная косвенность
    std::cout << "СДП1\t\t" << s1 << "\t\t" << c1 << "\t\t" << h1 << "\t\t" 
              << std::fixed << std::setprecision(2) << a1 << "\n";

    // рекурсия
    std::cout << "СДП2\t\t" << s2 << "\t\t" << c2 << "\t\t" << h2 << "\t\t" 
              << std::fixed << std::setprecision(2) << a2 << "\n";



    return 0;
}