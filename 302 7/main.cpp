/*
		Name: Edsel Hernandez, 5007568301, 1001 , 6
		Description: Too long to explain, but we are using the hashMap to store the bank information.
		Input: the file name and csv file
		Output: a long list of transactions
*/
#include "hashMap.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;
struct bankType
{
	struct transactionType
	{
		transactionType(bool t, double a)
		{
			type = t;
			amount = a;
		}

		bool type;
		double amount;
	};

	bankType(std::string first, std::string last, std::string acctNo,
		double balance,unsigned int pin)
	{
		name = last + ", " + first;
		this->balance = balance;
		this->pin = pin;
		this->acctNo = acctNo;
		locked = false;
	}

	bankType()
	{
		name = "";
		balance = 0;
		pin = 0;
		locked = false;
	}

	std::string name;
	std::string acctNo;
	double balance;
	unsigned int pin;
	bool locked;
	std::vector<transactionType> transactions;
};

int main(int args, char * argv[])
{
	//address(string) => bankMap(umap) => acctNo(string) => bankType
	hashMap< std::string, hashMap< std::string, bankType > > bank;
	hashMap<std::string, bool> locations;

	//a vector to store the 4 digits of the account number
	vector<string> last4Digits;
	std::ifstream infile(argv[1]);
	std::string line;

	//read the file by getLine
	getline(infile,line);
		while(getline(infile,line)){
			//varibles to stare the data
			string first,last,address,acctNo;
			double balance;
			unsigned int pin;

			
			//check for empty lines
			if (line.empty()) {
				continue;
			}

		
		//get the first name
		first = line.substr(0,line.find(","));
		line.erase(0,line.find(",")+1);

		//get the last name
		last = line.substr(0,line.find(","));
		line.erase(0,line.find(",")+1);
		
		//get the address
		address = line.substr(0,line.find(","));
		line.erase(0,line.find(",")+1);
		//make the address lowercase
		transform(address.begin(), address.end(), address.begin(),::toupper);
			
		//get the account number
		acctNo = line.substr(0,line.find(","));
		line.erase(0,line.find(",")+1);

		//get the balance via temp variable
		string temp = line.substr(0,line.find(","));
		line.erase(0,line.find(",")+1);

		//get the pin via temp variable
		string temp2 = line.substr(0,line.find(","));
		line.erase(0,line.find(",")+1);

		//convert the temp variables to double and int
		balance = std::stod(temp);
		pin = std::stoi(temp2);

		//last 4 digits of the account number
		string acctNoLast4 = acctNo.substr(acctNo.length() - 4);
		//insert the address into the hashMap
		locations[address] = true;
		//set the data into the bank hashMap
		bank[address][acctNoLast4] = bankType(first,last,acctNo,balance,pin);
	}


	
	bool program = true;
	string getLocation;
//step 14 is asking to restart the program or exit completely
	while(program){
		//step 1, ask user for location
		cout<<endl;
		cout<<"Please enter bank branch location: ";
		//use getline to get the location, cin stops at white spaces
		getline(cin >> ws, getLocation); // supports 2 words locations
		cout<<getLocation;
		//make the location lowercase
		transform(getLocation.begin(), getLocation.end(), getLocation.begin(),::toupper);
		cout<<endl;
		if(locations[getLocation] != true){
			//step 2 if the location is not found, print error message and ask if they want to continue
			cout<<"Bank branch not found"<<endl;

			//write the step 14 code here
			cout<<"Continue? (Y/N): ";
			char choice;
			cin>>choice;
			cout<<choice;
			
			if(choice == 'Y'|| choice == 'y'){
				//restart the program
				continue;
			}else if(choice == 'N'|| choice == 'n'){
				//exit the program
				program = false;
				break;
			}else{
				//if the user enters anything other than y or n, print error message and go back the program
				cout<<"Invalid choice"<<endl;
				continue;
			}
		}

		//step 3 
		cout<<endl;
		string getAcctNo;
		cout<<"Enter last 4 digits of account: ";
		cin>>getAcctNo;
		cout<<getAcctNo;
		cout<<endl;
		//we have to compare the last 4 digits of account number to the full account number
			if (bank[getLocation][getAcctNo].name == "") {
					cout << "Account not found" << endl;
					// step 14
					cout << "Continue? (Y/N): ";
					char choice;
					cin >> choice;
				cout<<choice;
				cout<<endl;
					if (choice == 'Y' || choice == 'y') {
							continue;
					} else {
							program = false;
							break;
					}
		}else if(bank[getLocation][getAcctNo].locked == true){
			cout<<"Account has a lock"<<endl;
			//write the step 14 
			cout<<"Continue? (Y/N): ";
				char choice;
				cin>>choice;
				cout<<choice;
				cout<<endl;
				if(choice == 'Y'|| choice == 'y'){
					continue;
				}else if(choice == 'N'|| choice == 'n'){
					program = false;
					break;
				}
			}
		


		//step 5
		//we get the pin and have user input with 3 attempts
		int getPin;
		int count = 3;
		cout<<endl;
		//loop until the user enters the correct pin or the count is 0
		while (count>0){
			cout<<"Enter a pin: ";
			cin>>getPin;
			cout<<getPin;
			cout<<endl;
			cout<<endl;
			//step 6
			//if the pin is incorrect, print error message and decrement the count
			if(getPin != bank[getLocation][getAcctNo].pin){
				count--;
				cout<<"Invalid Pin"<<endl;
				cout<<endl;
			}else{
				break;
			}
			
		}
		
		//step 7
		//if the count is 0, print error message and lock the account
		if(count == 0){
			cout<<"3 failed login attempts, account is now locked"<<endl;
			bank[getLocation][getAcctNo].locked = true;
			//write the step 14
			cout<<endl;
			cout<<"Continue? (Y/N): ";
			char choice;
			cin>>choice;
			cout<<choice;
			cout<<endl;
			if(choice == 'Y'|| choice == 'y'){
				continue;
			}else if(choice == 'N'|| choice == 'n'){
				program = false;
				break;
			}
		}

		//if all these test passed, we can get started with the transactions

		char transaction;
		bool transactionLoop = true;
		cout<<endl;
		//while loop seperate for the transaction loop
		while(transactionLoop){
			cout<<"(D)eposit"<<endl;
			cout<<"(W)ithdrawal"<<endl;
			cout<<"(V)iew account"<<endl;
			cout<<"(E)xit account" <<endl;
			cout<<"Enter choice: ";
			cin>>transaction;
			cout<<transaction;
			cout<<endl;
			//select the transaction type
			//step 9
			cout<<endl;
			//if the char is 'D' we add money to the balance
			if(transaction == 'D'|| transaction == 'd'){
				//ask user for the amount to deposit
				double deposit;
				cout<<"Enter deposit amount: ";
				cin>>deposit;
				cout<<fixed<<setprecision(2);
				cout<<deposit<<endl;

				//add the deposit to the balance
				bank[getLocation][getAcctNo].balance += deposit;
				cout<<endl;

				//add the transaction to the vector to store its history
				bank[getLocation][getAcctNo].transactions.push_back(bankType::transactionType(true, deposit));
				continue; //go back to the top of the loop
			}

			//step 10
			cout<<endl;
			//if the char is 'W' we subtract money from the balance
			if(transaction == 'W'|| transaction == 'w'){
				//ask user for the amount to withdraw
				double withdraw;
				cout<<"Enter withdrawal amount: ";
				cin>>withdraw;
				cout<<fixed<<setprecision(2);
				cout<<withdraw;
					cout<<endl;
				//check if the withdraw amount is greater than the balance
				if(withdraw > bank[getLocation][getAcctNo].balance){
					cout<<"Not enough funds to make transaction"<<endl;
					continue; //go back to the top of the loop
				}

				bank[getLocation][getAcctNo].balance -= withdraw;
				//add the transaction to the vector to store its history
				bank[getLocation][getAcctNo].transactions.push_back(bankType::transactionType(false, withdraw));
				continue; //go back to the top of the loop
			}
		
			//step 11
			cout<<endl;
			//if the char is 'V' we view the account
			if(transaction == 'V'|| transaction == 'v'){
				//print the account number, name, and balance
				cout<<"Name: "<<bank[getLocation][getAcctNo].name<<endl;
				cout<<fixed<<setprecision(2);
				cout<<"Balance: $"<<bank[getLocation][getAcctNo].balance<<endl;
				//only print the transactions if there are any
				if(bank[getLocation][getAcctNo].transactions.size() == 0){
					cout<<endl;
					cout<<"No transactions"<<endl;
					continue; //go back to the top of the loop
				}

				//list the transaction
				cout<<"List of transactions"<<endl;
				for(int i = 0; i < bank[getLocation][getAcctNo].transactions.size(); i++){
					if(bank[getLocation][getAcctNo].transactions[i].type == true){
						cout<<"Deposit amount $"<<bank[getLocation][getAcctNo].transactions[i].amount<<endl;
					}
					if(bank[getLocation][getAcctNo].transactions[i].type == false){
						cout<<"Withdrawal amount $"<<bank[getLocation][getAcctNo].transactions[i].amount<<endl;
					}
				}
				continue; //go back to the top of the loop
				}
				cout<<endl;

			//step 12
			//go back to the beginning or end it entire code
			if(transaction == 'E'|| transaction == 'e'){
				cout<<"Continue? (Y/N): ";
				char choice;
				cin>>choice;
				cout<<choice;
				if(choice == 'Y'|| choice == 'y'){
					//go back to the very top of the entire program
					transactionLoop = false;
					continue;
				}else if(choice == 'N'|| choice == 'n'){
					program = false;
					transactionLoop = false;
					//exit the program
					break;
				}
			}

			//if any of these aren't process than invalid transaction
			cout<<"Invalid choice"<<endl;
			continue;
		}
	}
	return 0;
}