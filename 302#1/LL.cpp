/*
    Name: Edsel Hernandez, 5007568301, 1001, #1
    Description: We have to add stuff to the function for the h file
    Input: N/A
    Output: N/A
*/
#include "LL.h"
#include "iostream"
#include <algorithm>
#include <cstdlib>
#include <utility>
using namespace std;
template <typename T> LL<T>::LL() {
  // assign the head and tail with null
  head = nullptr;
  tail = nullptr;
}
// copy constructor
template <typename T> LL<T>::LL(const LL<T> &copy) {
  // deep copy constructor, deeps copies the constructor into the *this object
    
  head = nullptr;
  tail = nullptr;
  Node *t = copy.head;
  while (t != nullptr) {
    this->push_back(t->data);
    t = t->next;
  }
}

template <typename T> const LL<T> &LL<T>::operator=(const LL<T> &rhs) {
  // deep copies constructor rhs into the *this object, deallocate the object
    
    if (this != &rhs) {
    // we have to copy the object
    // so we create a copytemplate
        
    Node *t = head;
    while (t != nullptr) {
      Node *temp = t->next;
      delete t;
      t = temp;
    }

    head = tail = nullptr; // reset list

    // copy the rhs list
    Node *rhsCurrent = rhs.head;
    while (rhsCurrent != nullptr) {
      this->push_back(rhsCurrent->data);
      rhsCurrent = rhsCurrent->next;
    }
  }
  return *this;
}

// destructor
template <typename T> LL<T>::~LL() {
  // deallocates the entire link list
  Node *t = head;
  while (t != nullptr) {
    Node *temp = t;
    t = t->next;
    delete temp;
  }
  head = tail = nullptr;
}

// head insert
template <typename T> void LL<T>::push_front(const T &item) {
  // we have to insert the item infront of the linked list

  Node *t = new Node;
  t->data = item;
  t->next = head;
  t->prev = nullptr;

    
  // if head is empty than
  if (head == nullptr) {
    head = tail = t;
  } else {
    head->prev = t;
    head = t;
  }
}

// tail insert
template <typename T> void LL<T>::push_back(const T &item) {
  //  t = new node
  Node *t = new Node;
  t->data = item;
  t->next = nullptr;
  t->prev = tail;
  // if tail is empty than
  if (tail == nullptr) {
    // if list is empty
    head = tail = t;
  } else {
    tail->next = t;
    tail = t;
  }
}

template <typename T> typename LL<T>::Iterator LL<T>::begin() const {
  return Iterator(head);
}

template <typename T> typename LL<T>::Iterator LL<T>::end() const {
  return Iterator(tail);
}

template <typename type>
void LL<type>::swapNodes(Iterator& it1, Iterator& it2) 
{
    //get the nodes from parameter
    Node* tempLeft = it1.current;
    Node* tempRight = it2.current;
    //checks if both point to the same node
    if (tempLeft == tempRight){
        return;
    } 
    //get the neighbors of the nodes
    Node* tempPrevL = tempLeft->prev;
    Node* tempNextL = tempLeft->next;
    Node* tempPrevR = tempRight->prev;
    Node* tempNextR = tempRight->next;
    //handle adjacent nodes case
    if (tempLeft->next == tempRight) {
        tempLeft->next = tempNextR;
        tempLeft->prev = tempRight;
        tempRight->next = tempLeft;
        tempRight->prev = tempPrevL;

        //fix the sourrounding nodes pointers
        if(tempNextR != nullptr){
            tempNextR->prev = tempLeft;
        }
        if(tempPrevL != nullptr){
            tempPrevL->next = tempRight;
        }
    } else {
        //handle non adjacent nodes case
        //swap the next and prev pointers
        tempLeft->next = tempNextR;
        tempLeft->prev = tempPrevR;
        tempRight->next = tempNextL;
        tempRight->prev = tempPrevL;

        if(tempNextL != nullptr){
            tempNextL -> prev = tempRight;
        }
        if (tempNextR != nullptr){
            tempNextR -> prev = tempLeft;
        } 
        if (tempPrevL != nullptr){
            tempPrevL -> next = tempRight;
        }
        if (tempPrevR != nullptr){
            tempPrevR -> next = tempLeft;
        } 
    }
    //update head and tail pointers
    if (head == tempLeft){
        head = tempRight;
    } else if(head == tempRight){
        head = tempLeft;
    } 
    if (tail == tempLeft){
        tail = tempRight;
    } else if (tail == tempRight){
        tail = tempLeft;
    }
    //update iterators
    it1.current = tempRight;
    it2.current = tempLeft;
}
