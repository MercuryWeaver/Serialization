#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

typedef struct {
    int *data;
    int size;
} ArrayResult;

ArrayResult CreateArray(int Length, int Empty){
    ArrayResult arr;
    arr.data = (int*)malloc(Length * sizeof(int));
    arr.size = Length;
    if (Empty == 0)
        for(int i = 0; i < Length; i++)
            arr.data[i] = rand()%10 +1;
    return arr;
}

ArrayResult Merge(ArrayResult leftarray, ArrayResult rightarray, ArrayResult array){
    int i = 0;
    int l = 0;
    int r = 0;
    while(l < leftarray.size && r < rightarray.size){
        if(leftarray.data[l] < rightarray.data[r]){
            memcpy(&array.data[i], &leftarray.data[l], sizeof(int));
            i++;
            l++;
        } else {
            memcpy(&array.data[i], &rightarray.data[r], sizeof(int));
            i++;
            r++;
        }
    }
    while (l < leftarray.size){
        memcpy(&array.data[i], &leftarray.data[l], sizeof(int));
        i++;
        l++;
    }

    while (r < rightarray.size){
        memcpy(&array.data[i], &rightarray.data[r], sizeof(int));
        i++;
        r++;
    }
    return array;
}

ArrayResult MergeSort(ArrayResult Array)
{
    if (Array.size <= 1) return Array; //base
    int middle = Array.size / 2;
    ArrayResult LeftArray = CreateArray(middle, 1);
    ArrayResult RightArray = CreateArray(Array.size-middle, 1);

    int i, j = 0;

    for(i=0; i < Array.size; i++){
        if(i < middle){
            memcpy(&LeftArray.data[i], &Array.data[i], sizeof(int));
        }else{
            memcpy(&RightArray.data[j], &Array.data[i], sizeof(int));
            j++;
        }
    }
    LeftArray = MergeSort(LeftArray);
    RightArray = MergeSort(RightArray);
    return Merge(LeftArray, RightArray, Array);
}


void PrintArray(ArrayResult Array[]){
    for (int i = 0; i < Array->size; i++)
        printf("%d ", Array->data[i]);
    printf("\n");
}

int main(){
    srand(time(NULL));
    int Length;
    printf("enter length of array:\n");
    scanf("%d", &Length);
    ArrayResult RandomArr = CreateArray(Length, 0);
    
    printf("Original Unsorted:\n");
    PrintArray(&RandomArr);

    ArrayResult SortedArray = MergeSort(RandomArr);
    printf("Sorted:\n");
    PrintArray(&SortedArray);
    return 0;
}