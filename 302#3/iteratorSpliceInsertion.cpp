#include "LL.h"
#include <string>
#include <iostream>
using namespace std;

void printList(LL<string>&, bool);

int main()
{
	LL<string> list;

	list.push_back("Bart");
	list.push_back("Lisa");
	list.push_back("Marge");
	list.push_back("Homer");
	list.push_back("Maggie");

	printList(list, true);
	printList(list, false);

	cout << endl;

	LL<string>::Iterator i, j, k;

	i = j = list.begin();
	j++;
	j++;
	j++;

	i++;

	k = list.spliceOut(j);

	cout << "Spliced out " << *k << endl;

	list.insertion(i, k);

	printList(list, true);
	printList(list, false);

	cout << endl;

	j = list.end();

	k = list.spliceOut(j);

	cout << "Spliced out " << *k << endl;

	i = --list.begin();

	list.insertion(i, k);

	printList(list, true);
	printList(list, false);

	j = list.end();

	k = list.spliceOut(j);

	cout << endl;

	cout << "Spliced out " << *k << endl;

	i = list.begin();

	list.insertion(i, k);

	printList(list, true);
	printList(list, false);

	return 0;
}

void printList(LL<string>& list, bool direction)
{
	LL<string>::Iterator nil;

	for (auto it = (direction ? list.begin() : list.end());
		it != nil; it = (direction) ? ++it : --it)
	{
		cout << *it << " ";
	}

	cout << endl;
	return;
}