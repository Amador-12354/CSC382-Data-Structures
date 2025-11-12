// Word_Frequency_Counter.cpp : This file contains the 'main' function. Program execution begins and ends there.
//This code will be a word frequency counter using std::map
#include <iostream>
#include <string>
#include <map>
#include <sstream> //Will be able to allow using istringstream
#include <cctype> //Needed for code to recognize tolower() function
using namespace std;

//Function will count words and return a map of frequencies
void countWords(map<string, int> &wordCount, const string &text) {
	istringstream iss(text);
	string word;

	while (iss >> word) {
		for (char& c : word) { //Converts each character to lowercase
			c = static_cast<char>(tolower(c)); //Ordered alphabetical
		}
		//Increment count for each word
		wordCount[word]++;
	}
}

//Function will display all the words and their frequiences
void displayResults(const map<string, int>& wordCount) {
	cout << "\nWord Frequencies: " << endl;
	for (const auto& pair : wordCount) {
		cout << pair.first << ": " << pair.second << endl;
	}
}

//This function will display the most frequent words
void displayMostFreqeunt(const map<string, int>& wordCount) {
	int maxFreq = 0;

	//Finds the max frequency
	for (const auto& pair : wordCount) {
		if (pair.second > maxFreq) {
			maxFreq = pair.second;
		}
	}
	cout << "\nMost Fequent Word(s): ";
	for (const auto& pair : wordCount) {
		if (pair.second == maxFreq) {
			cout << pair.first << " ";
		}
	}
	cout << "\nFrequency: " << maxFreq << endl;
}

int main()
{
	map<string, int> wordFrequencies;
	string line;

	cout << "Enter text: ";

	while (true) {
		getline(cin, line);

		//Will keep going till user types "done" or "exit"
		if (line == "done" || line == "exit") {
			break;
		}
		countWords(wordFrequencies, line);
	}

	//Will display results
	displayResults(wordFrequencies);
	displayMostFreqeunt(wordFrequencies);

	return 0;
}