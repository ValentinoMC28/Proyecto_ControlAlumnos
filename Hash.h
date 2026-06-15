#ifndef HASH_H_INCLUDED
#define HASH_H_INCLUDED
#include <iostream>
#include <string>
#include "Estudiante.h"

const int SIZE = 307; //Es primo y a parte encajaran los 300 alumnos

struct ListNode{
    std::string key;
    Estudiante* alumno;
    ListNode* next;

    ListNode(const std::string& k, Estudiante* est){
        key = k;
        alumno = est;
        next = nullptr;
    }
};

class HashTable{
private:
    ListNode* bins[SIZE];

    int hashFunction(const std::string& key);

public:
    HashTable();
    ~HashTable();

    void insert(const std::string& key, Estudiante* est);
    Estudiante* lookup(const std::string& key);
    bool remove(const std::string& key);
    void display();
};


#endif // HASH_H_INCLUDED
