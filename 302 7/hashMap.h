#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>

#ifndef HASH_MAP_H
#define HASH_MAP_H

template <class t1, class t2>
class hashMap
{
private:
	struct keyVal
	{
		keyVal()
		{
			key = t1();
			value = t2();
		}

		t1 key;
		t2 value;
	};

	void resize(std::size_t);

	std::size_t hash1(std::string);
	std::size_t hash2(std::string);

	std::vector<keyVal> table1;
	std::vector<keyVal> table2;

	std::size_t items1;
	std::size_t items2;

public:
	hashMap(size_t = 10);
	t2& operator[](t1);
};

#include "hashMap.cpp"

#endif