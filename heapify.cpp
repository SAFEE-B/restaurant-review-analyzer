#include<iostream>>


using namespace std;

class Heap{
    int *arr;
    int size=10;
    public:
    Heap(){
        arr=new int[size];
        arr[0]=0;
    }
    void insert(int x){
        arr[0]++;
        arr[arr[0]]=x;
        
    }
    void heapifyUp(int idx){
        while(idx/2>0&&arr[idx]<arr[idx/2]){
            swap(arr[idx],arr[idx/2]);
            idx=idx/2;
        }
    }
}



int main(){

}