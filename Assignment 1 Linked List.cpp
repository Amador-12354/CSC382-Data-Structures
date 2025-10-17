// Assignment 1 Linked List.cpp : This file contains the 'main' function. Program execution begins and ends there.
//Amador Leon
//10/1/2025
#include <iostream>
#include<string>
using namespace std;

struct Node {
    string songTitle;
    Node* next = nullptr;
    Node* prev = nullptr;
};

//Define a class for the music playlist
class Playlist {
private:
    Node* head;
    Node* tail;
    Node* current;
public:
    //Constructor
    Playlist() {
        head = nullptr;
        tail = nullptr;
        current = nullptr;
    }
    //Function will display the 20 songs
    void displayList() {
        Node* temp = head; //Declares and starts at head
        while (temp != nullptr){
            cout << temp->songTitle << endl;
        temp = temp->next;
        }
    }
    //Function that foes forward in the playlist
    void goForward() {
        if (current != nullptr && current->next != nullptr) {
            current = current->next;
            cout << "Now Playing: " << current->songTitle<<endl;
        }
        else {
            cout << "You have reached the end of the playlist!";
        }
    }
    //Function that goes back in playlist
    void goBackward() {
        if (current != nullptr && current->prev != nullptr) {
            current = current->prev;
            cout << "Now Playing: " << current->songTitle << endl;
        }
        else {
            cout << "You're at the start of the playlist.";
        }
    }
    //Function to add songs to list
    void addSong(string songTitle) {
        Node* newNode = new Node; //New node is created
        newNode->songTitle = songTitle;
        newNode->next = nullptr;
        newNode->prev = nullptr;

        if (head == nullptr) {
            head = tail = current = newNode;
        }
        else {
            tail->next = newNode; //This will link old tail to new node
            newNode->prev = tail; //This points new node back to old tail
            tail = newNode; //Will update tail to new node
        }
    }
    //Function will delete songs from playlist
    void deleteSong(string songTitle) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->songTitle == songTitle) {
                if (head == tail) {
                    head = tail = current = nullptr;
                }
                else if (temp == head) {
                    head = head->next;
                    if (head != nullptr) {
                        head->prev = nullptr;
                    }
                }
                else if (temp == tail) {
                    tail = tail->prev;
                    if (tail != nullptr) {
                        tail->next = nullptr;
                    }
                }
                else {
                    temp->prev->next = temp->next;
                    temp->next->prev = temp->prev;
                }
                if (current == temp) {
                    current = head;
                }
                delete temp;
                cout << "Song has been deleted." << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Song was not found." << endl;
    }
    //Function will find song in playlist
    void findSong(string songTitle) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->songTitle == songTitle) {
                current = temp;
                cout << "Now Playing: " << current->songTitle << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Song not found";
    }
};
//Function for main menu with instructions
static void startMenu() {
    cout << "============Playlist Menu============" << endl;
    cout << "1. Display Playlist" << endl;
    cout << "2. Go forward" << endl;
    cout << "3. Go Backward" << endl;
    cout << "4. Add a New Song" << endl;
    cout << "5. Delete a song from playlist" << endl;
    cout << "6. Find a Song" << endl;
    cout << "7. Exit" << endl;
}

int main()
{
    //create 20 songs
    Playlist p1;
    p1.addSong("Stargazing");
    p1.addSong("Only One");
    p1.addSong("Need Somebody");
    p1.addSong("Bout You");
    p1.addSong("Something bout you");
    p1.addSong("You're Special");
    p1.addSong("Nobody");
    p1.addSong("Bad Choices");
    p1.addSong("Power Over Me");
    p1.addSong("Drive By");
    p1.addSong("FML");
    p1.addSong("Smoke");
    p1.addSong("Worth It");
    p1.addSong("Gorgeous");
    p1.addSong("Die With A Smile");
    p1.addSong("Carry You Home");
    p1.addSong("Classic");
    p1.addSong("Cake By The Ocean");
    p1.addSong("Everyone Talks");
    p1.addSong("IDK");

    int choice;
    string title;
    do {
        startMenu();
        cout << "Choose an Option: ";
        cin >> choice;
        cin.ignore(); //Will flush any newline from input buffer

        switch (choice) {
        case 1:
            p1.displayList();
            break;
        case 2:
            p1.goForward();
            break;
        case 3:
            p1.goBackward();
            break;
        case 4:
            cout << "Enter song title you want to add: ";
            getline(cin, title);
            p1.addSong(title);
            break;
        case 5:
            cout << "Enter song title you want to delete: ";
            getline(cin, title);
            p1.deleteSong(title);
            break;
        case 6:
            cout << "Enter song title you are looking for: ";
            getline(cin, title);
            p1.findSong(title);
            break;
        case 7:
            cout << "Exiting program..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again :)" << endl;
        }
    } while (choice != 7); //Loop closes here
    return 0;
}

