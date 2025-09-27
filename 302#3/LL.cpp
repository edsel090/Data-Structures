/*
		Name: Edsel Hernandez, 5007568301, 1001, 3
		Description: function provided link with the header file
		this time similar to assignment 1 we have 4 link list function to
		code
		Input: no input
		Output: no output
*/
#include <cstdlib>
#include "LL.h"
using namespace std;
template <class Type>
LL<Type>::~LL()
{
	node *t = head;
	while (t != nullptr) {
		node *temp = t;
		t = t->next;
		delete temp;
	}
	head = tail = nullptr;
}

template <class Type>
LL<Type>::LL(const LL<Type>& copy)
{
	head = nullptr;
	tail = nullptr;
}

template <class Type>
const LL<Type>& LL<Type>::operator=(const LL<Type>& rhs)
{
	if (this != &rhs) {
	// we have to copy the object
	// so we create a copytemplate

	node *t = head;
	while (t != nullptr) {
		node *temp = t->next;
		delete t;
		t = temp;
	}

	head = tail = nullptr; // reset list

	// copy the rhs list
	node *rhsCurrent = rhs.head;
	while (rhsCurrent != nullptr) {
		this->push_back(rhsCurrent->data);
		rhsCurrent = rhsCurrent->next;
	}
	}
	return *this;
}

template <class Type>
void LL<Type>::push_back(const Type& t)
{
	node *x = new node;
	x->data = t;
	x->next = nullptr;
	x->prev = tail;
	// if tail is empty than
	if (tail == nullptr) {
		// if list is empty
		head = tail = x;
	} else {
		tail->next = x;
		tail = x;
	}
	size++;
}

template <class Type>
void LL<Type>::push_back(LL<Type>::Iterator& 
	nodeToBePushedBack)
{
	if (nodeToBePushedBack.current == nullptr) {
		return; // return if there is nothing
	}

	node* moveNode = nodeToBePushedBack.current;

	// The node should already be detached from the list
	// Just add it to the back of the list
	moveNode->next = nullptr;
	moveNode->prev = tail;

	if (tail == nullptr) {
		// If list is empty
		head = tail = moveNode;
	} else {
		tail->next = moveNode;
		tail = moveNode;
	}
	size++;
}

template <class Type>
typename LL<Type>::Iterator LL<Type>::pop_front()
{
		//if list is empty 
		if (head == nullptr) {
			return Iterator(nullptr); 
		}

		node* oldHead = head; // store the original front node
		head = head->next; // sove head forward

		if (head != nullptr) {
			head->prev = nullptr; // sisconnect old head
		} else {
			tail = nullptr; // if the list is now empty, update tail
		}

		oldHead->next = nullptr; // remove old head from the list
		oldHead->prev = nullptr; // ensure prev is also nullified

		size--; // decrement size counter

		return Iterator(oldHead); // return iterator pointing to the removed node
}

template <class Type>
typename LL<Type>::Iterator LL<Type>::spliceOut(LL<Type>::Iterator& it)
{
	if (it.current == nullptr) {
		return Iterator(nullptr); // if iterator is invalid, return null iterator
	}

	node* removeNode = it.current; // store the node to be removed
	it.current = removeNode->next; // move the iterator to the next node

	// update previous and next pointers
	if (removeNode->prev) {
		removeNode->prev->next = removeNode->next;
	} else { 
		// if removing the head, update head pointer
		head = removeNode->next;
	}

	if (removeNode->next) {
		removeNode->next->prev = removeNode->prev;
	} else {
		// if removing the tail, update tail pointer
		tail = removeNode->prev;
	}

	// detach the node from the list
	removeNode->next = nullptr;
	removeNode->prev = nullptr;

	size--; // decrement the size counter

	return Iterator(removeNode); // return an iterator to the removed node
}

template <class Type>
void LL<Type>::insertion(LL<Type>::Iterator& locationOfLL, LL<Type>::Iterator& nodeToBeInserted)
{
		if (nodeToBeInserted.current == nullptr) {
				return; // If the node is empty, just return
		}

		node* insertNode = nodeToBeInserted.current;

		// if locationOfLL is nullptr, insert at the front
		if (locationOfLL.current == nullptr) {
				//set the node to head
				insertNode->next = head;
				insertNode->prev = nullptr;

				if (head != nullptr) {
						//if is not head, than have its prev point to insert
						head->prev = insertNode;
				} else {
						tail = insertNode; // f list was empty, new node is also the tail
				}

				head = insertNode;
		} 
		else {
				node* locationNode = locationOfLL.current;

				// insert insertNode after locationNode
				insertNode->next = locationNode->next;
				insertNode->prev = locationNode;
				locationNode->next = insertNode;

				if (insertNode->next != nullptr) {
						insertNode->next->prev = insertNode;
				} else {
						tail = insertNode; // if inserted at the end, update tail
				}
		}

		size++; // increment size counter
}
