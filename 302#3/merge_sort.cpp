/*
    Name: Edsel Hernandez, 5007568301, 1001, 3
    Description: We use merge sort but with iterator!!!! because jim hates us
    Input: the linux thingy
    Output: the sorted list
*/
#include "LL.h"
#include <iostream>
using namespace std;

//function


LL<int> merge(LL<int>& leftList, LL<int>& rightList) {
    LL<int> mergeList;
//now we loop the list
    //we loop the size, when we use pop front. it dec the size inside function
    while(leftList.getSize() > 0 && rightList.getSize() > 0){
        //we compare the first element of the list
        LL<int>::Iterator i = leftList.pop_front();
        LL<int>::Iterator j = rightList.pop_front();

        if(*i < *j){
            mergeList.push_back(*i);
        }
    }
    //we put the remaing element in the list
    while(leftList.getSize()>0){
        LL<int>::Iterator i = leftList.pop_front();
        mergeList.push_back(*i);
    }
    //we put the remaing element in the list
    while(rightList.getSize()>0){
        LL<int>::Iterator i = rightList.pop_front();
        mergeList.push_back(*i);
    }
    return mergeList;
}


LL<int> mergeSort(LL<int>& list, LL<int>::Iterator front, LL<int>::Iterator back) {
    
    if (front == back) {
        return list;
    }
    //get the middle by dividing the list size
    int middle = list.getSize()/2;
    LL<int>::Iterator middleIterator = front;
    //loop to the middle
    for(int i = 0; i<middle;i++){
        middleIterator++;
    }
    //call the functions with middle. 
    LL<int>leftList = mergeSort(list, front, middleIterator);
    middleIterator++;
    //we ++ cuz the sort said mid+1. 
    LL<int>rightList = mergeSort(list, middleIterator,back);

    return merge(leftList, rightList);
    
}

int main()
{
  //poputle the list
  LL<int> list;
  int input = 0;
  while (cin >> input){
      list.push_back(input);
  }

  int n = list.getSize();
  //sort the list
LL<int>::Iterator i = list.begin();
LL<int>::Iterator j = list.end();
  mergeSort(list,i,j);

  //print the sorted list
  LL<int>::Iterator nil;
  auto it = list.begin();
  while (it != nil) {
      cout << *it << endl;
      ++it;
  }
}
