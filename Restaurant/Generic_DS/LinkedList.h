#pragma once
#ifndef __LINKEDLIST_H_
#define __LINKEDLIST_H_

#include "Node.h"

template <typename T>
class LinkedList
{
private:
	Node<T>* Head;
	int count;

public:
	LinkedList() { Head = nullptr; count = 0; }
	
	~LinkedList() { DeleteAll(); }

	void InsertEnd(T data)
	{
		Node<T>* newNode = new Node<T>(data);
		if (!Head) {
			Head = newNode;
		}
		else {
			Node<T>* temp = Head;
			while (temp->getNext()) {
				temp = temp->getNext();
			}
			temp->setNext(newNode);
		}
		count++;
	}

	bool DeleteNode(int ID)
	{
		if (!Head) return false;

		if (Head->getItem()->GetID() == ID) {
			Node<T>* temp = Head;
			Head = Head->getNext();
			delete temp;
			count--;
			return true;
		}

		Node<T>* ptr = Head;
		while (ptr->getNext()) {
			if (ptr->getNext()->getItem()->GetID() == ID) {
				Node<T>* temp = ptr->getNext();
				ptr->setNext(temp->getNext());
				delete temp;
				count--;
				return true;
			}
			ptr = ptr->getNext();
		}
		return false;
	}

	bool DeleteAt(int index, T& data)
	{
		if (!Head || index < 0 || index >= count) return false;

		if (index == 0) {
			return removeHead(data);
		}

		Node<T>* ptr = Head;
		for (int i = 0; i < index - 1; i++) {
			ptr = ptr->getNext();
		}
		
		Node<T>* temp = ptr->getNext();
		data = temp->getItem();
		ptr->setNext(temp->getNext());
		delete temp;
		count--;
		return true;
	}

	bool peek(T& data) const {
		if (!Head) return false;
		data = Head->getItem();
		return true;
	}

	bool removeHead(T& data) {
		if (!Head) return false;
		data = Head->getItem();
		Node<T>* temp = Head;
		Head = Head->getNext();
		delete temp;
		count--;
		return true;
	}

	bool getAt(int index, T& data) const {
		if (!Head || index < 0 || index >= count) return false;
		
		Node<T>* ptr = Head;
		for (int i = 0; i < index; i++) {
			ptr = ptr->getNext();
		}
		data = ptr->getItem();
		return true;
	}

	bool isEmpty() const { return Head == nullptr; }
	int getCount() const { return count; }

	T* toArray(int& outCount) {
		outCount = 0;
		if (!Head) return nullptr;

		Node<T>* p = Head;
		while (p) { outCount++; p = p->getNext(); }

		T* Arr = new T[outCount];
		p = Head;
		for (int i = 0; i < outCount; ++i) {
			Arr[i] = p->getItem();
			p = p->getNext();
		}
		return Arr;
	}

	void DeleteAll() {
		Node<T>* P = Head;
		while (Head) {
			P = Head->getNext();
			delete Head;
			Head = P;
		}
		count = 0;
	}
};

#endif