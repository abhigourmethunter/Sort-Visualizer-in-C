#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

typedef struct bucketStruct{
    int buckets[10][1000];
    int filled[10];
} BucketStructure;

void initializeBucketStructure(BucketStructure *bPointer){
    for(int i=0; i<10; i++){
            bPointer->filled[i] = 0;
        }
}

// Ensure arr has enough size to hold bucket elements, this is not a safe function lmao
void bucketStructureToArray(BucketStructure *bsp, int *arr){
    int arrFilled=0;
    for(int i=0; i<10; i++){
        for(int j=0; j<bsp->filled[i]; j++){
            arr[arrFilled++] = bsp->buckets[i][j];
        }
    }
}

void printBucketStructure(BucketStructure *bsp){
    for(int i=0; i<10; i++){
        for(int j=0; j<bsp->filled[i]; j++){
            printf("%d ",bsp->buckets[i][j]);
        }
    }
}

void populate_array_with_random_numbers(int *arr, int size){
    for(int i=0; i<size; i++){
        arr[i] = rand() % size;
    }
}

int findMaxDigitsInArray(int *arr, int size){
    int x = arr[0];
    for(int i=0; i<size; i++){
        if(arr[i] > x){
            x = arr[i];
        }
    }
    
    int digits=0;
    while(x){
        x/=10;
        digits++;
    }

    return digits;
}

// 1 is one's place, 2 is ten's place, and so on...
int findDigit(int num, int digitPlace){
    int x=0;
    for(int i=0; i<digitPlace; i++){
        x = num%10;
        num /= 10;
    }
    return x;
}

void radix_sort(int *arr, int size){
    int maxDigits = findMaxDigitsInArray(arr, size);

    BucketStructure bs1, bs2;
    initializeBucketStructure(&bs1);
    initializeBucketStructure(&bs2);

    BucketStructure *bsp1, *bsp2, *temp;
    bsp1 = &bs1;
    bsp2 = &bs2;

    // Bucketize once in the beginning on the basis of one's digit
    for(int i=0; i<size; i++){
        bsp1->buckets[arr[i] % 10][bsp1->filled[arr[i] % 10]++] = arr[i];
    }

    // Repeatedly bucketize back and forth based on higher digit each time
    int num, rem;
    for(int currDigit=2; currDigit<=maxDigits; currDigit++){

        initializeBucketStructure(bsp2);
        for(int i=0; i<10; i++){
            for(int j=0; j<bsp1->filled[i]; j++){
                num = bsp1->buckets[i][j];
                rem = findDigit(num, currDigit);

                bsp2->buckets[rem][bsp2->filled[rem]++] = num;
            }
        }

        temp = bsp1;
        bsp1 = bsp2;
        bsp2 = temp;
    }

    bucketStructureToArray(bsp1, arr);
}