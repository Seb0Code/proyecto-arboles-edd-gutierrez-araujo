#include "binary_tree.hpp"
#include "../utils/constants.hpp"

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
InsertResult BinaryTree::insertMember(const Member& member) {
    //Evitar insertar IDs duplicados
    if (findById(member.getId()) != nullptr) {
        return InsertResult::DUPLICATE_ID;
    }

    //Con el arbol vacio solo puede entrar la raiz (id_boss = 0); los demas esperan a que exista su jefe
    if (this->root == nullptr && member.getIdBoss() != Constants::ROOT_BOSS_ID) {
        return InsertResult::PARENT_NOT_FOUND;
    }

    Node* new_node = new Node(member);

    //Un solo jefe: si ya hay uno rastreado, el que llegue despues con is_boss = 1 entra sin la bandera
    if (new_node->member.isBoss() && this->currentBoss != nullptr) {
        new_node->member.setIsBoss(false);
    }

    //Si el arbol esta vacio, este miembro es la raiz
    if (this->root == nullptr) {
        this->root = new_node;
        if (new_node->member.isBoss()) {
            this->currentBoss = new_node;
        }
        return InsertResult::OK;
    }

    //Buscar al jefe directo usando id_boss
    Node* boss_node = findById(member.getIdBoss());
    if (boss_node == nullptr) {
        delete new_node;
        return InsertResult::PARENT_NOT_FOUND;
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
        return InsertResult::PARENT_FULL;
    }

    if (new_node->member.isBoss()) {
        this->currentBoss = new_node;
    }

    return InsertResult::OK;
}

//Recorrido en Preorden mostrando solo miembros vivos
void BinaryTree::traverseSuccession(void (*visit)(const Member&)) const {
    if (visit == nullptr) {
        return;
    }
    traverseAliveRecursive(this->root, visit);
}

void BinaryTree::traverseAliveRecursive(Node* current, void (*visit)(const Member&)) const {
    if (current == nullptr) {
        return;
    }

    if (!current->member.isDead()) {
        visit(current->member);
    }

    traverseAliveRecursive(current->left, visit);
    traverseAliveRecursive(current->right, visit);
}

//Verifica si un nodo es elegible como jefe libre (vivo y libre)
bool BinaryTree::isEligibleFree(Node* node) const {
    if (node == nullptr) {
        return false;
    }
    return !node->member.isDead() && !node->member.inJail();
}

//Busca el primer sucesor elegible en un subarbol (libre o en carcel segun allow_jail)
Node* BinaryTree::findFirstEligibleInSubtree(Node* current, bool allow_jail) const {
    if (current == nullptr) {
        return nullptr;
    }

    if (!allow_jail) {
        if (isEligibleFree(current)) {
            return current;
        }
    } else {
        if (!current->member.isDead() && current->member.inJail()) {
            return current;
        }
    }

    Node* found_left = findFirstEligibleInSubtree(current->left, allow_jail);
    if (found_left != nullptr) {
        return found_left;
    }

    return findFirstEligibleInSubtree(current->right, allow_jail);
}

//Busca el primer nodo con dos sucesores libres y devuelve su primer sucesor elegible
Node* BinaryTree::findNodeWithTwoFreeSuccessors(Node* current) const {
    if (current == nullptr) {
        return nullptr;
    }

    bool left_free = (current->left != nullptr && !current->left->member.isDead() && !current->left->member.inJail());
    bool right_free = (current->right != nullptr && !current->right->member.isDead() && !current->right->member.inJail());

    if (left_free && right_free) {
        Node* candidate = findFirstEligibleInSubtree(current->left, false);
        if (candidate != nullptr) {
            return candidate;
        }
        candidate = findFirstEligibleInSubtree(current->right, false);
        if (candidate != nullptr) {
            return candidate;
        }
    }

    Node* found_left = findNodeWithTwoFreeSuccessors(current->left);
    if (found_left != nullptr) {
        return found_left;
    }

    return findNodeWithTwoFreeSuccessors(current->right);
}

//Evalua y asigna automaticamente el nuevo jefe si el actual muere, cae preso o pasa de 70 anos
bool BinaryTree::updateSuccession() {
    if (this->root == nullptr) {
        return false;
    }

    if (this->currentBoss == nullptr) {
        Node* initial_boss = findFirstEligibleInSubtree(this->root, false);
        if (initial_boss == nullptr) {
            initial_boss = findFirstEligibleInSubtree(this->root, true);
        }
        if (initial_boss != nullptr) {
            this->currentBoss = initial_boss;
            this->currentBoss->member.setIsBoss(true);
            return true;
        }
        return false;
    }

    if (isEligibleFree(this->currentBoss)) {
        if (this->currentBoss->member.getAge() <= Constants::RETIREMENT_AGE) {
            return true;
        }
        //Jefe libre mayor de 70: pasa al primer sucesor libre de SU arbol; si no hay ninguno, se queda
        Node* heir = findFirstEligibleInSubtree(this->currentBoss->left, false);
        if (heir == nullptr) {
            heir = findFirstEligibleInSubtree(this->currentBoss->right, false);
        }
        if (heir == nullptr) {
            return true;
        }
        this->currentBoss->member.setIsBoss(false);
        this->currentBoss->member.setWasBoss(true);
        this->currentBoss = heir;
        this->currentBoss->member.setIsBoss(true);
        return updateSuccession();   //el heredero tambien puede ser mayor de 70
    }

    Node* new_boss = nullptr;

    //1. Subarbol del jefe actual (izquierda luego derecha)
    new_boss = findFirstEligibleInSubtree(this->currentBoss->left, false);
    if (new_boss == nullptr) {
        new_boss = findFirstEligibleInSubtree(this->currentBoss->right, false);
    }

    //2. Subir por ancestros: revisar subarbol del hermano sucesor y luego el hermano mismo
    Node* child = this->currentBoss;
    Node* ancestor = this->currentBoss->parent;
    while (new_boss == nullptr && ancestor != nullptr) {
        Node* sibling = (ancestor->left == child) ? ancestor->right : ancestor->left;
        if (sibling != nullptr) {
            new_boss = findFirstEligibleInSubtree(sibling->left, false);
            if (new_boss == nullptr) {
                new_boss = findFirstEligibleInSubtree(sibling->right, false);
            }
            if (new_boss == nullptr && isEligibleFree(sibling)) {
                new_boss = sibling;
            }
        }
        child = ancestor;
        ancestor = ancestor->parent;
    }

    //3. Respaldo: nodo con dos sucesores libres o primer miembro libre en el arbol
    for (Node* a = this->currentBoss->parent; new_boss == nullptr && a != nullptr; a = a->parent) {
        if (isEligibleFree(a)) {
            new_boss = a;   //anterior jefe libre mas cercano
        }
    }
    if (new_boss == nullptr) {
        new_boss = findFirstEligibleInSubtree(this->root, false);
    }

    //4. Ultimo recurso: sucesores y jefes vivos en la carcel, empezando por los mas cercanos
    if (new_boss == nullptr) {
        new_boss = findFirstEligibleInSubtree(this->currentBoss->left, true);
        if (new_boss == nullptr) {
            new_boss = findFirstEligibleInSubtree(this->currentBoss->right, true);
        }
        child = this->currentBoss;
        ancestor = this->currentBoss->parent;
        while (new_boss == nullptr && ancestor != nullptr) {
            Node* sibling = (ancestor->left == child) ? ancestor->right : ancestor->left;
            if (sibling != nullptr) {
                new_boss = findFirstEligibleInSubtree(sibling, true);
            }
            child = ancestor;
            ancestor = ancestor->parent;
        }
        if (new_boss == nullptr) {
            new_boss = findFirstEligibleInSubtree(this->root, true);
        }
    }

    //Si el unico candidato es el propio jefe actual (preso y sin nadie mas), sigue siendo jefe
    if (new_boss == this->currentBoss) {
        return true;
    }

    if (new_boss != nullptr) {
        this->currentBoss->member.setIsBoss(false);
        this->currentBoss->member.setWasBoss(true);

        this->currentBoss = new_boss;
        this->currentBoss->member.setIsBoss(true);
        //Si el nuevo jefe esta libre pero pasa de 70, cede a su primer sucesor libre (solo desciende, no hay bucle)
        return isEligibleFree(new_boss) ? updateSuccession() : true;
    }

    this->currentBoss->member.setIsBoss(false);
    this->currentBoss->member.setWasBoss(true);
    this->currentBoss = nullptr;
    return false;
}

//Actualiza datos de un miembro sin modificar id ni id_boss
bool BinaryTree::updateMember(int id, const Member& updated_data) {
    Node* target = findById(id);
    if (target == nullptr) {
        return false;
    }

    target->member.setName(updated_data.getName());
    target->member.setLastName(updated_data.getLastName());
    target->member.setGender(updated_data.getGender());
    target->member.setAge(updated_data.getAge());
    target->member.setIsDead(updated_data.isDead());
    target->member.setInJail(updated_data.inJail());
    target->member.setWasBoss(updated_data.wasBoss());

    //is_boss: solo puede haber un jefe. Marcar a otro lo convierte en jefe; quitarselo al jefe actual no hace nada
    if (updated_data.isBoss() && target != this->currentBoss) {
        if (this->currentBoss != nullptr) {
            this->currentBoss->member.setIsBoss(false);
            this->currentBoss->member.setWasBoss(true);
        }
        this->currentBoss = target;
        target->member.setIsBoss(true);
    }

    updateSuccession();
    return true;
}

void BinaryTree::collectPreorderRecursive(const Node* current, LinkedList& out, bool onlyAlive) const {
    if (current == nullptr) {
        return;
    }
    if (!onlyAlive || !current->member.isDead()) {
        out.append(current->member);
    }
    collectPreorderRecursive(current->left, out, onlyAlive);
    collectPreorderRecursive(current->right, out, onlyAlive);
}

void BinaryTree::collectPreorder(LinkedList& out, bool onlyAlive) const {
    collectPreorderRecursive(this->root, out, onlyAlive);
}