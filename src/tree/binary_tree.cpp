#include "binary_tree.hpp"

//Constructor
BinaryTree::BinaryTree() {
    this->root = nullptr;
    this->currentBoss = nullptr;
}

//Destructor
BinaryTree::~BinaryTree() {
    destroyTree(this->root);
}

//Funcion destruir arbol
void BinaryTree::destroyTree(Node* current) {
    if (current == nullptr) {
        return;
    }
    destroyTree(current->left);
    destroyTree(current->right);
    delete current;
}

//Getters
Node* BinaryTree::getRoot() const {
    return this->root;
}

Node* BinaryTree::getCurrentBoss() const {
    return this->currentBoss;
}

//Funcion para obtener id
Node* BinaryTree::findById(int id) const {
    return findByIdRecursive(this->root, id);
}

//Funcion utilizada en obtener id
Node* BinaryTree::findByIdRecursive(Node* current, int id) const {
    if (current == nullptr) {
        return nullptr;
    }
    if (current->member.getId() == id) {
        return current;
    }

    Node* found_left = findByIdRecursive(current->left, id);
    if (found_left != nullptr) {
        return found_left;
    }

    return findByIdRecursive(current->right, id);
}

//Funcion para insertar miembro al arbol binario
bool BinaryTree::insertMember(const Member& member) {
    //Evitar insertar IDs duplicados
    if (findById(member.getId()) != nullptr) {
        return false;
    }

    Node* new_node = new Node(member);

    //Si el arbol esta vacio, este miembro es la raiz
    if (this->root == nullptr) {
        this->root = new_node;
        if (member.isBoss()) {
            this->currentBoss = new_node;
        }
        return true;
    }

    //Buscar al jefe directo usando id_boss
    Node* boss_node = findById(member.getIdBoss());
    if (boss_node == nullptr) {
        delete new_node;
        return false;
    }

    //Conectar en izquierda o derecha
    if (boss_node->left == nullptr) {
        boss_node->left = new_node;
        new_node->parent = boss_node;
    } else if (boss_node->right == nullptr) {
        boss_node->right = new_node;
        new_node->parent = boss_node;
    } else {
        delete new_node;
        return false;
    }

    if (member.isBoss()) {
        this->currentBoss = new_node;
    }

    return true;
}

  