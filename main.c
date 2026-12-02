#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "array.h"
#include "common.h"
#include "tree.h"
#include "linked-list.h" 
#include <time.h>

int main(){

    Tree *T = NULL;
    Array *A = initialiseArray();
    List *L = NULL;
    bool loop = true;
    do{
        printf("          "WHT "SELECT DATA STRUCTURE\n"RESET );
        printf(CYAN"            [1]"RESET"Dynamic Linked List\n");
        printf(CYAN"            [2]"RESET"Fixed Length Array\n");
        printf(CYAN"            [3]"RESET"Binary Search Tree\n");
        printf(CYAN"            [4]"RESET"Generate Graph\n");
        printf(CYAN"            [5]"RESET"Exit\n");

        printf("            Select Option: ");
      
       
        bool loop1 = true;
        bool loop2 = true;
        int opt2, opt1, opt3;
        char word[MAXWORD];
        

        scanf("%d", &opt1);
        printf("\n");
        printf("\n");
        switch(opt1){

            case 1:
                do{
                    
                    printf(  "          "WHT"DYNAMIC LINKED LIST\n" RESET );
                    
                    printf(CYAN"            [1]"RESET"Read file and build dictionary\n");
                    printf(CYAN"            [2]"RESET"Search for a word and display its frequency\n");
                    printf(CYAN"            [3]"RESET"Add Word\n");
                    printf(CYAN"            [4]"RESET"Delete Word\n");
                    printf(CYAN"            [5]"RESET"Display Dictionary\n");
                    printf(CYAN"            [6]"RESET"Display k most frequent words\n");
                    printf(CYAN"            [7]"RESET"Generate Random Text and save to file\n");
                    printf(CYAN"            [8]"RESET"Back to Main\n");
                    printf("            Select Option: ");
                    scanf("%d", &opt2);

                    switch(opt2){
                        case 1:
                            
                            FILE *f = fopen("input.txt", "r");
                            if (f == NULL) {
                                perror("input.txt");
                                break;
                            }
                            splitWordsFromFile(f, &L, &A, &T, 1);
                            fclose(f);
                            pause();
                            break;
                        case 2:
                            
                            printf("Enter Word to Search for: ");
                            scanf("%s", word);
                            lowercase(word);

                            int freq = searchList(L, word);

                            if(freq == -1){
                                printf(RED"Word not found on Dictionary"RESET);
                            }else{
                                printf(GRN"Seach Complete:"RESET"The word"GRN" %s "RESET"has a Freq of"GRN" %d " RESET, word, freq);
                            }
                            pause();
                            break;
                        case 3:
                            printf("Enter Word to Add ");
                            scanf("%s", word);
                            L = addtoList(L, word);
                            printf(GRN"Word Added Successfully"RESET);
                            break;
                        case 4:
                            printf("Enter Word to Delete: ");
                            scanf("%s", word);
                            L = deletefromList(L, word);
                            pause();
                            break;
                        
                        case 5:
                            displayListDictionary(L);
                            pause();
                            break;
                        
                        case 6:
                            printf("Enter how many words to Display: ");
                            int k;
                            scanf("%d", &k);
                            mostFrequentList(L, k);
                            pause();
                            break;
                        case 7:
                            printf("Enter number of word (n): ");
                            int n, v;
                            scanf("%d", &n);
                            printf("Enter number of distinct words (V): ");
                            scanf("%d", &v);
                            generateText(n, v);
                            FILE*fp = fopen("data.txt" , "r");
                            if(fp==NULL){
                                printf(RED"Error Opening File"RESET);
                            }else{
                                splitWordsFromFile(fp, &L, &A, &T, 1);
                            }
                            fclose(fp);
                            printf(GRN"Process Complete"RESET);
                            pause();
                            break;
                        case 8: 
                            printf("Exiting to Main Menu............\n");
                            system(CLEAR_SCREEN);
                            loop1 = false;
                            break;
                        default:
                            printf(RED"Invalid Option"RESET);
                            pause();
                            break;
                    }

                }while(loop1);
                break;
            case 2:
                do{
                    
                    printf("           " WHT"FIXED LENGTH ARRAY\n" RESET);
                    
                    printf(CYAN"            [1]"RESET"Read file and build dictionary\n");
                    printf(CYAN"            [2]"RESET"Search for a word and display its frequency\n");
                    printf(CYAN"            [3]"RESET"Add Word\n");
                    printf(CYAN"            [4]"RESET"Delete Word\n");
                    printf(CYAN"            [5]"RESET"Display Dictionary\n");
                    printf(CYAN"            [6]"RESET"Display k most frequent words\n");
                    printf(CYAN"            [7]"RESET"Generate Random Text\n");
                    printf(CYAN"            [8]"RESET"Back to Main\n");
                    printf("            Select Option: ");
                    scanf("%d", &opt2);

                    switch(opt2){
                        case 1:
                            
                            FILE*f = fopen("input.txt", "r");
                            splitWordsFromFile(f, &L, &A, &T, 2);
                            fclose(f);
                            pause();
                            break;
                        case 2:
                            
                            printf("            Enter Word to Search for: ");
                            scanf("%s", word);
                            lowercase(word);

                            int freq = searchArray(A, word);

                            if(freq == -1){
                                printf(RED"         Word not found on Dictionary"RESET);
                            }else{
                                printf(GRN"         Seach Complete:"RESET"The word"GRN" %s "RESET"has a Freq of"GRN" %d " RESET, word, freq);
                            }
                            pause();
                            break;
                        case 3:
                            printf("Enter Word to Add ");
                            scanf("%s", word);
                            A = addtoArray(A, word);
                            printf(GRN"Word Added Successfully"RESET);
                            break;
                        case 4:
                            printf("            Enter Word to Delete: ");
                            scanf("%s", word);
                            A = deletefromArray(A, word);
                            pause();
                            break;
                        
                        case 5:
                            displayArrayDictionary(A);
                            pause();
                            break;
                        
                        case 6:
                            printf("            Enter how many words to Display: ");
                            int k;
                            scanf("%d", &k);
                            mostFrequent(A, k);
                            pause();
                            break;
                        case 7:
                            printf("Enter number of word (n): ");
                            int n, v;
                            scanf("%d", &n);
                            printf("Enter number of distinct words (V): ");
                            scanf("%d", &v);
                            generateText(n, v);
                            FILE*fp = fopen("data.txt" , "r");
                            if(fp==NULL){
                                printf(RED"Error Opening File"RESET);
                            }else{
                                splitWordsFromFile(fp, &L, &A, &T, 2);
                            }
                            fclose(fp);
                            printf(GRN"Process Complete"RESET);
                            pause();
                            break;
                        case 8: 
                            printf("Exiting to Main Menu............\n");
                            system(CLEAR_SCREEN);
                            loop1 = false;
                            break;
                        default:
                            printf(RED"         Invalid Option"RESET);
                            pause();
                            break;
                    }

                }while(loop1);
                break;

            case 3:
                do{
                    printf("           "WHT "BINARY SEARCH TREE\n"  RESET);
                    printf(CYAN"            [1]"RESET"Read file and build dictionary\n");
                    printf(CYAN"            [2]"RESET"Search for a word and display its frequency\n");
                    printf(CYAN"            [3]"RESET"Add Word\n");
                    printf(CYAN"            [4]"RESET"Delete Word\n");
                    printf(CYAN"            [5]"RESET"Display Dictionary\n");
                    printf(CYAN"            [6]"RESET"Display k most frequent words\n");
                    printf(CYAN"            [7]"RESET"Generate Random Text\n");
                    printf(CYAN"            [8]"RESET"Back to Main\n");
                    printf("Select Option: ");
                    scanf("%d", &opt3);

                    switch(opt3){
                        case 1:
                        
                            FILE*f = fopen("input.txt", "r");
                            splitWordsFromFile(f, &L, &A, &T, 3);
                            fclose(f);
                            pause();
                            break;
                        case 2:
                            
                            printf("        Enter Word to Search for: ");
                            scanf("%s", word);
                            lowercase(word);

                            int freq = searchABR(T, word);

                            if(freq == -1){
                                printf(RED"         Word not found on Dictionary"RESET);
                            }else{
                                printf(GRN"         Seach Complete:"RESET"The word"GRN" %s "RESET"has a Freq of"GRN" %d " RESET, word, freq);
                            }
                            pause();
                            break;
                         case 3:
                            printf("Enter Word to Add ");
                            scanf("%s", word);
                            T = addtoABR(T, word);
                            printf(GRN"Word Added Successfully"RESET);
                            break;

                        case 4:
                            printf("        Enter Word to Delete: ");
                            scanf("%s", word);
                            T = deletefromABR(T, word);
                            printf(GRN"     Process Complete"RESET);
                            pause();
                            break;

                        
                        case 5:
                            displayABRDictionary(T);
                            pause();

                            break;
                        
                        case 6:
                        /*
                            printf("Enter how many words to Display: ");
                            scanf("%d", &k);
                            mostFrequent(A, k);
                            break;
                        */
                        case 7:
                            printf("Enter number of word (n): ");
                            int n, v;
                            scanf("%d", &n);
                            printf("Enter number of distinct words (V): ");
                            scanf("%d", &v);
                            generateText(n, v);
                            FILE*fp = fopen("data.txt" , "r");
                            if(fp==NULL){
                                printf(RED"Error Opening File"RESET);
                            }else{
                                splitWordsFromFile(fp, &L, &A, &T, 3);
                            }
                            fclose(fp);
                            printf(GRN"Process Complete"RESET);
                            pause();
                            break;
                        case 8: 
                            printf("        Exiting to Main Menu............\n");
                            system(CLEAR_SCREEN);
                            loop2 = false;
                            break;
                        default:
                            printf(RED"         Invalid Option"RESET);
                            pause();
                            break;
                    }

                }while(loop2);
                break;
            case 4:
                FILE *f1 = fopen("output1.csv", "w");
                if (f1 == NULL) {
                    printf("Error opening file!\n");
                    fclose(f1);
                    break;
                }
                FILE *f3 = fopen("output3.csv", "w");
                if (f3 == NULL) {
                    printf("Error opening file!\n");
                    fclose(f1);
                    fclose(f3);
                    break;
                }

                clock_t start, end;
                double time1, time2, time3;

                fprintf(f1, "Number of Words, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
                fprintf(f3, "Number of Words, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
                printf(GRN"PROGRESS: \n" RESET);
                for(int n = 5000; n<=100000; n = n + 5000){
                    generateText(n, 10000);

                    FILE*f = fopen("data.txt" , "r");
                    freeList(L);  
                    L = NULL;
                    destroyArray(A); 
                    A = initialiseArray();
                    freeABR(T);  
                    T = NULL;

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

                    fprintf(f1, "%d,%f,%f,%f\n", n, time1, time2, time3);
                    fclose(f);

                    char word[50];
                    
                    sprintf(word, "word%d", rand() % 10000);

                    start = clock();
                    for(int w = 0; w <= 20; w++){                        
                        int freq = searchList(L, word);                        
                    }
                    end = clock();                    
                    time1 = (double)(end - start) / CLOCKS_PER_SEC / 20;    

                    start = clock();
                    for(int w = 0; w <= 2000; w++){                        
                        int freq = searchArray(A, word);               
                    }
                    end = clock();
                    time2 = (double)(end - start) / CLOCKS_PER_SEC / 2000;

                    start = clock();
                    for(int w = 0; w <= 2000; w++){
                        int freq = searchABR(T, word);
                    }
                    end = clock();
                    time3 = (double)(end - start) / CLOCKS_PER_SEC / 2000;

                    fprintf(f3, "%d,%f,%f,%f\n", n, time1, time2, time3);
                    double progress =(double)n / 100000 * 100;
                    printf("\r%.1f Percent Complete", progress);
                    fflush(stdout);

                }
                fclose(f1);
                fclose(f3);
                plotGraphOne();
                plotGraphThree();


                FILE *f2 = fopen("output2.csv", "w");
                if (f2 == NULL) {
                    printf("Error opening file!\n");
                    fclose(f2);
                    break;
                    
                }

                FILE *f4 = fopen("output4.csv", "w");
                if (f4 == NULL) {
                    printf("Error opening file!\n");
                    fclose(f2);
                    fclose(f4);
                    break;
                }


                fprintf(f2, "Number of Distinct Word, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
                fprintf(f4, "Number of Distinct Word, Dynamic Unsorted List, Sorted Fixed Array, Binary Search Tree\n");
                printf(GRN"\nPROGRESS: \n" RESET);

                for(int V = 1000; V<=100000; V = V + 5000){
                    generateText(50000, V);

                    FILE*f = fopen("data.txt" , "r");

                    start = clock();
                    splitWordsFromFile(f, &L, &A, &T, 1);
                    end = clock();
                    time1 = (double)(end - start) / CLOCKS_PER_SEC;

                    start = clock();
                    splitWordsFromFile(f, &L, &A, &T, 2);
                    end = clock();
                    time2 = (double)(end - start) / CLOCKS_PER_SEC;

                    start = clock();
                    splitWordsFromFile(f, &L, &A, &T, 3);
                    end = clock();
                    time3 = (double)(end - start) / CLOCKS_PER_SEC;

                    fprintf(f2, "%d,%f,%f,%f\n", V, time1, time2, time3);
                    fclose(f);

                    char word[50];
                    sprintf(word, "word%d", rand() % V);

                    start = clock();
                    int freq = searchList(L, word);
                    end = clock();                    
                    time1 = (double)(end - start) / CLOCKS_PER_SEC;

                    start = clock();
                    freq = searchArray(A, word);
                    end = clock();
                    time2 = (double)(end - start) / CLOCKS_PER_SEC;

                    start = clock();
                    freq = searchABR(T, word);
                    end = clock();
                    time3 = (double)(end - start) / CLOCKS_PER_SEC;

                    fprintf(f4, "%d,%f,%f,%f\n", V, time1, time2, time3);

                    double progress = (double)V / 100000 *100;
                    printf("\r%.1f Percent Complete", progress);
                    fflush(stdout);

                }
                fclose(f2);
                fclose(f4);
                plotGraphTwo();
                plotGraphFour();
                
                printf(GRN"\nProcess Complete\n"RESET);
                break;
            case 5:
                printf("GOODBYE\n");
                loop = false;
                break;
            default:    
                printf(RED"         Sorry, Section not yet available\n");
        }

    }while(loop);
    freeABR(T);
    freeList(L);

    return 0;
}

