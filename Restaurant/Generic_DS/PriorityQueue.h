#pragma once
#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "..\Rest\Order.h"

class PriorityQueue 
{
private:
    struct Node 
    {
        Order* data;
        Node* next;
        
        Node(Order* o) : data(o), next(nullptr) {}
    };
    
    Node* head;
    int currentTS;

    double calcPriority(Order* o) const
    {
        return o->getTotalMoney() * 1.0 + (currentTS - o->GetArrTime()) * 0.5 - o->GetSize() * 0.2;
    }

public:
    PriorityQueue() : head(nullptr), currentTS(1) {}

    ~PriorityQueue()
    {
        while (head) 
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void setCurrentTS(int ts) 
    { 
        currentTS = ts; 
    }

    void enqueue(Order* newOrder)
    {
        Node* newNode = new Node(newOrder);
        double newPri = calcPriority(newOrder);

        if (!head || calcPriority(head->data) < newPri) 
        {
            newNode->next = head;
            head = newNode;
        }
        else 
        {
            Node* curr = head;
            while (curr->next && calcPriority(curr->next->data) >= newPri) 
            {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
    }

    bool dequeue(Order*& item)
    {
        if (!head) 
            return false;
        Node* temp = head;
        item = head->data;
        head = head->next;
        delete temp;
        return true;
    }

    bool peekFront(Order*& item) const
    {
        if (!head) 
            return false;
        item = head->data;
        return true;
    }

    bool isEmpty() const 
    { 
        return head == nullptr; 
    }

    int getCount() const
    {
        int c = 0;
        Node* p = head;
        while (p) 
        { 
            c++; 
            p = p->next; 
        }
        return c;
    }

    Order** toArray(int& count) const
    {
        count = 0;
        Node* p = head;
        while (p) 
        { 
            count++; 
            p = p->next; 
        }

        if (count == 0) 
            return nullptr;
            
        Order** arr = new Order*[count];
        p = head;
        for (int i = 0; i < count; i++) 
        {
            arr[i] = p->data;
            p = p->next;
        }
        return arr;
    }

    void reorderAll()
    {
        if (!head || !head->next) 
            return;

        int cnt = 0;
        Node* p = head;
        while (p) 
        { 
            cnt++; 
            p = p->next; 
        }

        Order** arr = new Order*[cnt];
        p = head;
        for (int i = 0; i < cnt; i++) 
        {
            arr[i] = p->data;
            p = p->next;
        }

        while (head) 
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        for (int i = 0; i < cnt; i++) 
        {
            enqueue(arr[i]);
        }
        delete[] arr;
    }
};

#endif