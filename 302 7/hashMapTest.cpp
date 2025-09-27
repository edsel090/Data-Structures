#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include "hashMap.h"
using namespace std;

int main()
{
	hashMap<string, int> people;
	vector<string> names = { "Alice", "Bob", "Tim",
		"Sue", "Kim", "Sal", "Joy", "Sky", "Sam" };

	for (auto name : names)
	{
		int n = rand() % 100 + 1;

		cout << "Inserting: (" << name;
		cout << ", " << n << ")" << endl; 

		people[name] = n;
	}

	cout << endl << "Contents of map" << endl;

	for (auto name : names)
	{
		cout << "people[\"" << name << "\"] = ";
		cout << people[name] << endl;
	}

	return 0;

}