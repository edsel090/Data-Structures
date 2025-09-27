
/*
    Name: Edsel Hernandez, 5007568301, 1001, ASSIGNMENT_1
    Description: Sorting Linked LIst
    Input: input comes from the linux < ....
    it will input it for us
    Output: the sorted list 
*/
#include "LL.h"
#include <iostream>
using namespace std;

int main()
{
    //Read input file and populate the linked list
    LL<int> list;
    int input = 0;
    while (cin >> input){
        list.push_back(input);
    }

    //declare our Iterators
    LL<int>::Iterator nil;
    LL<int>::Iterator startOfList = list.begin();
    LL<int>::Iterator endOfList = list.end();
    bool swap = true;
    //advice from the discord to start off like this
    while(swap) {
        swap = false;

        // Forward pass
        for(auto it = startOfList; it != nil; ++it) {
            //it2 will be next to it
            auto it2 = it;
            ++it2;

            //if condtion is true, we swap nodes
            if(*it > *it2) {
                list.swapNodes(it, it2);
                swap = true;
            }
        }

        swap = false;

        // Backward pass
        for(auto it = endOfList; it != startOfList; --it) {
            //it2 will be next to it to the left
            auto it2 = it;
            --it2;
            //if condtion is true, we swap nodes
            if(*it2 < *it) {
                list.swapNodes(it, it2);
                swap = true;
            }
        }
    }

    // Print sorted list
    for(auto it = list.begin(); it != nil; ++it) {
        cout << *it << endl;
    }

    return 0;
}
