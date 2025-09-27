#include "LL.h"
#include <iostream>
using namespace std;

void printList(LL<string>&, bool);

int main()
{
	LL<string> list1, list2;

	list1.push_back("Spongebob");
	list1.push_back("Patrick");
	list1.push_back("Squidward");

	auto it = list1.pop_front();

	while (!list1.isEmpty())
	{
		cout << *it << " popped from list 1" << endl;

		list2.push_back(it);

		cout << "list 1" << endl;
		printList(list1, true);
		printList(list1, false);

		cout << endl;

		cout << "list 2" << endl;
		printList(list2, true);
		printList(list2, false);

		cout << endl;

		it = list1.pop_front();	
	}
	
	cout << *it << " popped from list 1" << endl;
	list2.push_back(it);

	cout << "list 1" << endl;
	printList(list1, true);
	printList(list1, false);

	cout << "list2" << endl;
	printList(list2, true);
	printList(list2, false);

	cout << endl;

	it = list2.pop_front();

	while (!list2.isEmpty())
	{
		cout << *it << " popped from list 2" << endl;

		list1.push_back(it);

		cout << "list 1" << endl;
		printList(list1, true);
		printList(list1, false);

		cout << endl;

		cout << "list 2" << endl;
		printList(list2, true);
		printList(list2, false);

		cout << endl;

		it = list2.pop_front();	
	}

	cout << *it << " popped from list 2" << endl;
	list1.push_back(it);

	cout << "list 1" << endl;
	printList(list1, true);
	printList(list1, false);

	cout << endl;

	cout << "list2" << endl;
	printList(list2, true);
	printList(list2, false);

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