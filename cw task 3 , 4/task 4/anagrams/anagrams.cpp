// anagrams.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include < string>
#include <algorithm>
using namespace std;

bool isAnagram(string a, string b) {
	if (a.length() != b.length()) {
		return false;
	}
	sort(a.begin(), a.end());
	sort(b.begin(), b.end());


	for (int i = 0; i < a.length(); i++) {
		if (a[i] != b[i]) {
			return false;
		}

	}
	return true;

}

int main()
{
	string a;
	string b;
	
	cout << "Enter first word: ";
	cin >> a;

	cout << "Enter second word: ";
	cin >> b;

	if (isAnagram(a, b)) {
		cout << "Are anagram";
	}
	else {
		cout << "They are not an anagram";
	}

}

