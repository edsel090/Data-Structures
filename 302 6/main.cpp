/*
		Name: Edsel Hernandez, 5007568301, 1001, 3
		Description: We are implementing huffman algorithm to compress a file
		or decompress.
		Input: USER INPUT
		Output: prints out the compressed file and the letters with its prefix code. 
*/
#include "binTree.h"
#include <iostream>
#include <list>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

//remove smallest element function, makes my main look pretty
void removeSmallest(vector<binTree*>& l, binTree*& smallest){
	int min = l[0]->getFrequency();
	int index = 0;
	smallest = l[0];
	for(int i = 0; i < l.size(); i++){
		if(l[i]->getFrequency() < min){
			min = l[i]->getFrequency();
			smallest = l[i];
			index = i;
		}
	}
	l.erase(l.begin() + index);

}




int main(int args, char * argv[])
{
	//open the file
	ifstream infile(argv[1]);
	
	std::vector<binTree*> forest;	//a list of roots
	std::vector<char> convertLetter;	//the list of chars
	int num;	//the number of char
	int freq;	//its frequency
	while(infile>>num>>freq){	//read in the number of char and its frequency
		char letter = static_cast<char>(num);	//convert the number to a char
		convertLetter.push_back(letter);	//add it to the list
		forest.push_back(new binTree(letter,freq));//create a root with its letter and frequency
	}

	//remove the smallest and second smallest from list
	//than we combine them and set them back into the tree
	while(forest.size() > 1){
		binTree* smallest;
		binTree* secondSmallest;
		removeSmallest(forest,smallest);
		removeSmallest(forest,secondSmallest);
		binTree* newTree = new binTree(smallest,secondSmallest);
		forest.push_back(newTree);
	}

	//he suggest to have a 2d vector to place the prefix code 
	//example:
	// "a" "010"
	// "b" "011"
	// "c" "100" 
	
	vector<vector<string>> prefix;	//create a 2d vector
	for(int i = 0; i < convertLetter.size(); i++){	
		string prefixCode = forest[0]->getPrefixCode(convertLetter[i]);	//get the prefix code string via function call
		string prefixLetter;
		prefixLetter = convertLetter[i];
		prefix.push_back({prefixLetter,prefixCode});//add the letter and prefix code to the vector {[letter][prefix]}
	}

	//if 2 command line arguments
	if(args == 2){
	//print out the letters.txt and what the letter maps too
		
	for(int i = 0; i < prefix.size(); i++){
		//skip that line and continue for no double prints
		if(prefix[i][0] == " "){
				cout<<"SPACE maps to " << prefix[i][1] << endl;
				continue;
		}
		//skip that line and continue for no double prints
		if(prefix[i][0] == "\n"){
				cout<<"RETURN maps to " << prefix[i][1] << endl;
			continue;
		}
		cout<<prefix[i][0] <<" maps to " << prefix[i][1] << endl;
	}
	//if 3 command line arguments, read the compress file
	}else if(args == 3){
		ifstream infile(argv[2]);
		char byte;
		
		string checkPrefixCode;//byte will get added onto the string
		while(infile>>byte){
			checkPrefixCode += byte;	//add the 0 and 1s to string
			for(int i = 0; i < prefix.size(); i++){
				if(prefix[i][1] == checkPrefixCode){	//check if the string matches any of the prefix code
					//if it does,than print out the letter
					cout<<prefix[i][0];
					//set string to "" and get a new set of 1s and 0s
					checkPrefixCode="";
				}
				//if not equal than the string isn't long enough to match any prefix code
			}
		}

		
	}
	return 0;
}
