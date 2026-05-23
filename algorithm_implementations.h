#include <stdlib.h>
#include <limits.h>
#include <raylib.h>

int SCREEN_HEIGHT, SCREEN_WIDTH;

float rectWidth;
float rectHeightScale;
char sortingAlgorithm[100];


void drawArray(int *array, int size, bool sorted) {
    ClearBackground(BLACK);

    int titleFont = 140;
    Color titleColour = {140,110,240,150};
    DrawText(sortingAlgorithm, 60, 10,titleFont, titleColour);

    Color barColour = (sorted)?GREEN:WHITE;
    for(int i=0; i<size; i++){
        int y = array[i] * rectHeightScale;
        DrawRectangle(i*rectWidth, SCREEN_HEIGHT - y, rectWidth, y, barColour);
    }
}

void swap(int* xp, int* yp){
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void selectionSortAndDraw(int *arr, int size){
    int minElId, temp;

    for(int i=0; i<size-1; i++){
        minElId = i;

        for(int j=i; j<size; j++){
            
            if(arr[j] < arr[minElId]){
                minElId= j;
            }
        }

        swap(&arr[i], &arr[minElId]);
        
        PollInputEvents();
        BeginDrawing();
            drawArray(arr, size, false);
        EndDrawing();
    }
}

void insertionSortAndDraw(int *arr, int size){
    for(int i=1; i<size; i++){
        for(int j=0; j<i; j++){
            if(arr[i] < arr[j]){
                int temp = arr[i];

                for(int c=i; c>j; c--){
                    arr[c] = arr[c-1];
                }
                arr[j] = temp;
            }
        }
        
        PollInputEvents();
        BeginDrawing();
            drawArray(arr, size, false);
        EndDrawing();
    }
}

void bubbleSortAndDraw(int *arr, int size){
    int temp;

     for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
            }
        }

        PollInputEvents();
        BeginDrawing();
            drawArray(arr, size, false);
        EndDrawing();
    }
}

void mergeSortAndDraw(int *arr, int size){
    return;
}

void radixSortAndDraw(int *arr, int size){
    return;
}