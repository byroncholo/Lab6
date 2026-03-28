


#include <iostream>
using namespace std;


struct Data{
  int value;
  char index; // to track the index
};


void merge(Data A[], int low, int high, int mid){
  int i, j, k;
  Data* C = new Data[50]; // allocate dinamically memory

  i = low;
  j = mid + 1;
  k = low;

  while (i <= mid && j <= high){
    if (A[i].value <= A[j].value){
      C[k] = A[i];
      i++;
    }
    else{
      C[k] = A[j];
      j++;
    }
    k++;
  }

  while (i <= mid){
    C[k] = A[i];
    i++, k++;
  }

  while (j <= high){
    C[k] = A[j];
    j++, k++;
  }

  for (k = low; k <= high; k++){
    A[k] = C[k];
  }

  delete[] C;
}


void mergeSort(Data A[], int low, int high){
  // This function controls the sorting process and calls the merge function
  if (low < high){

    int mid;
    mid = (low + high)/2;

    mergeSort(A, low, mid);
    mergeSort(A, mid +1, high);

    merge(A, low, high, mid);
  }
  return;
};


int main(){
  Data A[] = {
    {4, 'a'},
    {2, 'b'},
    {5, 'c'},
    {1, 'd'},
    {3, 'e'},
    {4, 'f'}
  };

  
  int n = sizeof(A)/sizeof(A[0]);
  
  cout <<"Before sorting" << endl;
  for (int i = 0; i < n; i++){
    cout << A[i].value << ", "<< A[i].index << endl;
  }

  mergeSort(A, 0, n - 1);
  cout <<"After sorting" << endl;
  for (int i = 0; i < n; i++){
    cout << A[i].value << ", "<< A[i].index << endl;
  }
};
