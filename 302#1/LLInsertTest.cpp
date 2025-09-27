#include "LL.h"
#include <iostream>
#include <string>
using namespace std;

int main()
{
	LL<string> gears;
	LL<string> newGears;
	LL<string>::Iterator nil;

	gears.push_back("Marcus");
	gears.push_front("Dom");
	gears.push_back("Cole");
	gears.push_front("Baird");

	newGears.push_front("Kait");
	newGears.push_back("JD");
	newGears.push_front("Del");
	newGears.push_back("Reyna");

	cout << "Original gears" << endl;
	cout << "----------------------" << endl;

	for (auto it = gears.begin(); it != nil; it++)
		cout << *it << " ";

	cout << endl;

	for (auto it = gears.end(); it != nil; it--)
		cout << *it << " ";

	cout << endl << endl;

	cout << "Next gen gears" << endl;
	cout << "----------------------" << endl;

	for (auto it = newGears.begin(); it != nil; it++)
		cout << *it << " ";

	cout << endl;

	for (auto it = newGears.end(); it != nil; it--)
		cout << *it << " ";

	cout << endl;

	return 0;
}