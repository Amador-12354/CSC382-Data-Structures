// Assignment_3_Hash_Table.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <vector>
#include <cstdlib> //for rand() and srand() for random generator
#include<ctime> //For time()
#include <sstream>
using namespace std;

struct Registration {
    string name;
    string state;
    string email;
};

class HashTable {
private:
    int bucketCount;
    vector<vector<Registration>> buckets;
public:
    HashTable(int bucketCount) {
        this->bucketCount = bucketCount; //Will set the number of buckets
        buckets.resize(bucketCount); //Initializes the empty lists of the bucket count size
    }
    int hashFunction(const string& key) const {
        int sum = 0;
        for (char c : key) {
            sum += static_cast<int>(c);
        }
        return sum % bucketCount;
    }
    //This function is the insert registration
    void insert(const Registration& reg) {
        int index = hashFunction(reg.state);
        buckets[index].push_back(reg);
    }
    //Retrieve registration by name and state
    Registration* retrieve(const string& name, const string& state) {
        int index = hashFunction(state);
        for (auto& reg : buckets[index]) {
            if (reg.name == name) {
                return &reg;
            }
        }
        return nullptr; //When not found
    }
    //Print all stored registrations
    void printAll() {
        for (int i = 0; i < bucketCount; i++) {
            cout << "Bucket " << i << ":\n";
            for (auto& reg : buckets[i]) {
                cout << " " << reg.name << " - " << reg.state << " - " << reg.email << endl;
            }
        }
    }
};
//Function to generate a dataset of fake registrations
vector<Registration> generateDataset(int count) {
    vector<Registration> dataset;

    //Here all 50 US states for the random generator
    vector<string> states = {
        "Alabama", "Alaska", "Arizona", "Arkansas", "California", "Colorado", "Connecticut",
        "Delaware", "Florida", "Georgia", "Hawaii", "Idaho", "Illinois", "Indiana",
        "Iowa", "Kansas", "Kentucky", "Louisiana", "Maine", "Maryland", "Massachusetts",
        "Michigan", "Minnesota", "Mississippi", "Missouri", "Montana", "Nebraska",
        "Nevada", "New Hampshire", "New Jersey", "New Mexico", "New York", "North Carolina",
        "North Dakota", "Ohio", "Oklahoma", "Oregon", "Pennsylvania", "Rhode Island",
        "South Carolina", "South Dakota", "Tennessee", "Texas", "Utah", "Vermont",
        "Virginia", "Washington", "West Virginia", "Wisconsin", "Wyoming"
    };
    srand(time(0)); //Seed for the random generator

    for (int i = 1; i <= count; i++) {
        Registration reg;
        reg.name = "User" + to_string(i);
        reg.state = states[rand() % states.size()];
        reg.email = "user" + to_string(i) + "@example.com";
        dataset.push_back(reg);
    }
    return dataset;
}

int main()
{
    //Example test
  
    //Will generate dataset wih 1000 fake registrations
    vector<Registration> dataset = generateDataset(1000);

    //Will create hash table with 100 buckets
    HashTable table(100);

    //Insert all registrations
    for (const auto& reg : dataset) {
        table.insert(reg);
    }

    //Will print all contents of hash table
    table.printAll();

    //Test retrieval
    Registration randomReg = dataset[rand() % dataset.size()];
    Registration* found = table.retrieve(randomReg.name, randomReg.state);

    if (found != nullptr) {
        cout << "\nFound: " << found->name << " from " << found->state << endl;
    }
    else {
        cout << "\nRegistration not found." << endl;
    }

    return 0;
}