#include "linked_list.hpp"

ListNode::ListNode(const Member& value) : data(value), next(nullptr) {}

const Member& ListNode::getData() const {return this->data;}

ListNode* ListNode::getNext() const {return this->next;}

void ListNode::setData(const Member &newData) {this->data = newData;}

void ListNode::setNext(ListNode* newNext) {this->next = newNext;}

LinkedList::LinkedList () : head(nullptr), tail(nullptr), size(0) {}

void LinkedList::append(const Member &newMember) {
    // Crear el nodo en memoria
    ListNode * newNode = new ListNode(newMember);

    // Lista vacía
    if (this->isEmpty()) head = tail = newNode;

    // Insertar al final
    else {
        this->tail->setNext(newNode);
        this->tail = newNode;
    }

    ++this->size;
}

bool LinkedList::removeById(int id) {
    // Lista Vacia
    if (this->isEmpty()) return false;

    // Recorrer hasta encontrar el nodo a eliminar
    ListNode * current = head;
    ListNode * prev = nullptr;
    while (current && current->getData().getId() != id)  {
        prev = current;
        current = current->getNext();
    }

    // No encontrado
    if (!current) return false;

    // Primer nodo
    if (current == head) {
        head = current->getNext();
        if (head == nullptr) tail = nullptr; // Lista con un solo nodo
    }

    // Nodo medio o último nodo
    else {
        prev->setNext(current->getNext());
        if (current == tail) tail = prev; // Ultimo Nodo
    }

    delete current;
    --this->size;
    return true;
}

bool LinkedList::popFront(Member& out) {
    if (isEmpty()) return false;

    ListNode* temp = this->head;
    out = temp->getData();
    this->head = temp->getNext();
    if (head == nullptr) tail = nullptr;   // Lista de un solo nodo

    delete temp;
    --this->size;
    return true;
}

bool LinkedList::containsId(int id) const {
    // Lista Vacia
    if (this->isEmpty()) return false;

    // Declarar puntero auxiliar
    ListNode *current = this->head;

    // Recorrer la lista y comparar con el id deseado
    while (current) {
        if (current->getData().getId() == id) return true; // encontrado
        current = current->getNext();
    }
    return false; // no encontrado
}

bool LinkedList::isEmpty() const {
    return head == nullptr;
}

int LinkedList::getSize() const {
    return this->size;
}

ListNode * LinkedList::getHead() const {
    return this->head;
}

void LinkedList::clear() {
    // Lista Vacia
    if (this->isEmpty()) return;

    // Declarar puntero auxiliar
    ListNode * temp = head;

    // Recorrer y eliminar todos los nodos de la lista
    while (temp) {
        ListNode * next = temp->getNext();
        delete temp;
        temp = next;
    }

    // Apuntar punteros de control de la lista enlazada a NULL
    head = tail = nullptr;
    this->size = 0;
}

// Destructor
LinkedList::~LinkedList() {
    this->clear();
}