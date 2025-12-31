#pragma once
#ifndef COOKPRIORITYQUEUE_H
#define COOKPRIORITYQUEUE_H

#include "..\Rest\Cook.h"

class CookPriorityQueue 
{
private:
    struct Node 
    {
        Cook* data;
        Node* next;
        
        Node(Cook* c) : data(c), next(nullptr) {}
    };
    
    Node* head;

public:
    CookPriorityQueue() : head(nullptr) {}

    ~CookPriorityQueue()
    {
        while (head) 
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void enqueue(Cook* newCook)
    {
        Node* newNode = new Node(newCook);
        int newSpeed = newCook->GetSpeed();

        if (!head || head->data->GetSpeed() < newSpeed) 
        {
            newNode->next = head;
            head = newNode;
        }
        else 
        {
            Node* curr = head;
            while (curr->next && curr->next->data->GetSpeed() >= newSpeed) 
            {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
    }

    bool dequeue(Cook*& item)
    {
        if (!head) 
            return false;
        Node* temp = head;
        item = head->data;
        head = head->next;
        delete temp;
        return true;
    }

    bool peekFront(Cook*& item) const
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

    Cook** toArray(int& count) const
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
            
        Cook** arr = new Cook*[count];
        p = head;
        for (int i = 0; i < count; i++) 
        {
            arr[i] = p->data;
            p = p->next;
        }
        return arr;
    }
};

#endif
