/*
    Name: Edsel, 5007568301, 1001, 7
    Description: We learned about hash tables and how they work. We implemented a hash table with double hashing.
    Input: N/A
    Output: N/A
*/
#include "priorityQ.h"
#include <cstdlib>
using namespace std;

template <class t1, class t2>
priorityQ<t1, t2>::priorityQ()
{
  //default constructor that sets binMinHeap[1] as the root since we are not using binMinHeap[0]
  binMinHeap.resize(1);
}

template <class t1, class t2>
void priorityQ<t1, t2>::push_back(const t1& k, const t2& p)
{
	//insert a new element at the end of the vector and bubble up to maintain heap order
priorityType newElement;
  newElement.key = k;
  newElement.priority = p;

  binMinHeap.push_back(newElement);
  //update the unordered_map
  bubbleUp(binMinHeap.size() - 1);
}


template <class t1, class t2>
void priorityQ<t1, t2>::pop_front()
{
	binMinHeap[1] = binMinHeap[binMinHeap.size() - 1];
  binMinHeap.pop_back();
  bubbleDown(1);
}

//return the key of the root
template <class t1, class t2>
t1 priorityQ<t1, t2>::getRootKey() const
{
	return binMinHeap[1].key;
}

//return the priority of the root
template <class t1, class t2>
t2 priorityQ<t1, t2>::getRootPriority() const
{
  return binMinHeap[1].priority;
}


template <class t1, class t2>
void priorityQ<t1, t2>::update(const t1& k, const t2& p)
{
  //set the properity of the key to p
  //make sure the minBinHeap is still a min heap
  for(int i = 1; i < binMinHeap.size(); i++){
    if(binMinHeap[i].key == k){
      binMinHeap[i].priority = p;
      bubbleUp(i);
      bubbleDown(i);
      break;
    }
  }
}

template <class t1, class t2>
bool priorityQ<t1, t2>::isEmpty() const
{
	//return true if the vector is empty or is only element[0]
  //return false otherwise
  if(binMinHeap.size() == 1){
    return true;
  }
  return false;
}

//return the size of the vector - 1
template <class t1, class t2>
size_t priorityQ<t1, t2>::getSize() const
{
  return binMinHeap.size() - 1;
}

template <class t1, class t2>
void priorityQ<t1, t2>::bubbleUp(size_t index)
{
	//bubbles up an element at index and continue until parent priority is smaller or equal 
  //or once we reach the root

  if(index == 1){
    return;
  }

  int parent = index  / 2;  //check its parent

  if(binMinHeap[parent].priority > binMinHeap[index].priority){
    //swap and bubble up
    swap(binMinHeap[parent], binMinHeap[index]);
    bubbleUp(parent);
  }
  
}

template <class t1, class t2>
void priorityQ<t1, t2>::bubbleDown(size_t index)
{
	//bubbles down the element[index] with its smaller child, and continues until the parent is less than or equal to both children or a leaf is reached

  //bubbles up an element at index and continue until parent priority is smaller or equal
  //or once we reach the root
  size_t left = index * 2;
  size_t right = index * 2 + 1;
  size_t smallest = index;

  if (left < binMinHeap.size() && binMinHeap[left].priority < binMinHeap[smallest].priority)
      smallest = left;

  if (right < binMinHeap.size() && binMinHeap[right].priority < binMinHeap[smallest].priority)
      smallest = right;

  if (smallest != index) {
      swap(binMinHeap[index], binMinHeap[smallest]);
      bubbleDown(smallest);
  }
}
