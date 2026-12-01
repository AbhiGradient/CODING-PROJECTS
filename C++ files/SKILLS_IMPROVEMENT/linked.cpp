#include <iostream>
using namespace std;

struct node{
    int data;
    node* next;
};

int main(){

    node* head = new node;
    node* second = new node;
    
    head -> data = 10;
    head -> next = second;

    second -> data = 200;
    second -> next = nullptr;

    // cout << head -> data;
    // cout << second -> data;

    node* temp = head;
    while (temp != nullptr){
        cout << temp -> data << endl;
        temp = temp -> next;
    }


    return 0;
}