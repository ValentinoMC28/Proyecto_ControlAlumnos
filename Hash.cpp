#include "Hash.h"
#include <iostream>

using namespace std;
//Con el HashTable:: establecemos que la funcion en efecto le pertenece a la clase HashTable
HashTable::HashTable(){
    for(int i = 0; i < SIZE; i++){
        bins[i] = nullptr;
    }
}
HashTable::~HashTable(){
    for(int i = 0; i < SIZE; i++){
        ListNode* current = bins[i];
        while(current){
            ListNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

int HashTable::hashFunction(const std::string& key){
    int hash = 0;
    for(size_t i = 0; i < key.length(); i++){
        hash = (hash * 31 + key[i]) % SIZE;
    }
    return hash;
}

void HashTable::insert(const std::string& key, Estudiante* est){
    int index = hashFunction(key);
    ListNode* newNode = new ListNode(key,est);
    newNode->next = bins[index];
    bins[index] = newNode;
}
Estudiante* HashTable::lookup(const std::string& key){
    int index = hashFunction(key);
    ListNode* current = bins[index];

    while(current){
        if(current->key == key){
            return current->alumno;
        }
        current = current->next;
    }
    return nullptr;
}

bool HashTable::remove(const std::string& key){
    int index = hashFunction(key);
    ListNode* current = bins[index];
    ListNode* prev = nullptr;

    while(current){
        if(current->key == key){
            if(prev){
                prev->next = current->next;
            }else{
                bins[index] = current ->next;
            }
            delete current;
            return true;
        }
        prev = current;
        current = current->next;
    }
    return false;
}

void HashTable::display() {
    for (int i = 0; i < SIZE; i++) {
        if (bins[i] != nullptr) {
            std::cout << "Bin " << i << ": ";
            ListNode* current = bins[i];
            while (current) {
                std::cout << "[" << current->key << " -> " << current->alumno->apellidos << "]-";
                current = current->next;
            }
            std::cout << "nullptr\n";
        }
    }
}
