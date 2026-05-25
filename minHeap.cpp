#include<iostream>

using namespace std;


class minHeap{
    int *arr;
    int size;
    public:
    minHeap(int s){
        size=s;
        arr=new int[size];
        arr[0]=0;
    }

    void heapifyUp(){
        int s=arr[0];
        while(s/2!=0&&arr[s]<arr[s/2]){
            swap(arr[s],arr[s/2]);
            s=s/2;
        }
    }
    void insert(int x){
        if(arr[0]>=size-1){
            cout<<"Heap is full"<<endl;
        }
        else{
            arr[arr[0]+1]=x;
            arr[0]++;
            heapifyUp();
        }
    }
    void deleteMin(){
        arr[1]=arr[arr[0]];
        arr[0]--;
        int s=1;
        while(s<arr[0]&&arr[s]>(min(arr[s*2],arr[(s*2)+1]))){
            int smaller=(arr[s*2]<arr[(s*2)+1])?s*2:(s*2)+1;
            swap(arr[s],arr[smaller]);
            s=smaller;
        }
    }
    void print(){
        for(int a=0;a<arr[0]+1;a++){
            cout<<arr[a]<<" ";
        }
    }
    bool isHeap(int s=1){
        if(s*2<=arr[0]&&s*2+1<=arr[0])
        return(arr[s]<arr[s*2+1]) && (arr[s]<arr[s*2])&&isHeap(s+1);
        else if(s*2<=arr[0]){
            return (arr[s]<arr[s*2]);
        }
    }
    bool isHeap(int s = 1) {
    // If the current node has no children, it's a valid heap
    if (s > arr[0]) 
        return true;

    int left = 2 * s;
    int right = 2 * s + 1;

    // Check the min-heap property with the left child
    bool leftCheck = (left > arr[0]) || (arr[s] <= arr[left] && isHeap(left));

    // Check the min-heap property with the right child
    bool rightCheck = (right > arr[0]) || (arr[s] <= arr[right] && isHeap(right));

    // Return true if both left and right subtrees are valid
    return leftCheck && rightCheck;
}

};
int * buildHeap(int arr[]){
    int s=arr[0]/2;
    for(int a=s;a>0;a--){
        while(arr[a]>arr[a*2]||arr[a]>arr[a*2 +1]){
            int left=arr[a*2];
            int right=arr[a*2 +1];
        }
    }
}




int main(){
    minHeap h1(8);
    h1.insert(5);
    cout<<h1.isHeap();
    h1.insert(6);
    h1.insert(4);
    h1.insert(3);
    h1.insert(2);
    h1.deleteMin();
    h1.print();
    cout<<endl;
    


}