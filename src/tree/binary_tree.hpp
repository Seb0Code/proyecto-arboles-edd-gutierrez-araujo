#pragma once
#include "../models/member.hpp"
#include "../structures/linked_list.hpp"

//Resultado de insertar un miembro
enum class InsertResult { OK, DUPLICATE_ID, PARENT_NOT_FOUND, PARENT_FULL };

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
    
    void collectPreorderRecursive(const Node* current, LinkedList& out, bool onlyAlive) const;

    public:
    //Constructor
    BinaryTree();
    ~BinaryTree();

    //El arbol es dueno de sus nodos: copiarlo liberaria los nodos dos veces
    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;

    //Consultas basicas
    Node* getRoot() const;
    Node* getCurrentBoss() const;
    Node* findById(int id) const;

    //Operaciones principales del proyecto
    InsertResult insertMember(const Member& member);
    bool updateMember(int id, const Member& updated_data);
    bool updateSuccession();
    void traverseSuccession(void (*visit)(const Member&)) const; //Callback

    void collectPreorder(LinkedList& out, bool onlyAlive) const;
};
































