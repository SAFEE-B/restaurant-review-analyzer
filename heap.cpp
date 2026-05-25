#include<iostream>

using namespace std;

class Heap{
    int arr[10];
    int size=10;
    public:
    Heap(){
        for(int a=0;a<10;a++){
            arr[0]=0;
        }
    }
        void insert(int x){
            if(arr[0]>=size-1){
                cout<<"arr is full"<<endl;
                return;
            }
            arr[0]=arr[0]+1;
            arr[arr[0]]=x;
            int i=arr[0];
            while(i/2!=0&&arr[i]>arr[i/2]){
                int temp=arr[i];
                arr[i]=arr[i/2];
                arr[i/2]=temp;
                i=i/2;
            }
        }
        void print(){
            for(int a=0;a<10;a++){
                cout<<arr[a]<<' ';
            }
        }
    };









int main(){
    Heap h1;
    h1.insert(2);
    h1.insert(4);
    h1.insert(1);
    h1.insert(3);
    h1.print();


}