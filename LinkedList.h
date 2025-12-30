#ifndef LINKEDLIST_H
#define LINKEDLIST_H
#include "Node.h"
#include<iostream>

using namespace std;
template<typename t>
class LinkedList{
    private:
    Node<t> * head;
    Node<t> * tail;
    Node<t> * getNode(t data){
        if(head == nullptr){
            return nullptr;
        }
        Node<t> * curr = head;
        while(curr != nullptr && curr->data != data){
            curr = curr->next;
        }
        return curr;
    }
    void removeNode(Node<t> * node){
        if(node ==  head){
            if(node == tail){
                head = nullptr;
                tail = nullptr;
            }else{
            node->next->prev = nullptr;
            head = node->next;
            }
        }else if(node == tail){
            tail = node->prev;
            tail->next = nullptr;
        }else{
            node->next->prev = node->prev;
            node->prev->next = node->next;
        }

        delete node;
    }
    public:
    
    LinkedList(){
        head = nullptr;
        tail = nullptr;
    }

    ~LinkedList(){
        this->removeAllNodes();
    }

    LinkedList(const LinkedList<t>& other){
        head = nullptr;
        tail = nullptr;

        Node<t> * curr = other.head;
        while(curr != nullptr){
            this->add(curr->data);
            curr = curr->next;
        }
    }


    void add(t data){
        Node<t> * newnode = new Node<t>(data);
        if(head == nullptr){
            head = tail = newnode;
            return;
        }
        tail->next = newnode;
        newnode->prev = tail;
        tail = newnode;

    }

    void remove(t data){
        Node<t> * curr = head;
        while(curr != nullptr && curr->data != data){
            curr = curr->next;
        }
        if(curr == nullptr){
            cout << "No node with this data"<<endl;
            return;
        }
        this->removeNode(curr);
    }


    void removeAll(t data){
        Node<t> * curr = head;
        while(curr != nullptr){
            if(curr->data == data){
                Node<t> * temp = curr;
                curr = curr->next;
                this->removeNode(temp);
            }else{
            curr = curr->next;
            }
        }
    }

    

    void insertAfter(t data , t afterdata){
        Node<t> * curr = this->getNode(afterdata);
        if(curr == nullptr){
            cout << "There are no nodes with this value in the list"<<endl;
            return;
        }
        Node<t> * newNode = new Node<t>(data);
        if(curr == tail){
            newNode->prev = curr;
            curr->next = newNode;
            tail = newNode;
            return;
        }
        newNode->next = curr->next;
        newNode->prev = curr;
        curr->next->prev = newNode;
        curr->next = newNode;

    }

    void insertBefore(t data , t beforedata){
        Node<t> * curr = this->getNode(beforedata);
        if(curr == nullptr){
            cout << "There are no nodes with this value in the list"<<endl;
            return;
        }
        Node<t> * newNode = new Node<t>(data);
        if(curr == head){
            newNode->next = curr;
            curr->prev = newNode;
            head = newNode;
            return;
        }

        newNode->next = curr;
        newNode->prev = curr->prev;
        curr->prev->next = newNode;
        curr->prev = newNode;
    }

    t getDataByIndex(int ind){
        if(head == nullptr){
            cout << "There are no nodes in the list"<<endl;
            return 0;
        }
        int counter = 0;
        Node<t> * curr = head;
        while(curr!=nullptr && counter != ind){
            curr = curr->next;
            counter++;
        }
        if(curr == nullptr){
            cout << "There is no such index in the list"<<endl;
            return 0;
        }
        return curr->data;
        
    }

    void removeAllNodes(){
        if(head == nullptr){
            cout << "There are no nodes in the list"<<endl;
            return;
        }
        Node<t> * temp = head;
        Node<t> * curr = head->next;
        while(temp != nullptr && curr != nullptr){
            delete temp;
            temp = curr;
            curr = curr->next;
        }
        delete temp;
        head = nullptr;
        tail = nullptr;
    }


    void display(){
        Node<t> * curr = head;
        while(curr != nullptr){
            cout << curr->data << "  ";
            curr = curr->next;
        }
        cout << endl;
    }

    int GetCount(){
        if(head == nullptr){
            return 0;
        }
        int counter = 0;
        Node<t> * curr = head;
        while(curr != nullptr){
            counter++;
            curr = curr->next;
        }
        return counter;
    }

};

#endif