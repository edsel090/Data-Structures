/*
		Name: Edsel, 5007568301, 1001, 7
		Description: we predict the stock market by using a priority queue to store the stocks and their prices.
		Input: N/A
		Output: N/A
*/
#include "priorityQ.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <unordered_map>
using namespace std;

int main(int args, char * argv[])
{
	cout << fixed << setprecision(2);

	priorityQ<string, double> stocks;
	string fileName = argv[1];
	ifstream file(fileName);
	//read the file and insert the data into the priority queue
	string stockName;
	while(file >> stockName){
		stocks.push_back(stockName, 0.0);
	}

	//read the second file to get names and prices, use the update function to update the price
	//we will loop the stock depending on the days simulated
	int days = stoi(argv[3]);	//get the number of days
	int money = stoi(argv[4]);	//get the amount of money
	string name;
	double price;
	unordered_map<string, double> portfolio;
	string fileName2 = argv[2];
	ifstream file2(fileName2);
	int count = 0;	//get the first 18 lines of the file
	for(int i = 0; i < days; i++){
		cout<<"Day "<<i+1<<endl;
		cout<<"Current funds: $"<<money<<endl;
		
		int count = 0;	//get the first 18 lines of the file
		while(file2 >> name >> price){
			if(count == 18){
				break;
			}
			stocks.update(name, price);
			count++;
		}
		
		//we purchase the cheapest stock until PQ is emptpy
		//or we use 25 percent of the money
		string getName; 
		double getPrice;
		double percentage = money * 0.25;
		double moneySpent = 0.0;
		while(!stocks.isEmpty() && moneySpent<percentage){
			getName = stocks.getRootKey();
			getPrice = stocks.getRootPriority();
			//check if we have enough money to buy the stock
			if(money < getPrice){
				//we break because the list is sorted, if we get that point
				//no more stocks can be bought
				break;
			}
		
			//we buy the stock
			cout<<"Stock "<<getName<<" bought at $ "<<getPrice<<" per share"<<endl;
			money -= getPrice;
			moneySpent += getPrice;
			portfolio[getName] = getPrice;
			stocks.pop_front();
		}

		cout<<endl;
		//read the next line to update the prices
		count = 0;
		while(count < 18 && file2 >> name >> price){

			if(portfolio.find(name) != portfolio.end()){
				
				double originalPrice = portfolio[name];
				double difference = price - originalPrice;
				money += price;
				if(difference >= 0){
				cout<<"Stock "<<name<<" went up in value by $ "<<difference<<" per share"<<endl;
				}else{
			cout<<"Stock "<<name<<" went down in value by $ "<<difference<<" per share"<<endl;
				}
			}
			stocks.push_back(name, price);
			count++;
		}

	}
	cout << fixed << setprecision(2);
	cout<<"Final funds: $"<<money<<endl;
	
	return 0;
}