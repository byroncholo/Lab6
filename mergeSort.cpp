
/*
Name : Byron Cholo
Date : 3/27/2026
Description : Merge Sort using via the array method
*/
#include <iostream>

using namespace std;

// Merge sort function
void merge(int A[], int low, int high, int mid){
  // This function sorts and merges local pieces of the array
  int i, j, k;
  int C[25];

  i = low;
  j = mid + 1;
  k = low;

  while ( i <= mid && j <= high){
    if (A[i] <= A[j]){
      C[k] = A[i];
      i++, k++;
    }
    else{
      C[k] = A[j];
      j++, k++;
    } 
    }
  while (i <= mid){
    C[k] = A[i];
    i++, k++;
  }

  while (j <= high){
    C[k] = A[j];
    j++, k++;
  }

  for (i = low; i < k; i++)
    A[i] = C[i];
};


// Merge Function
void mergeSort(int A[], int low, int high){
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
  int arraySize  = 7;
  int A[7] = {18, 37, 43, 3, 11, 82, 10};

  // input to prove stability

  int low = 0;
  int high =  arraySize - 1;

  mergeSort(A, low, high);

  for (int i = 0; i < arraySize; i++){
    cout << A[i] << " ";
  }
}