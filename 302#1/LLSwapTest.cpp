#include "LL.h"
#include <iostream>
#include <string>
using namespace std;

void output(LL<string>&, bool);

int main()
{
	LL<string> gears;
	LL<string>::Iterator i, j;


	gears.push_back("Anya");
	gears.push_back("Marcus");
	gears.push_back("Cole");
	gears.push_back("Tai");
	gears.push_back("Dom");

	cout << "Intial List" << endl;

	output(gears, true);
	output(gears, false);

	cout << endl;

	i = gears.begin();
	i++;
	i++;
	j = i;
	j++;

	cout << "Swapping " << *i << " with " << *j << endl;

	gears.swapNodes(i, j);

	cout << "New positions " << *i << " " << *j << endl;

	cout << endl;

	output(gears, true);
	output(gears, false);

	cout << endl;

	i = j = gears.begin();
	j++;

	cout << "Swapping " << *i << " with " << *j << endl;

	gears.swapNodes(i, j);

	cout << "New positions " << *i << " " << *j << endl;

	cout << endl;

	output(gears, true);
	output(gears, false);

	cout << endl;

	i = j = gears.end();
	i--;

	cout << "Swapping " << *i << " with " << *j << endl;

	gears.swapNodes(i, j);

	cout << "New positions " << *i << " " << *j << endl;

	cout << endl;

	output(gears, true);
	output(gears, false);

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