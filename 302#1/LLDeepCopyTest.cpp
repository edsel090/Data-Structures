#include "LL.h"
#include <iostream>
#include <string>
using namespace std;

void output(LL<string>&, bool);

int main()
{
	
	LL<string> gears;

	gears.push_back("Marcus");
	gears.push_back("Dom");
	gears.push_back("Cole");

	LL<string> gears2(gears);

	gears2.push_front("BenCarmine");
	gears2.push_back("Dizzy");

	gears.push_front("Baird");

	output(gears, true);
	output(gears, false);

	cout << endl;

	output(gears2, true);
	output(gears2, false);

	cout << endl;

	LL<string> gears3;

	gears3 = gears = gears2;

	gears3.push_front("Anya");
	gears3.push_back("Sam");

	gears.push_front("AnthonyCarmine");
	gears2.push_front("ChairmanPrescott");

	output(gears, true);
	output(gears, false);

	cout << endl;

	output(gears2, true);
	output(gears2, false);

	cout << endl;

	output(gears3, true);
	output(gears3, false);


	return 0;
}

void output(LL<string>& l, bool direction)
{
	LL<string>::Iterator nil;

	for (auto it = direction ? l.begin() : l.end(); 
		it != nil; it = direction ? it++ : it--)
	{
		cout << *it << " ";
	}

	cout << endl;

	return;
}