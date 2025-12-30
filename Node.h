#ifndef NODE_H
#define NODE_H

template<typename t>
class Node{
    public:
    t data;
    Node * next;
    Node * prev;
    Node(int data){
        this->data = data;
        this->next = nullptr;
        this->prev = nullptr;
    }
};


#endif