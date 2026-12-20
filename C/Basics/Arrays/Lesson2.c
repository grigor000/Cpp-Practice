#include <stdio.h>

int GetHighest(int *arr) {
    int tmp = arr[0];
    for (int i = 0; i < 5; ++i){
        if (tmp < arr[i]) tmp = arr[i];
    }

    printf("%d \n", tmp);
    return tmp;
}

void GetSecondHighest(int *arr, int num) {
    int tmp = arr[0];
    for (int i = 0; i < 5; ++i){
        if (tmp < arr[i] && arr[i] != num) tmp = arr[i];
    }
    printf("%d \n", tmp);
}

int main() {
    int arr[5] = {1,2,3,40,5};
    int n = GetHighest(arr);
    GetSecondHighest(arr, n);
}