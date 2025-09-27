/*
    Name: Edsel, 5007568301, 1001, 6
    Description: We learned about hash tables and how they work. We implemented a hash table with double hashing.
    Input: N/A
    Output: N/A
*/
#include "hashMap.h"
#include <string>
#include <cmath>
#include <algorithm>
using namespace std;
template <class t1, class t2>
hashMap<t1, t2>::hashMap(size_t initSize)
{
  //basic constructor
  items1 = 0;
  items2 = 0;
  table1.resize(initSize);
  table2.resize(initSize);
}

template <class t1, class t2>
t2& hashMap<t1, t2>::operator[](t1 key)
{
  //conditon to make the resize function not run in a loop
  static bool isResizing = false;
  //check if the load factor is greater than 20% for either tables
  if (!isResizing && (items1 >= table1.size() * 0.2 || items2 >= table2.size() * 0.2)) {
      isResizing = true;
      this->resize(table1.size() * 2);
      isResizing = false;
  }
    //get the index for both tables
    std::size_t index1 = hash1(key) % table1.size();
    std::size_t index2 = hash2(key) % table2.size();
    //our collistion counters
    int i1 = 0;
    int i2 = 0;

    //we have to loop, but what condtion? 
  while(true){

    //check if the key is equal to a blank
    if(table1[index1].key== t1()){
      //set the key to the key we are inserting
      table1[index1].key = key;
      //increment the items counter
      items1++;
      //return the value
      return table1[index1].value;
    }

    //check if the key is equal to the matching value
    if(table1[index1].key == key){
      return table1[index1].value;
    }

    //do the same for table2
    if(table2[index2].key== t1()){
      table2[index2].key = key;
      items2++;
      return table2[index2].value;
    }

    if(table2[index2].key == key){
      return table2[index2].value;
    }

    //collison
    i1++;
    i2++;

    //for a even iterations index 1
    if(i1 % 2 == 0){
      //add () to the index and collison value to all of these, a suggestion from the discord
      index1 = ((index1 + i1) * hash2(key)) % table1.size();
    }else{
      index1 = ((index1 + i1) * hash1(key)) % table1.size(); 
    }

    //for a odd iterations index 2
    if(i2 % 2 == 0){
      index2 = ((index1 + i1) * hash2(key)) % table1.size();
    }else{
      index2 = ((index1 + i1) * hash1(key)) % table1.size();
    }

  }

}

template <class t1, class t2>
void hashMap<t1, t2>::resize(std::size_t amount)
{
  //save the old table to temps
	vector<keyVal> temp1 = table1;
  vector<keyVal> temp2 = table2;

  //resize the table by the amount
  table1.clear();
  table2.clear();

  table1.resize(amount);
  table2.resize(amount);
  //reset the items counter
  items1 = 0;
  items2 = 0;

  //loop through the temp table and rehash them to the appropriate index
  // Reinsert elements using (*this)[key]
  //loop through the temp table and rehash them to the appropriate index
  for(int i = 0; i < temp1.size(); i++){
    //check if the key is not equal to a blank
    if(temp1[i].key != t1()){
      //rehash the key and insert it into the table1
      (*this)[temp1[i].key] = temp1[i].value;  
    }
  }

  for(int i = 0; i < temp2.size(); i++){
    //check if the key is not equal to a blank
    if(temp2[i].key != t1()){
      //rehash the key and insert it into the table2
      (*this)[temp2[i].key] = temp2[i].value;  
    }
  }
}

template <class t1, class t2>
std::size_t hashMap<t1, t2>::hash1(std::string key)
{
  //this takes the key and converts it to a hash value
  int hashValue = 0;
	for(int i = 0; i< key.length(); i++){
    //value = 'a' * 10^i + 'b' * 10^(i+1) + 'c' * 10^(i+2) + ...
    hashValue += key[i]* pow(10,i);
  }
  //return the hash value for hash1
  return hashValue;
}

template <class t1, class t2>
std::size_t hashMap<t1, t2>::hash2(std::string key)
{
  //this takes the key and converts it to a hash value but in reverse order
	int hashValue = 0;
  string temp = key;
  //reverse the string
  //rever
  reverse(temp.begin(), temp.end());
  //value = 'c' * 10^i + 'b' * 10^(i+1) + 'a' * 10^(i+2) + ...
  for(int i = 0; i< temp.length(); i++){
    hashValue += temp[i]* pow(10,i);
  }
  //return the hash value for hash2
  return hashValue;
}
