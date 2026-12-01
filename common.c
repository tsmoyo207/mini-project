#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "common.h"
#include "tree.h"
#include "array.h"
#include "linked-list.h" 


void lowercase(char word[]){
    int i = 0;
    while(word[i] != '\0'){
        word[i] = tolower((unsigned char)word[i]);
        i++;
    }
}

void splitWordsFromFile(FILE*f, List **L, Array **A, Tree **T,  int indicator, int *longest){
    
    if(!f){
        printf("Failed to open file\n");
        return;
    }
    char line[MAXLINE]; 
    char line_clean[MAXLINE];
    

    while(fgets(line, sizeof line, f)!= NULL){
        line[strcspn(line, "\n")] = '\0';
        int k = 0;
        int l = 0;
        while(line[k]!= '\0'){
            if(line[k] == '-'){
                line[k] = ' ';
            }
            if(isalpha((unsigned char)line[k]) || line[k]== ' ' || line[k] == '\''){
                line_clean[l] = line[k];
                l++;
            }
            k++;
        }

        line_clean[l] = '\0';
        int q = 0;
        while(line_clean[q] != '\0'){
            char word[MAXWORD];
            int e = 0;
            while(line_clean[q]!= ' ' && line_clean[q] != '\0'){
               if (e < MAXWORD - 1) {
                    word[e] = line_clean[q];
                    e++;
               }
                q++;
            }
            if(line_clean[q] != '\0'){
                q++;
            }
            word[e] = '\0';
            if(e > *longest){
                *longest = e;
            }
            if (e > 0) {
                lowercase(word);
                switch(indicator){
                case 1:
                    *L = addtoList(*L, word);
                    break;
                case 2:
                    *A = addtoArray(*A, word);
                    break;
                case 3:
                    *T = addtoABR(*T, word);
                    break;     
            }
            }
        }
    }
    //printf(GRN"Process Complete\n"RESET);
}

void pause() {
    printf(GREY "\nPress Enter to continue..." RESET);
    while(getchar() != '\n');
    getchar();
    system(CLEAR_SCREEN);
}

void generateText(int n, int V){
    FILE *f = fopen("data.txt", "w");
    
    if(!f){
        printf(RED"    Error in opening the file\n"RESET);
    }


    if(n <= 0 || V <= 0 || V > RAND_MAX){
        printf(RED"n must be positive and V must be between 1 and %d\n"RESET, RAND_MAX);
    }else{
        for(int i = 0; i < n; i++){
            fprintf(f, "word%d\n", rand() % V);
        }
    }
    fclose(f);
    //printf("text successfully generated!");
}


void plotGraphOne(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'output1.png'; "
           "set datafile separator ','; "
           "set title 'Data Structure Performance Analysis for Dictionary Building'; "
           "set xlabel 'Number of Words'; "
           "set ylabel 'Time (seconds)'; "
           "set grid; "
           "set key top left; "
           "plot 'output1.csv' every ::1 using 1:2 with linespoints title 'Dynamic Unsorted List', "
           "'' every ::1 using 1:3 with linespoints title 'Sorted Fixed Array', "
           "'' every ::1 using 1:4 with linespoints title 'Binary Search Tree'"
           "\"");
}

void plotGraphTwo(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'output2.png'; "
           "set datafile separator ','; "
           "set title 'Data Structure Performance Analysis for Dictionary Building'; "
           "set xlabel 'Number of Distinct Words'; "
           "set ylabel 'Time (seconds)'; "
           "set grid; "
           "set key top left; "
           "plot 'output2.csv' every ::1 using 1:2 with linespoints title 'Dynamic Unsorted List', "
           "'' every ::1 using 1:3 with linespoints title 'Sorted Fixed Array', "
           "'' every ::1 using 1:4 with linespoints title 'Binary Search Tree'"
           "\"");
}

void plotGraphThree(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'output3.png'; "
           "set datafile separator ','; "
           "set title 'Data Structure Performance Analysis for Word Searching'; "
           "set xlabel 'Number of Words'; "
           "set ylabel 'Time (seconds)'; "
           "set grid; "
           "set key top left; "
           "plot 'output3.csv' every ::1 using 1:2 with linespoints title 'Dynamic Unsorted List', "
           "'' every ::1 using 1:3 with linespoints title 'Sorted Fixed Array', "
           "'' every ::1 using 1:4 with linespoints title 'Binary Search Tree'"
           "\"");
}

void plotGraphFour(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'output4.png'; "
           "set datafile separator ','; "
           "set title 'Data Structure Performance Analysis for Word Searching'; "
           "set xlabel 'Number of Distinct Words'; "
           "set ylabel 'Time (seconds)'; "
           "set grid; "
           "set key top left; "
           "plot 'output4.csv' every ::1 using 1:2 with linespoints title 'Dynamic Unsorted List', "
           "'' every ::1 using 1:3 with linespoints title 'Sorted Fixed Array', "
           "'' every ::1 using 1:4 with linespoints title 'Binary Search Tree'"
           "\"");
}

