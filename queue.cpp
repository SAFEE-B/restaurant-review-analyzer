#include<iostream>
using namespace std;

class Node{
    public:
    int x;
    Node(int y){
        y=x;
    }
    Node*next;
    Node*prev;
};


class LL{
    Node*head;
    public:
    LL(){
        head=nullptr;
    }
    void push(int x){
        if(head==nullptr){
            Node*current=new Node(x);
            current->next=current;
            current->prev=current;
            head=current;
        }
        else{
        Node*current=new Node(x);
        current->next=head->next;
        current->prev=head;
        head->next=current;
        current->next->prev=current;
        }
    }
    void next(){
        head=head->next;
    }
    void prev(){
        head=head->prev;
    }
    void print(){
        Node*currentPtr=head;
        Node*first=head;
        while(currentPtr->next!=head){
            cout<<currentPtr->x<<" ";
        }

    }


}




int main(){


}