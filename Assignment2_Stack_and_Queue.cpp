// Assignment2_Stack_and_Queue.cpp : This file contains the 'main' function. Program execution begins and ends there.
//In this code I will be using stack to play the messages back in reverse (conversation 
// doesn't make sense) but with Queue messages will enter the way they were sent  making
//conversation flow naturally
#include <iostream>
#include <string> //Helps ensure strings work correctly
using namespace std;

struct Node {
    string data; //Will hold message
    Node* next; //Pointer to next node
};
//create a class for linked list
class linkedList {
protected:
    Node* head =nullptr;
    Node* tail =nullptr;
public:
    //Function to see if it's true it is empty
    bool isEmpty() {
        return head == nullptr;
    }
    //Function that will insert message at the end
    void insertAtEnd(string message) {
        Node* newNode = new Node{ message, nullptr };
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
    }
    //Function that will display
    void display() {
        Node* current = head;
        while (current != nullptr) {
            cout << current->data << endl;
            current = current->next;
        }
    }
};
//Create a stack class
class Stack : public linkedList {
public:
    //function that will push messages
    void push(string message) {
        Node* newNode = new Node{ message, head };
        head = newNode;
        if (tail == nullptr) {
            tail = head;
        }
    }
    string pop() {
        if (head == nullptr) {
            return "Stack is empty";
        }
        Node* temp = head;
        string value = temp->data;
        head = head->next;
        delete temp;

        if (head == nullptr)
            tail = nullptr;
            return value;
    }
};

//This will be the queue class
class Queue : public linkedList {
public:
    void enqueue(string message) {
        insertAtEnd(message);
    }
    string dequeue() {
        if (isEmpty())
            return "Queue is empty";
        Node* temp = head;
        string value = temp->data;
        head = head->next;
        delete temp;
        if (head == nullptr) {
            tail = nullptr;
        }
        return value;
    }
};

int main()
{
    Stack stackMessages;
    Queue queueMessages;

    //These are the simulated messages
    string messages[8] = {
        "Person1: Hello",
        "Person2: Yooo, what's up?",
        "Person1: Nothing much, just working on homework",
        "Person2: That's cool...What you working on now?",
        "Person1: I'm currently writing a code for an assignment",
        "Person2: Ahhh cool what language are you using?",
        "Person1: I'm using C++",
        "Person2: Nice"
    };

    //This will load the messages
    for (int i = 0; i < 8; i++) {
        stackMessages.push(messages[i]);
        queueMessages.enqueue(messages[i]);
    }

    int choice;
    do {
        cout << "\n======MENU======\n";
        cout << "1. Display raw list (Queue)\n";
        cout << "2. Display playback (Stack and Queue)\n";
        cout << "3. Exit\n";
        cout << "Enter choice please: ";
        cin >> choice;
        cout << endl;

        switch (choice) {
        case 1:
            cout << "Messages in Queue Order:\n";
            queueMessages.display();
            break;
        case 2:
            cout << "Stack playback (Reverse Order):\n";
            while (!stackMessages.isEmpty()) {
                cout << stackMessages.pop() << endl;
            }
            cout << "\nQueue playback (Correct order):\n";
            while (!queueMessages.isEmpty()) {
                cout << queueMessages.dequeue() << endl;
            }
            break;
        case 3:
            cout << "Exiting Program.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 3);
    return 0;
}
