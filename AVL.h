#ifndef AVL_H_INCLUDED
#define AVL_H_INCLUDED
#include "Estudiante.h"

struct Node{
    Estudiante* alumno;
    Node* left;
    Node* right;
    Node* parent;
    int height;

    Node(Estudiante* est){
        alumno = est;
        left = nullptr;
        right = nullptr;
        parent = nullptr;
        height = 0;
    }
};

extern Node* root;

int getHeight(Node* node);
void updateHeight(Node* node);
int getBalance(Node* node);

Node* leftRotate(Node* x);
Node* rightRotate(Node* y);

Node* insert(Node* node, Estudiante* est, Node* parent = nullptr);

void inorder(Node* node);
void printTree(Node* node, int space = 0, int height = 10);


#endif // AVL_H_INCLUDED
