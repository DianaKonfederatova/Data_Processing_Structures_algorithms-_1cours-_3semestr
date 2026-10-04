#include <iostream>
#include <vector>
#include <algorithm>
#include <random>


struct vertex{
    int data;
    vertex *left;
    vertex *right;
    vertex(int value): data(value), left(nullptr), right(nullptr) {}
};

std::vector<int> A;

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

int main(){
    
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

    clear(root);

    return 0;
}