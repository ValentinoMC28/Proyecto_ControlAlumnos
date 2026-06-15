#include "AVL.h"
#include <iostream>

using namespace std;

Node* root = nullptr;

int getHeight(Node* node){
    if (node != nullptr){
        return node->height;
    }else{
        return 0;
    }
}

void updateHeight(Node* node){
    if(node){
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);
        //este ternario dice, si la altura de la izquierda es mayor que el de la derecha la altura oficial sera la primera + 1 (para contar la raiz), si no al reves
        node->height = (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
    }
}

int getBalance(Node* node){
    if(node != nullptr){
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);
        return leftHeight - rightHeight;
    }else{
        return 0;
    }
}

Node* leftRotate(Node* x){
    Node* y = x->right;
    x->right = y->left;

    if(y->left != nullptr){
        y->left->parent = x;
    }

    y->parent = x->parent;

    if(x->parent == nullptr){
        root = y;
    }
    else if(x == x->parent->left){
        x->parent->left = y;
    }
    else{
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;

    updateHeight(x);
    updateHeight(y);

    return y;
}

Node* rightRotate(Node* y){
    Node* x = y->left;
    y->left = x->right;

    if(x->right != nullptr){
        x->right->parent = y;
    }

    x->parent = y->parent;

    if(y->parent == nullptr){
        root = x;
    }
    else if(y == y->parent->right){
        y->parent->right = x;
    }else{
        y->parent->left = x;
    }

    x->right = y;
    y->parent = x;

    updateHeight(y);
    updateHeight(x);

    return x;
}

Node* insert(Node* node, Estudiante* est, Node* parent){
    if(!node){
        Node* newNode = new Node(est);
        newNode->parent = parent;
        return newNode;
    }
    //primero compara apellidos
    if(est->apellidos < node->alumno->apellidos){
        node->left = insert(node->left,est,node);
    }
    else if(est->apellidos > node->alumno->apellidos){
        node->right = insert(node->right,est,node);
    }else{//si los apellidos son iguales comparara codigo, (esto lo agregue yo)
        if(est->codigo < node->alumno->codigo){
            node->left = insert(node->left,est,node);
        }else{
            node->right = insert(node->right,est,node);
        }
    }

    //regreso
    updateHeight(node);

    int balance = getBalance(node);

    if(balance > 1){
        //izquierda o derecha del hijo izquierdo?
        bool insertedLeftOfLeft = false;

        if(est->apellidos < node->left->alumno->apellidos){
            insertedLeftOfLeft = true;
        }else if(est->apellidos == node->left->alumno->apellidos && est->codigo < node->left->alumno->codigo){
            insertedLeftOfLeft = true;
        }

        if(insertedLeftOfLeft){ //izquierda del hijo izquierdo
            return rightRotate(node);
        }else{ //derecha del hijo izquierdo
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
    }

    if(balance < -1){
        //izquierda o derecha del hijo derecho?
        bool insertedRightOfRight = false;

        if(est->apellidos > node->right->alumno->apellidos){
            insertedRightOfRight = true;
        }else if(est->apellidos == node->right->alumno->apellidos && est->codigo > node->right->alumno->codigo){
            insertedRightOfRight = true;
        }

        if(insertedRightOfRight){ //derecha del hijo derecho
            return leftRotate(node);
        }else{ //izquierda del hijo derecho
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
    }

    return node;
}

void inorder(Node* node){
    if(!node) return;

    inorder(node->left);
    cout << node->alumno->apellidos << ", " <<node->alumno->nombre
        << " | ID: " << node->alumno->codigo
        << " | PPA: " << node->alumno->ppa << endl;
    inorder(node->right);
}

//funcion para imprimir el arbol esteticamente
void printTree(Node* node, int space, int height) {
    if (node == nullptr) return;

    space += height;
    printTree(node->right, space, height);
    cout << endl;
    for (int i = height; i < space; i++) cout << " ";

    cout << node->alumno->apellidos << "\n";

    printTree(node->left, space, height);
}
