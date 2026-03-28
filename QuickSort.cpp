/*
Name: Byron Cholo
Date : 3/27/2026
Description : Quick Sort

*/
#include <iostream>
#include <vector>

using namespace std;

// swap function
void swap1(vector<int>&A, int i, int j){
  int temp = A[i];
  A[i] = A[j];
  A[j] = temp;
}

int hoarePartition(vector<int>&A, int left, int right){
  int pivot = A[left];
  int i = left;
  int j = right + 1;

  while (i<j){
    do {
      i++;
    }while (i <= right && A[i] <= pivot );
    do {
      j--;
    } while (A[j] > pivot);

    if (i >= j){ // this is important, so we do not swap when i <= j;
      break;
    }
    swap1(A, i, j);
  }
  swap1(A, left, j);
  return j;
}


void quickSort(vector<int>& A, int start, int end){
  if (start < end){
    int pivot  = hoarePartition(A, start, end);
    quickSort(A, start, pivot - 1);
    quickSort(A, pivot + 1, end);
  }
}

int main(){


vector<int> A{18, 37, 43, 3, 11, 82, 10};
// vector<int> A{12, 5, 8, 1, 14};
// vector<int> A{20, 11, 4, 17, 6, 9};
// vector<int> A{15, 2, 19, 7, 13, 4, 10};
// vector<int> A{23, 8, 16, 1, 29, 5, 12, 18};
//vector<int> A{31, 14, 6, 25, 9, 2, 17, 11, 20};
//vector<int> A{42, 7, 33, 15, 4, 28, 19, 10, 36, 2};
// vector<int> A{50, 21, 8, 39, 14, 3, 27, 17, 45, 6, 11, 30};
//vector<int> A{61, 5, 44, 18, 9, 37, 2, 25, 13, 48, 7, 31, 20, 11};
 //vector<int> A{72, 16, 3, 58, 24, 9, 41, 7, 35, 19, 60, 12, 28, 5, 47, 21};

    // print the original array
    cout << "Original array: ";
  for (int i = 0; i < A.size(); i++){
    cout << A[i] << " ";
  }

  quickSort(A, 0, A.size() - 1);
  // print the sorted array
  cout << "\nAfter performing Quick Sort: ";
  for (int i = 0; i < A.size(); i++){
    cout << A[i] << " ";
  }
  return 0;
}