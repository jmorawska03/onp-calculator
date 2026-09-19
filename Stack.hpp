#ifndef STACK_hpp
#define STACK_hpp

#include<iostream>
#include"Move.hpp"
#include"PtrSentry.hpp"


template<typename T>
struct Stack {
    
    struct Node {
        T data;
        PtrSentry<Node> next;
        Node(const T& _data, Node* _next = nullptr) : data(_data), next(_next) {}
    };
    PtrSentry<Node> head;

    friend std::ostream& operator<<(std::ostream& os, const Stack<T>& stack) {
        Node* node = stack.head.ptr;
        while (node) {
            os << node->data << ' ';
            node = node->next.ptr;
        }
        return os;
    }

    operator bool() const {
        return head;
    }

    ~Stack() {
            while (head) {
                PtrSentry<Node> next = move(head->next);
                head = move(next);
            }
        }

    T& top() {
        return head->data;
    }

    void push(const T& element) {
        PtrSentry<Node> newNode = new Node(element, nullptr);
        newNode->next = move(head);
        head = move(newNode);
    }

    void pop() {
        PtrSentry<Node> next = move(head->next);
        head = move(next);
    }
};
#endif
