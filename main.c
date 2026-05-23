#include <stdlib.h>
#include <stdio.h>
#include <raylib.h>
#include <limits.h>
#include <string.h>

int SCREEN_HEIGHT, SCREEN_WIDTH;

float rectWidth;
float rectHeightScale;
char sortingAlgorithm[100];


void swap(int* xp, int* yp){
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void printArray(int *arr, int size){
    for(int i=0; i<size; i++){
        printf("%d ", arr[i]);
    }
}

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

void generateRandomArray(int *array, int size) {
    for(int i = 0; i < size; i++) {
        array[i] = (rand() % size) + 1;
    }
}

int findMaxElement(int *array, int size) {
    int maxEl = INT_MIN;
    for(int i=0; i<size; i++){
        if(array[i] > maxEl){
            maxEl = array[i];
        }
    }
    return maxEl;
}

// argv[1] -> sorting algorithm to be visualized (required)
// argv[2] -> number of elements to be sorted (required)
// argv[3] onwards -> elements to be sorted (optional)
int main(int argc, char *argv[]) {
    if(argc < 3) {
        printf("Usage: %s <sorting_algorithm> <array_size> [optionally:] <array_element_1> <array_element_2> ...\n", argv[0]);
        return -1;
    }

    int size = atoi(argv[2]);
    int array[size];

    // human has given an array to be sorted and visualized
    if(argc > 3) {
        printf("User-provided array not implemented yet\n");
    }

    // human has not given an array, generate random array
    else {
        generateRandomArray(array, size);
    }

    InitWindow(0,0,"");
    int monitor = GetCurrentMonitor();
    SCREEN_HEIGHT = GetMonitorHeight(monitor);
    SCREEN_WIDTH = GetMonitorWidth(monitor);
    CloseWindow();
    
    int maxElement = findMaxElement(array, size);
    rectWidth = ((float)SCREEN_WIDTH / (float)size);
    rectHeightScale = ((float)SCREEN_HEIGHT / (float)maxElement);
    strcpy(sortingAlgorithm, argv[1]);
    
    char windowTitle[100];
    strcpy(windowTitle, sortingAlgorithm);
    strcat(windowTitle, " Visualized");

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, windowTitle);
    ToggleFullscreen();
        
    if(!strcmp(sortingAlgorithm, "Selection Sort")){selectionSortAndDraw(array, size);}
    else if(!strcmp(sortingAlgorithm, "Insertion Sort")){insertionSortAndDraw(array, size);}
    else if(!strcmp(sortingAlgorithm, "Bubble Sort")){bubbleSortAndDraw(array, size);}
    else if(!strcmp(sortingAlgorithm, "Merge Sort")){mergeSortAndDraw(array, size);}
    else if(!strcmp(sortingAlgorithm, "Radix Sort")){radixSortAndDraw(array, size);}

    else{ printf("Sorting Algorithm %s not implemented yet !!!", sortingAlgorithm); }

    while(!WindowShouldClose()) {
        PollInputEvents();
        BeginDrawing();
            drawArray(array, size, true);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}