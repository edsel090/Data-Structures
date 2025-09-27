
#include <fstream>
#include <iostream>
#include <iomanip>
#include <unordered_map>
#include <list>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

//given function from pdf
bool dfs (string jillsLocation , string roomNeedToReach ,
int jillsHealth , unordered_map <string , list <string > > rpdMap ,
unordered_map < string , string > & predecessor ,
unordered_map < string , int > & healthInRoom ,
unordered_map < string , int > nemesisLocations ){

  //if not, than apply the debuff or buff from nemisis room
  if (healthInRoom.find(jillsLocation) != healthInRoom.end() &&
      healthInRoom[jillsLocation] <= jillsHealth) {
      return false;
  }
  //check if the room has a nemesis
  if(nemesisLocations.find(jillsLocation) != nemesisLocations.end()){
    jillsHealth -= nemesisLocations[jillsLocation];
  }

  //return false if jills health is 0 or less
  if(jillsHealth <= 0){
    return false;
  }

  healthInRoom[jillsLocation] = jillsHealth;  //save the health in the room

  //check if we have reached the roomNeedToReach
  if(jillsLocation == roomNeedToReach){
    //if not, return false and find different path
    return true;
  }
  //check for everyroom
  for(auto i : rpdMap[jillsLocation]){
    //DFS to the next room
    if(dfs(i, roomNeedToReach, jillsHealth, rpdMap, predecessor, healthInRoom, nemesisLocations)){
      predecessor[i] = jillsLocation;
      return true;
    }
  }
  return false;
  }



int main(int args, char * argv[]){
    //provided variables from pdf
    unordered_map< string, list<string> > rpdMap;
    unordered_map< string, int > nemesisLocations;
    unordered_map< string, string > predecessor;
    unordered_map< string, int > healthInRoom;  //basically a visited list lol
    //we have to open file 
    string rpdFile = argv[1];
    ifstream file(rpdFile);

    //read the file and insert the data into the priority queue
    string from;
    string destination;
    while(file>>from>>destination){
        rpdMap[from].push_back(destination);
    }

    //open nemesis file
    string nemesisFile = argv[2];
    ifstream file2(nemesisFile);

    string nemesisL;
    int health;
    while(file2>>nemesisL>>health){
        nemesisLocations[nemesisL] = health;
    }


  string jillsLocation = "WestStairway1F";  //tells us where jill is, start with weststairway1f
  string roomNeedToReach = "Courtyard";    //tells us where jill needs to reach
  int jillsHealth = 20;//how much health when entering the room, start at 20

  //if true, we found a path from jillsLocation to roomNeedToReach
  //if false, go back to predeccor node and resume a different path
  predecessor["MainHall1F"] = "Courtyard";
  if(dfs(jillsLocation, roomNeedToReach, jillsHealth, rpdMap, predecessor, healthInRoom, nemesisLocations)){
    //print the path we took via predecessor
    cout << "Path:";
    cout<<"WestStairway1F -> ";
    for(auto i : predecessor){
      //courtyard is the last room, so we dont need to print the arrow
      if(i.first == "Courtyard"){
        cout<<"Courtyard"<<endl;
        break;
      }
      cout<<i.first<<" -> ";
    }
    //print the victory message
    cout<<"Somehow... I'm still alive..."<<endl;
  }else{
    cout<<"STARS!!!"<<endl;
  }

  return 0;
}