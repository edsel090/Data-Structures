/*
    Name: Edsel Hernandez, 5007568301, 1001 , 5
    Description: Like the unordered_map, but instead we are using vectors 
    Input: the command line arguments
    Output: suggest words for the misspelled words
*/
#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;



//function to print out the recommended words
void print_recommended(vector<string>& dictionary, vector<string>& object) {
    int count = 0;//to check if there are any suggested words

  //loop through the object vector and dictionary vector
    for (int i = 0; i < object.size(); i++){
      for(int j = 0; j < dictionary.size(); j++){
        //if the object[i] is equal to dictionary[j] than print out the object[i]
        if(object[i] == dictionary[j]){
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
  }
    //if the count is 0 than print out no suggestions
    // it means the first if statement never got executed
    cout<<endl;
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
    ifstream inputFile(argv[1]);  //dictionary file
    vector<string> dictionary;  //dictionary vector
    string word;

    //read in the dictionary file and push it into the dictionary vector
    while(inputFile >> word){ 
        //convert the word to uppercase
        transform(word.begin(), word.end(), word.begin(), ::toupper);
        dictionary.push_back(word);
    }


    ifstream readFile(argv[2]);  //file to be read
    string value;
    vector<string> noCopy;  //vector to store the words that are misspelled and not printed again
    vector<string> object;  //vector to store the words that are suggested


    //read the file
    while(readFile >> value){
      //convert the word to uppercase
        transform(value.begin(), value.end(), value.begin(), ::toupper);

        //check if the word is in the dictionary
        bool found = false;
        for(int i = 0; i < dictionary.size(); i++){
          if(value == dictionary[i]){
            found = true;  //if the word is found, set found to true
          }
        }//end of for loop
      
      //if the word is not found, check if it is in the noCopy vector
      if (!found) {
        //check if the word is in the noCopy vector
        bool noCopyFound = false;
        for (int i = 0; i < noCopy.size(); i++) {
            if (value == noCopy[i]) {
                  noCopyFound = true;
                break;
            }
        }
        //if the word is not in the noCopy vector, print it out and add it to the noCopy vector
        if (!noCopyFound) {
            noCopy.push_back(value);

           //print out the misspelled word
            cout << value << " is misspelled" << endl;
            //print out the suggested words
            sublist(object, value);
            sort(object.begin(), object.end());
            print_recommended(dictionary, object);
            //clear the object for the next word
            object.clear();
        }
    }//end of if !found
}//end of while loop

  return 0;
}

