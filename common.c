#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>  
#include "common.h"
#include "tree.h"
#include "array.h"
#include "linked-list.h" 


// Procedure to put all the characters of a word in lowercase
void lowercase(char word[]){
    int i = 0;
    // go through the word until the end of the string
    while(word[i] != '\0'){
        word[i] = tolower((unsigned char)word[i]);
        i++;
    }
}

// Procedure to read a file, split its text into words and add each word to a dictionary
// indicator tells which structure to fill: 1 = linked list, 2 = array, 3 = binary search tree
void splitWordsFromFile(FILE*f, List **L, Array **A, Tree **T,  int indicator){
    
    // if the file could not be opened, we print an error message and return
    if(!f){
        printf("Failed to open file\n");
        return;
    }
    // line contains the line read from the file, line_clean contains the same line without the unwanted characters
    char line[MAXLINE]; 
    char line_clean[MAXLINE];
    

    // read the file line by line
    while(fgets(line, sizeof line, f)!= NULL){
        // remove the newline character at the end of the line
        line[strcspn(line, "\n")] = '\0';
        // k is the position in line and l is the position in line_clean
        int k = 0;
        int l = 0;
        // clean the line: a hyphen is replaced by a space, and only letters, digits, spaces and apostrophes are kept
        while(line[k]!= '\0'){
            if(line[k] == '-'){
                line[k] = ' ';
            }
            if(isalnum((unsigned char)line[k]) || line[k]== ' ' || line[k] == '\''){
                line_clean[l] = line[k];
                l++;
            }
            k++;
        }

        // end the cleaned line with the end of string character
        line_clean[l] = '\0';
        // q is the position in line_clean, each turn of the loop extracts one word
        int q = 0;
        while(line_clean[q] != '\0'){
            // copy the characters up to the next space into word, a word longer than MAXWORD - 1 characters is cut
            char word[MAXWORD];
            int e = 0;
            while(line_clean[q]!= ' ' && line_clean[q] != '\0'){
               if (e < MAXWORD - 1) {
                    word[e] = line_clean[q];
                    e++;
               }
                q++;
            }
            // skip the space that separates two words
            if(line_clean[q] != '\0'){
                q++;
            }
            // end the word with the end of string character
            word[e] = '\0';
         
            // ignore empty words (several spaces in a row), the others are put in lowercase and added to the chosen structure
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

// Procedure to wait until the user presses Enter, then clear the screen
void pause() {
    printf(GREY "\nPress Enter to continue..." RESET);
    while(getchar() != '\n');
    getchar();
    system(CLEAR_SCREEN);
}

// Procedure to generate a text of n words chosen randomly in a vocabulary of V words (word0 to wordV-1)
// the words are written one per line in data.txt
void generateText(int n, int V){
    FILE *f = fopen("data.txt", "w");
    
    if(!f){
        printf(RED"    Error in opening the file\n"RESET);
    }else{
        // n and V must be valid, otherwise nothing is written in the file
        if(n <= 0 || V <= 0 || V > RAND_MAX){
        printf(RED"n must be positive and V must be between 1 and %d\n"RESET, RAND_MAX);
        }else{
            // write the n random words in the file
            for(int i = 0; i < n; i++){
                fprintf(f, "word%d\n", rand() % V);
            }
        }
    fclose(f);
    //printf("text successfully generated!");
    }
}

// Procedure to generate n different words in decreasing order of their number (wordn to word1)
// the words are written one per line in data.txt, it is used for the worst case
void generateReverseText(int n){
    FILE*f = fopen("data.txt", "w");
    if(!f){
        printf(RED"    Error in opening the file\n"RESET);
    }else{
        if(n <= 0 ){
        printf(RED"n must be positive");
        }else{
            // write the words from n down to 1
            for(int i = n; i > 0; i--){
                fprintf(f, "word%d\n", i);
            }
        }
    }fclose(f);


}

// Procedure to draw the graph of the building time of the dictionary according to the number of words (data in output1.csv)
// the gnuplot commands are given to system() as one string, the graph is saved as a png image
void plotGraphOne(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'BuildDictionary1.png'; "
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

// Procedure to draw the graph of the building time of the dictionary according to the number of distinct words (data in output2.csv)
void plotGraphTwo(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'BuildDictionary2.png'; "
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

// Procedure to draw the graph of the search time according to the number of words (data in output3.csv)
// the y axis is in log scale because the times of the three structures are very different
void plotGraphThree(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'SearchGraph1.png'; "
           "set datafile separator ','; "
           "set title 'Data Structure Performance Analysis for Word Searching'; "
           "set xlabel 'Number of Words'; "
           "set ylabel 'Time (seconds, log scale)'; "
           "set grid; "
           "set logscale y; "
           "set key top left; "
           "plot 'output3.csv' every ::1 using 1:2 with linespoints title 'Dynamic Unsorted List', "
           "'' every ::1 using 1:3 with linespoints title 'Sorted Fixed Array', "
           "'' every ::1 using 1:4 with linespoints title 'Binary Search Tree'"
           "\"");
}

// Procedure to draw the graph of the search time according to the number of distinct words (data in output4.csv)
// the y axis is in log scale too
void plotGraphFour(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'SearchGraph2.png'; "
           "set datafile separator ','; "
           "set title 'Data Structure Performance Analysis for Word Searching'; "
           "set xlabel 'Number of Distinct Words'; "
           "set ylabel 'Time (seconds, log scale)'; "
           "set grid; "
           "set logscale y; "
           "set key top left; "
           "plot 'output4.csv' every ::1 using 1:2 with linespoints title 'Dynamic Unsorted List', "
           "'' every ::1 using 1:3 with linespoints title 'Sorted Fixed Array', "
           "'' every ::1 using 1:4 with linespoints title 'Binary Search Tree'"
           "\"");
}


// Procedure to draw the graph of the building time in the best case (data in BestCase.csv)
void plotGraphBestCase(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'BestCase.png'; "
           "set datafile separator ','; "
           "set title 'Best Case Data Structure Performance Analysis for Building Dictionary'; "
           "set xlabel 'Number of Distinct Words'; "
           "set ylabel 'Time (seconds)'; "
           "set grid; "
           "set key top left; "
           "plot 'BestCase.csv' every ::1 using 1:2 with linespoints title 'Dynamic Unsorted List', "
           "'' every ::1 using 1:3 with linespoints title 'Sorted Fixed Array', "
           "'' every ::1 using 1:4 with linespoints title 'Binary Search Tree'"
           "\"");
}

// Procedure to draw the graph of the building time in the worst case (data in WorstCase.csv)
void plotGraphWorstCase(void) {
    system("gnuplot -e \""
           "set terminal png size 900,600; "
           "set output 'WorstCase.png'; "
           "set datafile separator ','; "
           "set title 'Worst Case Data Structure Performance Analysis for Building Dictionary'; "
           "set xlabel 'Number of Distinct Words'; "
           "set ylabel 'Time (seconds)'; "
           "set grid; "
           "set key top left; "
           "plot 'WorstCase.csv' every ::1 using 1:2 with linespoints title 'Dynamic Unsorted List', "
           "'' every ::1 using 1:3 with linespoints title 'Sorted Fixed Array', "
           "'' every ::1 using 1:4 with linespoints title 'Binary Search Tree'"
           "\"");
}


// Procedure to measure the building time and the search time of the three structures on random texts, then draw the four graphs
// first loop: the number of words n varies and the vocabulary stays fixed (V = 10000)
// second loop: the vocabulary V varies and the number of words stays fixed (n = 50000)
void plotGraph(){

    // the three dictionaries, they are recreated at each turn of the loops
    Tree *T = NULL;
    Array *A = initialiseArray();
    List *L = NULL;

    // f1 and f3 contain the results of the first loop: f1 the building times and f3 the search times
    FILE *f1 = fopen("output1.csv", "w");
    if (f1 == NULL) {
        printf("Error opening file!\n");
        fclose(f1);
        return;
    }

    FILE *f3 = fopen("output3.csv", "w");
    if (f3 == NULL) {
        printf("Error opening file!\n");
        fclose(f1);
        fclose(f3);
        return;
    }

    // start and end are used with clock() to measure the execution time
    // time1, time2 and time3 are the times of the list, the array and the tree
    clock_t start, end;
    double time1, time2, time3;

    // header lines of the csv files
    fprintf(f1, "Number of Words, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
    fprintf(f3, "Number of Words, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
    printf(GRN"PROGRESS: \n" RESET);

    // first loop: n varies
    for(int n = 5000; n<=100000; n = n + 2000){
        // generate a random text of n words in data.txt
        generateText(n, 10000);

        // open the generated text
        FILE*f = fopen("data.txt" , "r");
        
        // start each turn with empty dictionaries
        L = NULL;
        A = initialiseArray();
        T = NULL;

        // building time of each structure, the file is rewound before it is read again for the next structure
        start = clock();
        splitWordsFromFile(f, &L, &A, &T, 1);
        end = clock();
        time1 = (double)(end - start) / CLOCKS_PER_SEC;
        rewind(f);

        start = clock();
        splitWordsFromFile(f, &L, &A, &T, 2);
        end = clock();
        time2 = (double)(end - start) / CLOCKS_PER_SEC;
        rewind(f);

        start = clock();
        splitWordsFromFile(f, &L, &A, &T, 3);
        end = clock();
        time3 = (double)(end - start) / CLOCKS_PER_SEC;

        // save the building times in output1.csv
        fprintf(f1, "%d,%f,%f,%f\n", n, time1, time2, time3);
        fclose(f);

        // word to search for: a word of the vocabulary chosen randomly
        char word[50];
        
        sprintf(word, "word%d", rand() % 10000);

        // search time of each structure for the same word
        // the search is repeated several times because one search alone is too fast to be measured
        start = clock();
        for(int w = 0; w <= 10000; w++){                        
            int freq = searchList(L, word);                        
        }
        end = clock();                    
        time1 = (double)(end - start) / CLOCKS_PER_SEC ;    

        int freq;
        start = clock();
        for(int w = 0; w <= 10000; w++){                        
            freq = searchArray(A, word);               
        }
        end = clock();
        // freq is used here so that the compiler does not remove the searches of the array
        freq = freq * 2;
        time2 = (double)(end - start) / CLOCKS_PER_SEC ;

        start = clock();
        for(int w = 0; w <= 10000; w++){
            int freq = searchABR(T, word);
        }
        end = clock();
        time3 = (double)(end - start) / CLOCKS_PER_SEC ;

        // save the search times in output3.csv
        fprintf(f3, "%d,%f,%f,%f\n", n, time1, time2, time3);
        // display the progress
        double progress =(double)n / 100000 * 100;
        printf("\r%.1f Percent Complete", progress);
        fflush(stdout);
        // free the three dictionaries before the next turn
        freeList(L);  
        destroyArray(A); 
        freeABR(T);  
    }

    // close the files before gnuplot reads them, then draw the first two graphs
    fclose(f1);
    fclose(f3);
    plotGraphOne();
    plotGraphThree();


    // f2 and f4 contain the results of the second loop: f2 the building times and f4 the search times
    FILE *f2 = fopen("output2.csv", "w");
    if (f2 == NULL) {
        printf("Error opening file!\n");
        fclose(f2);
        return;
    }

    FILE *f4 = fopen("output4.csv", "w");
    if (f4 == NULL) {
        printf("Error opening file!\n");
        fclose(f2);
        fclose(f4);
        return;
    }


    // header lines of the csv files
    fprintf(f2, "Number of Distinct Word, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
    fprintf(f4, "Number of Distinct Word, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
    printf(GRN"\nPROGRESS: \n" RESET);

    // second loop: V varies
    for(int V = 1000; V<=100000; V = V + 2000){
        // generate a random text of 50000 words taken from a vocabulary of V words
        generateText(50000, V);

        FILE*f = fopen("data.txt" , "r");

        L = NULL;
        A = initialiseArray();
        T = NULL;

        // building time of each structure
        start = clock();
        splitWordsFromFile(f, &L, &A, &T, 1);
        end = clock();
        time1 = (double)(end - start) / CLOCKS_PER_SEC;
        rewind(f);

        start = clock();
        splitWordsFromFile(f, &L, &A, &T, 2);
        end = clock();
        time2 = (double)(end - start) / CLOCKS_PER_SEC;
        rewind(f);

        start = clock();
        splitWordsFromFile(f, &L, &A, &T, 3);
        end = clock();
        time3 = (double)(end - start) / CLOCKS_PER_SEC;

        // save the building times in output2.csv
        fprintf(f2, "%d,%f,%f,%f\n", V, time1, time2, time3);
        fclose(f);

        // word to search for, chosen randomly in the vocabulary
        char word[50];
        sprintf(word, "word%d", rand() % V);

        // search time of each structure for the same word, repeated several times
        start = clock();
        for(int w = 0; w <= 10000; w++){
            int freq = searchList(L, word);
        }
        end = clock();                    
        time1 = (double)(end - start) / CLOCKS_PER_SEC;

        start = clock();
        for(int w = 0; w <= 10000; w++){
            int freq = searchArray(A, word);
        }
        end = clock();
        time2 = (double)(end - start) / CLOCKS_PER_SEC;

        start = clock();
        for(int w = 0; w <= 10000; w++){
            int freq = searchABR(T, word);
        }
        end = clock();
        time3 = (double)(end - start) / CLOCKS_PER_SEC;

        // save the search times in output4.csv
        fprintf(f4, "%d,%f,%f,%f\n", V, time1, time2, time3);

        // display the progress
        double progress = (double)V / 100000 *100;
        printf("\r%.1f Percent Complete", progress);
        fflush(stdout);
        // free the three dictionaries before the next turn
        freeList(L);  
        destroyArray(A); 
        freeABR(T); 

    }
    // close the files before gnuplot reads them, then draw the last two graphs
    fclose(f2);
    fclose(f4);
    plotGraphTwo();
    plotGraphFour();
    
    printf(GRN"\nProcess Complete\n"RESET);
                
}


// Procedure to measure the building time of the three structures in the best case and draw the graph
// best case: the text contains one single distinct word (V = 1), repeated n times
void bestCase(){
    Tree *T = NULL;
    Array *A = initialiseArray();
    List *L = NULL;

    // file that contains the results
    FILE *f1 = fopen("BestCase.csv", "w");
    if (f1 == NULL) {
        printf("Error opening file!\n");
        fclose(f1);
        return;
    }
    // start and end are used with clock() to measure the building time of each structure
    clock_t start, end;
    double time1, time2, time3;

    // header line of the csv file
    fprintf(f1, "Number of Words, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
    printf(GRN"PROGRESS: \n" RESET);

    // n varies
    for(int n = 5000; n<=100000; n = n + 2000){

        // V = 1: the text is made of one single word
        generateText(n, 1);
        // open the generated text
        FILE*f2 = fopen("data.txt" , "r");
        // start each turn with empty dictionaries
        L = NULL;
        A = initialiseArray();
        T = NULL;
        // building time of each structure, the file is rewound before it is read again for the next structure
        start = clock();
        splitWordsFromFile(f2, &L, &A, &T, 1);
        end = clock();
        time1 = (double)(end - start) / CLOCKS_PER_SEC;
        rewind(f2);

        start = clock();
        splitWordsFromFile(f2, &L, &A, &T, 2);
        end = clock();
        time2 = (double)(end - start) / CLOCKS_PER_SEC;
        rewind(f2);

        start = clock();
        splitWordsFromFile(f2, &L, &A, &T, 3);
        end = clock();
        time3 = (double)(end - start) / CLOCKS_PER_SEC;

        // save the building times
        fprintf(f1, "%d,%f,%f,%f\n", n, time1, time2, time3);
        fclose(f2);
        double progress =(double)n / 100000 * 100;
        printf("\r%.1f Percent Complete", progress);
        fflush(stdout);
        // free the three dictionaries before the next turn
        freeList(L); 
        destroyArray(A);  
        freeABR(T); 

    }
    // close the file before gnuplot reads it, then draw the graph
    fclose(f1);
    plotGraphBestCase();   
    printf(GRN"\nProcess Complete\n"RESET);
                
}


// Procedure to measure the building time of the three structures in the worst case and draw the graph
// worst case: the text contains n different words written in decreasing order of their number
void worstCase(){
    Tree *T = NULL;
    Array *A = initialiseArray();
    List *L = NULL;

    // file that contains the results
    FILE *f1 = fopen("WorstCase.csv", "w");
    if (f1 == NULL) {
        printf("Error opening file!\n");
        fclose(f1);
        return;
    }
    // start and end are used with clock() to measure the building time of each structure
    clock_t start, end;
    double time1, time2, time3;

    // header line of the csv file
    fprintf(f1, "Number of Words, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
    printf(GRN"PROGRESS: \n" RESET);

    // n varies
    for(int n = 5000; n<=100000; n = n + 5000){

        // generate a text of n different words from wordn down to word1
        generateReverseText(n);

        // open the generated text
        FILE*f2 = fopen("data.txt" , "r");
        // start each turn with empty dictionaries
        L = NULL;
        A = initialiseArray();
        T = NULL;
        // building time of each structure, the file is rewound before it is read again for the next structure
        start = clock();
        splitWordsFromFile(f2, &L, &A, &T, 1);
        end = clock();
        time1 = (double)(end - start) / CLOCKS_PER_SEC;
        rewind(f2);


        start = clock();
        splitWordsFromFile(f2, &L, &A, &T, 2);
        end = clock();
        time2 = (double)(end - start) / CLOCKS_PER_SEC;
        rewind(f2);

        start = clock();
        splitWordsFromFile(f2, &L, &A, &T, 3);
        end = clock();
        time3 = (double)(end - start) / CLOCKS_PER_SEC;

        // save the building times
        fprintf(f1, "%d,%f,%f,%f\n", n, time1, time2, time3);
        fclose(f2);
        double progress =(double)n / 100000 * 100;
        printf("\r%.1f Percent Complete", progress);
        fflush(stdout);
        // free the three dictionaries before the next turn
        freeList(L); 
        destroyArray(A);  
        freeABR(T); 

    }
    // close the file before gnuplot reads it, then draw the graph
    fclose(f1);
    plotGraphWorstCase();   
    printf(GRN"\nProcess Complete\n"RESET);

}





