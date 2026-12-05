#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "array.h"
#include "common.h"
#include "tree.h"
#include "linked-list.h" 
#include <time.h>

// Main program: menu to choose a data structure (list, array or tree) or to generate the graphs
int main(){

    // the three dictionaries: T is the tree, A is the array and L is the list
    Tree *T = NULL;
    Array *A = initialiseArray();
    List *L = NULL;
    // loop keeps the main menu running until the user chooses Exit
    bool loop = true;
    do{
        printf("          "WHT "SELECT DATA STRUCTURE\n"RESET );
        printf(CYAN"            [1]"RESET"Dynamic Linked List\n");
        printf(CYAN"            [2]"RESET"Fixed Length Array\n");
        printf(CYAN"            [3]"RESET"Binary Search Tree\n");
        printf(CYAN"            [4]"RESET"Generate Graphs\n");
        printf(CYAN"            [5]"RESET"Exit\n");

        printf("            Select Option: ");
      
       
        // loop1 and loop2 keep the sub-menus running, opt1 to opt4 store the choices of the user
        bool loop1 = true;
        bool loop2 = true;
        int opt2, opt1, opt3, opt4;
        // word stores the words typed by the user
        char word[MAXWORD];
        
        // choice of the main menu
        scanf("%d", &opt1);
        printf("\n");
        printf("\n");
        switch(opt1){

            // menu of the dynamic linked list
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
                    // choice of the sub-menu
                    scanf("%d", &opt2);

                    switch(opt2){
                        case 1:
                            
                            // read the file input.txt and build the dictionary from it
                            FILE *f = fopen("input.txt", "r");
                            // if the file cannot be opened, we print the reason and go back to the menu
                            if (f == NULL) {
                                perror("input.txt");
                                break;
                            }
                            splitWordsFromFile(f, &L, &A, &T, 1);
                            fclose(f);
                            pause();
                            break;
                        case 2:
                            
                            // search for a word, it is put in lowercase because the dictionary only contains lowercase words
                            printf("Enter Word to Search for: ");
                            scanf("%s", word);
                            lowercase(word);

                            // the function returns -1 if the word is not in the dictionary
                            int freq = searchList(L, word);

                            if(freq == -1){
                                printf(RED"Word not found on Dictionary"RESET);
                            }else{
                                printf(GRN"Seach Complete:"RESET"The word"GRN" %s "RESET"has a Freq of"GRN" %d " RESET, word, freq);
                            }
                            pause();
                            break;
                        case 3:
                            // add a word: it is inserted if it is absent, otherwise its frequency is increased
                            printf("Enter Word to Add ");
                            scanf("%s", word);
                            L = addtoList(L, word);
                            printf(GRN"Word Added Successfully"RESET);
                            break;
                        case 4:
                            // delete a word from the dictionary
                            printf("Enter Word to Delete: ");
                            scanf("%s", word);
                            L = deletefromList(L, word);
                            pause();
                            break;
                        
                        case 5:
                            // display all the words with their frequencies
                            displayListDictionary(L);
                            pause();
                            break;
                        
                        case 6:
                            // display the k most frequent words
                            printf("Enter how many words to Display: ");
                            int k;
                            scanf("%d", &k);
                            mostFrequentList(L, k);
                            pause();
                            break;
                        case 7:
                            // generate a random text of n words taken from V distinct words, then add its words to the dictionary
                            printf("Enter number of word (n): ");
                            int n, v;
                            scanf("%d", &n);
                            printf("Enter number of distinct words (V): ");
                            scanf("%d", &v);
                            generateText(n, v);
                            // open the generated text and add its words to the dictionary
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
                            // go back to the main menu
                            printf("Exiting to Main Menu............\n");
                            system(CLEAR_SCREEN);
                            loop1 = false;
                            break;
                        default:
                            // invalid choice
                            printf(RED"Invalid Option"RESET);
                            pause();
                            break;
                    }

                }while(loop1);
                break;
            // menu of the fixed length array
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
                    // choice of the sub-menu
                    scanf("%d", &opt2);

                    switch(opt2){
                        case 1:
                            
                            // read the file input.txt and build the dictionary from it
                            FILE*f = fopen("input.txt", "r");
                            splitWordsFromFile(f, &L, &A, &T, 2);
                            fclose(f);
                            pause();
                            break;
                        case 2:
                            
                            // search for a word, it is put in lowercase because the dictionary only contains lowercase words
                            printf("            Enter Word to Search for: ");
                            scanf("%s", word);
                            lowercase(word);

                            // the function returns -1 if the word is not in the dictionary
                            int freq = searchArray(A, word);

                            if(freq == -1){
                                printf(RED"         Word not found on Dictionary"RESET);
                            }else{
                                printf(GRN"         Seach Complete:"RESET"The word"GRN" %s "RESET"has a Freq of"GRN" %d " RESET, word, freq);
                            }
                            pause();
                            break;
                        case 3:
                            // add a word: it is inserted at its sorted position if it is absent, otherwise its frequency is increased
                            printf("Enter Word to Add ");
                            scanf("%s", word);
                            A = addtoArray(A, word);
                            printf(GRN"Word Added Successfully"RESET);
                            break;
                        case 4:
                            // delete a word from the dictionary
                            printf("            Enter Word to Delete: ");
                            scanf("%s", word);
                            A = deletefromArray(A, word);
                            pause();
                            break;
                        
                        case 5:
                            // display all the words with their frequencies
                            displayArrayDictionary(A);
                            pause();
                            break;
                        
                        case 6:
                            // display the k most frequent words
                            printf("            Enter how many words to Display: ");
                            int k;
                            scanf("%d", &k);
                            mostFrequent(A, k);
                            pause();
                            break;
                        case 7:
                            // generate a random text of n words taken from V distinct words, then add its words to the dictionary
                            printf("Enter number of word (n): ");
                            int n, v;
                            scanf("%d", &n);
                            printf("Enter number of distinct words (V): ");
                            scanf("%d", &v);
                            generateText(n, v);
                            // open the generated text and add its words to the dictionary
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
                            // go back to the main menu
                            printf("Exiting to Main Menu............\n");
                            system(CLEAR_SCREEN);
                            loop1 = false;
                            break;
                        default:
                            // invalid choice
                            printf(RED"         Invalid Option"RESET);
                            pause();
                            break;
                    }

                }while(loop1);
                break;

            // menu of the binary search tree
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
                    // choice of the sub-menu
                    scanf("%d", &opt3);

                    switch(opt3){
                        case 1:
                        
                            // read the file input.txt and build the dictionary from it
                            FILE*f = fopen("input.txt", "r");
                            splitWordsFromFile(f, &L, &A, &T, 3);
                            fclose(f);
                            pause();
                            break;
                        case 2:
                            
                            // search for a word, it is put in lowercase because the dictionary only contains lowercase words
                            printf("        Enter Word to Search for: ");
                            scanf("%s", word);
                            lowercase(word);

                            // the function returns -1 if the word is not in the dictionary
                            int freq = searchABR(T, word);

                            if(freq == -1){
                                printf(RED"         Word not found on Dictionary"RESET);
                            }else{
                                printf(GRN"         Seach Complete:"RESET"The word"GRN" %s "RESET"has a Freq of"GRN" %d " RESET, word, freq);
                            }
                            pause();
                            break;
                         case 3:
                            // add a word: it is inserted if it is absent, otherwise its frequency is increased
                            printf("Enter Word to Add ");
                            scanf("%s", word);
                            T = addtoABR(T, word);
                            printf(GRN"Word Added Successfully"RESET);
                            break;

                        case 4:
                            // delete a word from the dictionary
                            printf("        Enter Word to Delete: ");
                            scanf("%s", word);
                            T = deletefromABR(T, word);
                            printf(GRN"     Process Complete"RESET);
                            pause();
                            break;
                        case 5:
                            // display all the words with their frequencies in alphabetical order
                            displayABRDictionary(T);
                            pause();

                            break;
                        
                        case 6:
                            // display the k most frequent words
                            int k;
                            printf("Enter how many words to Display: ");
                            scanf("%d", &k);
                            mostFrequentBST(A, k);
                            break;
                        
                        case 7:
                            // generate a random text of n words taken from V distinct words, then add its words to the dictionary
                            printf("Enter number of word (n): ");
                            int n, v;
                            scanf("%d", &n);
                            printf("Enter number of distinct words (V): ");
                            scanf("%d", &v);
                            generateText(n, v);
                            // open the generated text and add its words to the dictionary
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
                            // go back to the main menu
                            printf("        Exiting to Main Menu............\n");
                            system(CLEAR_SCREEN);
                            loop2 = false;
                            break;
                        default:
                            // invalid choice
                            printf(RED"         Invalid Option"RESET);
                            pause();
                            break;
                    }

                }while(loop2);
                break;
            // menu of the experiments
            case 4:

                // each option measures the times of the three structures and draws the graphs
                printf("           "WHT "TIMINGS AND GRAPHS FOR BUILDING DICTIONARY AND WORD SEARCHING\n"  RESET);
                printf(CYAN"            [1]"RESET"Best Case Scenario \n");
                printf(CYAN"            [2]"RESET"Average Case Scenario with varying n and V\n");
                printf(CYAN"            [3]"RESET"Worst Case Scenario\n");
                printf("Select Option: ");


                // choice of the experiment
                scanf("%d", &opt4);
                    switch(opt4){
                        case 1:
                           // best case: texts made of one single distinct word
                           bestCase();
                           break;
                        case 2:
                            // average case: random texts, first with n varying then with V varying
                            plotGraph();
                            break;
                        case 3:
                            // worst case: texts made of different words in decreasing order
                            worstCase();
                            break;
                        default:
                            printf(RED"         Invalid option\n"RESET);
                            break;
                        }
                break;
            // exit
            case 5:
                printf("GOODBYE\n");
                loop = false;
                break;
            // invalid choice of the main menu
            default:    
                printf(RED"         Sorry, Section not yet available\n");
                break;
        }

    }while(loop);
    // free the memory used by the tree and the list before the program ends
    freeABR(T);
    freeList(L);    
    return 0;
}
