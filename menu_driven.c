#include <stdlib.h>
#include <stdio.h>
#include <raylib.h>
#include <limits.h>
#include <string.h>

int SCREEN_HEIGHT, SCREEN_WIDTH;

const char *algorithms[] = {"Selection Sort", "Insertion Sort", "Bubble Sort", "Radix Sort"};
const int supportedAlgorithms = 4;

float rectWidth;
float rectHeightScale;
char sortingAlgorithm[100];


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

void drawBucketStructure(BucketStructure *bsp, bool sorted) {
    ClearBackground(BLACK);

    int titleFont = 140;
    Color titleColour = {140,110,240,150};
    DrawText(sortingAlgorithm, 60, 10,titleFont, titleColour);

    Color barColour = (sorted)?GREEN:WHITE;
    int counter = 0;
    for(int i=0; i<10; i++){
        for(int j=0; j<bsp->filled[i]; j++){
            int y = bsp->buckets[i][j] * rectHeightScale;
            DrawRectangle((counter++)*rectWidth, SCREEN_HEIGHT - y, rectWidth, y, barColour);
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

void radixSortAndDraw(int *arr, int size){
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

                PollInputEvents();
                BeginDrawing();
                    drawBucketStructure(bsp1, false);
                EndDrawing();
            }
        }

        temp = bsp1;
        bsp1 = bsp2;
        bsp2 = temp;
    }

    bucketStructureToArray(bsp1, arr);
}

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

void runner(int size) {

    int array[size];
    generateRandomArray(array, size);
    
    int maxElement = findMaxElement(array, size);
    rectWidth = ((float)SCREEN_WIDTH / (float)size);
    rectHeightScale = ((float)SCREEN_HEIGHT / (float)maxElement);
    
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
}

int main(){
    InitWindow(1,1,"");
    int monitor = GetCurrentMonitor();
    SCREEN_HEIGHT = GetMonitorHeight(monitor);
    SCREEN_WIDTH = GetMonitorWidth(monitor);
    CloseWindow();

    int algoId, size;

    while(1){
        printf("\n\n\n-'_'-'_'-'_'-'_'---------------------------------- SORT VISUALIZER !!! ----------------------------------'_'-'_'-'_'-'_'\n\n");
        printf("\nSelect the algorithm:\n");
        printf("1 - Selection Sort\n2 - Insertion Sort\n3 - Bubble Sort\n4 - Radix Sort\n[0 to exit]\n\nselection: ");        
        scanf("%d", &algoId);
        if(!algoId){
            printf("\n\nbai :'(\n\n\n\n");
            return 0;
        }
        if((algoId > supportedAlgorithms) || (algoId < 0)){
            printf("\n\nINVALID SELECTION !!!");
            continue;
        }
        strcpy(sortingAlgorithm, algorithms[algoId-1]);

        printf("\n\nEnter the desired number of elements [max: %d, appears best at max]:\n\nsize: ", SCREEN_WIDTH);
        scanf("%d", &size);
        
        if(size > SCREEN_WIDTH){
            printf("\n\nTOO MANY ELEMENTS FOOL !!!");
            continue;
        }

        runner(size);
    }

    return 0;
}