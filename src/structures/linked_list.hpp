#pragma once

#include "models/member.hpp"

class ListNode {
    private:
        Member data;
        ListNode * next;

    public:
        // Constructor
        ListNode(const Member &value);

        // Getters
        const Member& getData() const;
        ListNode* getNext() const;

        // Setters
        void setData(const Member &newData);
        void setNext(ListNode* newNext);
};

class LinkedList {
    private:
        ListNode * head;
        ListNode * tail;
        int size;

    public:
        // Constructor
        LinkedList ();

        // Evitar copiar una lista (copiaria los punteros, no los nodos)
        LinkedList(const LinkedList&) = delete;
        LinkedList& operator=(const LinkedList&) = delete;

        // Metodos
        void append(const Member &newMember);
        bool removeById(int id);
        bool popFront(Member& out);
        bool containsId(int id) const;
        bool isEmpty() const;
        int getSize() const;
        ListNode * getHead() const;
        void clear();

        // Destructor
        ~LinkedList();
};