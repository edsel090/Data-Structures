/*
    Name: Edsel Hernandez, 5007568301, 1001 , 5
    Description: We learned how to use unordered_map to create a dictionary
    Input: the command line arguments
    Output: suggest words for the misspelled words
*/
#include <unordered_map>
#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


void print_recommended(unordered_map<string, bool>& dictionary, vector<string>& object, string value) {
    int count = 0;//to check if there are any suggested words

    //loop through the object
    for (int i = 0; i < object.size(); i++){
        //if the object[i] is in the dictionary than print out the object[i]
        if(dictionary.find(object[i]) != dictionary.end()){
            //if count is 0 than print out suggested words, only once.
            if(count == 0){
                cout << "suggested words"<<endl;
            }
            cout << object[i] << endl;
            count++;
            //erase the element that was printed, so it doesn't get printed again
            object.erase(object.begin() + i);
        }
    }
    cout<<endl;
    //if the count is 0 than print out no suggestions
    // it means the first if statement never got executed
    if(count == 0){
        cout << "No suggestions" << endl;
    }
}

void sublist(vector<string>& object, string value){
    //print all the sublist possible of words by adding 
    //a-z in the following 
        for (char c = 'A'; c <= 'Z'; c++){
        string temp = value;

        //verify length to avoid any misprints
        if(temp.length() == value.length()){

        for(int i = 0; i < value.length(); i++){
            //replace each letter with a-z
            temp = value;
            temp[i] = c;
            object.push_back(temp);


            //add between each possible letter 
            temp = value;
            temp = value.substr(0, i) + c + value.substr(i);
            object.push_back(temp);
        }


        //add a-z infront of the letter
        temp = c + value;
        object.push_back(temp);
        //add a-z at the back of letter
        temp = value + c;
        object.push_back(temp);
        }
    }
}

int main(int argc, char *argv[]){
    
    ifstream inputFile(argv[1]);    //dictionary file
    unordered_map<string, bool> dictionary;    //dictionary unordered_map
    string word;

    //read in the dictionary file and push it into the dictionary unordered_map
    while(inputFile >> word){
        //convert the word to uppercase
        transform(word.begin(), word.end(), word.begin(),::toupper);
        dictionary[word] = true;
    }

    vector<string> object;    //vector to store the words that are suggested
    unordered_map<string, bool> noCopy;    //unordered_map to store the words that are misspelled and not printed again
    ifstream readFile(argv[2]);    //file to be read
    string value;

    //read the file
    while(readFile >> value){
        //convert the word to uppercase
        transform(value.begin(), value.end(), value.begin(),::toupper);
        //check if the word is in the dictionary or has been printed already
        if(dictionary.find(value)== dictionary.end() && noCopy.find(value) == noCopy.end()){
            //add the word to the noCopy unordered_map
            noCopy[value] = true;

            //print out the misspelled word
            cout<<value<< " is misspelled"<<endl;
            sublist(object, value);
            sort(object.begin(), object.end());
            print_recommended(dictionary, object,value);
            
            //clear the object for the next word
            object.clear();
        }
    }
        return 0;
}