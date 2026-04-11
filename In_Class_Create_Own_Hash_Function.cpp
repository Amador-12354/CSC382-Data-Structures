// In_Class_Create_Own_Hash_Function.cpp : This file contains the 'main' function. Program execution begins and ends there.
//The hash function I decided to write is a shift and add manipulation function that will shift and add. I did some research about this function 
//and how it was inspired by the DJB2 algorithm.

#include <iostream>
using namespace std;

int shiftAddHash(string key, int tableSize) {
    unsigned int hash = 0;
    for (char c : key) { //Will shift hash left by 5 bits and add the new character
        hash = (hash << 5) + hash + c; //hash * 33 + c 
    }
    return hash % tableSize; //Compressed into a table size range
}

int main()
{
    const int table_Size = 101; //A prime number table size
    string keys[] = { "apple", "banana","grape","orange", "peach" };
    //string keys[] = { "hello", "name", "birthday" };
    //string keys[] = { "lion", "Monkey", "Tiger", "Wolf" };
    for (string k : keys) {
        cout << "Key: " << k << " -> Hash: " << shiftAddHash(k, table_Size) << endl;
    }
    return 0;
}
