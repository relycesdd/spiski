#pragma once
#include <iostream>
#include <cstdio>
using namespace std;

template <class T>
class MyList
{
    class Node {
    public:
        T info;
        Node* next;
        Node() : next(nullptr) {}
        Node(T info, Node* next = nullptr) : info(info), next(next) {}
        ~Node() {}
    };

public:
    Node* head = nullptr;
    Node* tail = nullptr;

    MyList() : head(nullptr), tail(nullptr) {}

    bool isEmpty() const {
        return head == nullptr;
    }

    void addBegin(T t) {
        Node* newNode = new Node(t);
        if (head == nullptr)
            head = tail = newNode;
        else {
            newNode->next = head;
            head = newNode;
        }
    }

    void addEnd(T t) {
        Node* newNode = new Node(t);
        if (head == nullptr)
            head = tail = newNode;
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    bool search(T value) const {
        Node* current = head;
        while (current != nullptr) {
            if (current->info == value)
                return true;
            current = current->next;
        }
        return false;
    }

    int deleteNode(T del) {
        if (head == nullptr) return -1;
        if (head->info == del) {
            Node* temp = head;
            head = head->next;
            if (head == nullptr) tail = nullptr;
            delete temp;
            return 0;
        }
        Node* current = head;
        while (current->next != nullptr && !(current->next->info == del))
            current = current->next;
        if (current->next == nullptr) return -1;
        Node* temp = current->next;
        current->next = temp->next;
        if (temp == tail) tail = current;
        delete temp;
        return 0;
    }

    void addInOrder(T t) {
        Node* newNode = new Node(t);
        if (isEmpty() || t < head->info) {
            newNode->next = head;
            head = newNode;
            if (tail == nullptr) tail = head;
            return;
        }
        Node* current = head;
        while (current->next != nullptr && current->next->info < t)
            current = current->next;
        newNode->next = current->next;
        current->next = newNode;
        if (newNode->next == nullptr)
            tail = newNode;
    }

    void print() const {
        int count = 1;
        for (Node* node = head; node != nullptr; node = node->next) {
            cout << count++ << ". " << node->info << endl;
        }
    }

    friend ostream& operator<<(ostream& os, const MyList& list) {
        Node* node = list.head;
        if (!node) {
            os << "Список пуст";
            return os;
        }
        while (node != nullptr) {
            os << node->info;
            if (node->next != nullptr) os << " --> ";
            node = node->next;
        }
        return os;
    }

    ~MyList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
};