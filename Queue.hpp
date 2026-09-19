#ifndef Queue_hpp
#define Queue_hpp

#include<iostream>
#include"PtrSentry.hpp"
#include"Move.hpp"

template<typename T>
struct Queue {

    struct Node {
        T data;
        PtrSentry<Node> next;
        Node(const T& _data, Node* _next = nullptr) : data(_data), next(_next) {}
    };

    PtrSentry<Node> head;
    Node* tail;
    
    friend std::ostream& operator<<(std::ostream& os, const Queue<T>& queue) {
        Node* node = queue.head.ptr;
        while (node) {
            os << node->data << ' ';
            node = node->next.ptr;
        }
        return os;
    }

    operator bool() const  {
        return head;
    }

    ~Queue() {
            while (head) {
                PtrSentry<Node> next = move(head->next);
                head = move(next);
            }
    }
    
    T& front() {
        return head->data;
    }

    void pushBack(const T& element) {
        PtrSentry<Node> newNode = new Node(element, nullptr);
        if (head) {
            tail->next = move(newNode);
            tail = tail->next.ptr;
        } 
        else {
            head = move(newNode);
            tail = head.ptr;
        }
    }
    
    void popFront() {
        PtrSentry<Node> next = move(head->next);
        head = move(next);
    }
   
};
#endif
