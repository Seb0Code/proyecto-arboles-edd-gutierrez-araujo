#pragma once
#include "../models/member.hpp"

struct Node{

    Member member;
    Node* parent; //Padre del nodo
    Node* right; //Derecha
    Node* left; //Izquierda

    //Constructor por defecto
    Node(const Member &member){
        this->member = member;
        parent = nullptr;
        right = nullptr;
        left = nullptr;
    }
};

class BinaryTree{
    private:
    Node* root; //Raiz del arbol
    Node* currentBoss; //Para mantener trackeado siempre el jefe actual

    //Helpers internos recursivos (necesitan el puntero actual para ir bajando)
    Node* findByIdRecursive(Node* current, int id) const;
    void destroyTree(Node* current); //Postorden
    void traverseAliveRecursive(Node* current, void (*visit)(const Member&)) const; //Preorden, Callback.
    // Helpers privados para sucesión
    bool isEligibleFree(Node* node) const;
    Node* findFirstEligibleInSubtree(Node* current, bool allow_jail) const;
    Node* findNodeWithTwoFreeSuccessors(Node* current) const;
    
    public:
    //Constructor
    BinaryTree();
    ~BinaryTree();

    //Consultas basicas
    Node* getRoot() const;
    Node* getCurrentBoss() const;
    Node* findById(int id) const;

    //Operaciones principales del proyecto
    bool insertMember(const Member& member);
    bool updateMember(int id, const Member& updated_data);
    bool updateSuccession();
    void traverseSuccession(void (*visit)(const Member&)) const; //Callback

};
































