#include <stdio.h>
#include <string.h>

void CinArr(char* arr){
    int i = 0;
    while (i < 25 && scanf("%c", &arr[i]) == 1 && arr[i] != '\n') {
        ++i;
    }
    arr[i] = '\0';
}

int main(){
    char array_1[25];
    char array_2[25];

    CinArr(array_1);
    CinArr(array_2);

    if (strncmp(array_1, array_2, 5) != 0) {
        puts("Not Equal");
    } else {
        puts("Equal");
    }
    return 0;
}