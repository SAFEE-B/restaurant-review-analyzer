#include<iostream>

using namespace std;

class Node{
    public:
    int x;
    Node(int y){
        x=y;
    }
    
    Node*next;
};

class Stack{
    Node*head;
    public:
    Stack(){
        head=nullptr;
    }
    void push(int s){
        if(head==nullptr){
            head=new Node(s);
            head->next=nullptr;
        }
        else{
            Node*currentPtr=new Node(s);
            currentPtr->next=head;
            head=currentPtr;
        }
    }
    void Print(){
        Node*current=head;
        while(current ){
            cout<<current->x<<" ";
            current=current->next;
        }
    }
};

int main(){
    Stack s1;
    s1.push(1);
    s1.push(2);
    s1.push(3);
    s1.Print();



}