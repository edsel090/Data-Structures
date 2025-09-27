/*
    Name: Edsel Hernandez, 5007568301, 1001, 3
    Description: We use insertion sort but with iterator!!!! because jim hates us
    Input: the linux thingy
    Output: the sorted list
*/
#include "LL.h"
#include <iostream>
using namespace std;

void insertionSort(LL<int>& list, int n) {
    // Start from the second element
    LL<int>::Iterator i = list.begin();
    LL<int>::Iterator nil;
    i++;
    while (i != list.end()){
    //we get the key
    LL<int>::Iterator key = i;
    LL<int>::Iterator j = i;
      j--;
    //we loop to the front
      while(j != nil && *j > *key){
        j--;
      }
      //get the node by splicing it out
      list.spliceOut(key);
      //than insert that splice next to a j
      list.insertion(j, key);
      i++;
    }
  }

int main() {
    LL<int> list;
    int input = 0;
    
    // Read input values
    while(cin >> input) {
        list.push_back(input);
    }
    
    // Print initial list size
    int n = list.getSize();
    
    // Sort the list
    insertionSort(list,n);
    
    // Print the sorted list
    LL<int>::Iterator nil;
    auto it = list.begin();
    while(it != nil) {
        cout << *it << endl;
        ++it;
    }

    return 0;
}