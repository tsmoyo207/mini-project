#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"
#include "common.h"


// Function to add a word to the tree or increase its frequency if it already exists
// it returns the root of the tree (which only changes when the tree was empty)
Tree *addtoABR(Tree *T, char word[]){
    // C goes down the tree to find the place of the word and prev is the parent of C
    // last_move remembers the last direction taken: -1 for left and 1 for right
    Tree *prev = NULL;
    Tree *C = T;
    int last_move = 0; 
    // go down the tree until we find the word or reach an empty place
    while( C != NULL){
        // the word comes before the current word, so we go to the left subtree
        if(strcmp(word, C->dict.word) < 0){
            prev = C;
            C = C->left;
            last_move = - 1;
        }else{
            // the word comes after the current word, so we go to the right subtree
            if((strcmp(word, C->dict.word) > 0)){
                prev = C;
                C = C->right;
                last_move = 1;
            }else{
                // the word is already in the tree, so we only increase its frequency
                C->dict.freq = C->dict.freq + 1;
                break;
            }
        }
    }
    // the word was not found, so we create a new node and attach it to prev
    if(C == NULL){
        Tree *newNode = (Tree*)malloc(sizeof(Tree));
        strcpy(newNode->dict.word , word);
        newNode->dict.freq = 1;
        newNode->left = NULL;
        newNode->right =NULL;
        // the tree was empty, so the new node becomes the root
        if (prev == NULL){
            T = newNode;
        }else{
            // attach the new node on the side where we went down last
            if(last_move == -1){
                prev->left = newNode;
            }else{
                if(last_move == 1){
                    prev->right = newNode;
                }
            }
        }
    }
    // return the root of the tree
    return  T;
}

// Procedure to display the dictionary in alphabetical order with an in-order traversal
// left subtree first, then the node itself, then the right subtree
void displayABRDictionary(Tree *t ){
    if(t != NULL){
        if(t->left != NULL){
            displayABRDictionary(t->left);
        }
        printf("        %-10s  :%d\n", t->dict.word, t->dict.freq);
        if(t->right != NULL){
            displayABRDictionary(t->right);
        }
    }
}

// Function to delete a word from the tree, it returns the root of the tree after the deletion
Tree *deletefromABR(Tree *T, char word[]){
    // the word is not in the tree, so there is nothing to delete
    if(T == NULL){
        return NULL;
    }
    // the word is in the left subtree, so we delete it from there
    if(strcmp(word, T->dict.word) < 0){
        T->left = deletefromABR(T->left, word);
    }else{
        // the word is in the right subtree, so we delete it from there
        if(strcmp(word, T->dict.word) > 0){
            T->right = deletefromABR(T->right, word);
        }else{
            // the node was found, first case: it is a leaf, so we simply free it
            if(T->left == NULL && T->right == NULL){
                free(T);
                return NULL;
            }else{
                // second case: the node has only a right child, which takes the place of the node
                if(T->left == NULL){
                    Tree *temp = T->right;
                    free(T);
                    return temp;
                }else{ 
                    // second case: the node has only a left child, which takes the place of the node
                    if(T->right == NULL){
                        Tree *temp = T->left;
                        free(T);
                        return temp;
                    }else{
                        // third case: the node has two children
                        // we look for its successor, the smallest word of the right subtree, which is its leftmost node
                        Tree *temp = T->right;

                        while(temp->left != NULL){
                        temp = temp->left;
                        }

                        // the node takes the content of its successor, then the successor is deleted from the right subtree
                        T->dict = temp->dict;
                        T->right = deletefromABR(T->right, temp->dict.word);
                    }
                }
            }
        }
    }
    // return the root of the subtree after the deletion
    return T;
}

// Function to search for a word in the tree and return its frequency, or -1 if the word is not found
int searchABR(Tree *T, char word[]){
    if(T == NULL){
        return -1;
    }
    // freq stays at -1 if the word is not found
    int freq = -1;

    // go down the tree: to the left if the word comes before the current word, to the right if it comes after
    while(T != NULL){
        if(strcmp(word, T->dict.word) < 0){
            T = T->left;
        }else{
            if(strcmp(word, T->dict.word) > 0){
            T = T->right;
            }else{
                // the word was found
                freq = T->dict.freq;
                break;
            }
        }
    }
    return freq;
}


// Function to find the highest frequency in the tree with an in-order traversal
// fmax is the highest frequency found so far (we call the function with 0)
int maxFreqABR(Tree *T, int fmax){
    if(T != NULL){
        fmax = maxFreqABR(T->left, fmax);
        if(T->dict.freq > fmax){
            fmax = T->dict.freq;
        }
        fmax = maxFreqABR(T->right, fmax);
    }
    return fmax;
}

// Procedure to free all the nodes of the tree
// the two subtrees are freed before the node itself (post-order traversal)
void freeABR(Tree *t){
    if(t == NULL){
        return;
    }
    freeABR(t->left);
    freeABR(t->right);
    free(t);

}

/* counts the nodes of the tree */
int countNodesABR(Tree *T){
    if(T == NULL){
        return 0;
    }
    return 1 + countNodesABR(T->left) + countNodesABR(T->right);
}

/* in-order traversal: stores the address of each node in tab */
void fillNodesABR(Tree *T, Tree **tab, int *pos){
    if(T != NULL){
        fillNodesABR(T->left, tab, pos);
        tab[*pos] = T;
        (*pos)++;
        fillNodesABR(T->right, tab, pos);
    }
}

// Procedure to display the k most frequent words of the tree using counting sort
// it works like mostFrequentList but the nodes are first collected in an array
void mostFrequentBST(Tree *T, int k) {
    int n = 0, max = 0;

    /* 1. Count the nodes (n) and find the highest frequency (max) */
    n = countNodesABR(T);
    max = maxFreqABR(T, 0);
    if (n == 0 || k <= 0) return;

    /* 2. Allocations */
    Tree **nodes = malloc(n * sizeof(Tree *));
    Tree **sorted = malloc(n * sizeof(Tree *));
    int *start = calloc(max + 1, sizeof(int));
    if (!nodes || !sorted || !start) {
        free(nodes);
        free(sorted);
        free(start);
        printf(RED"Memory Allocation Failed"RESET);
        return;
    }

    /* 3. Put the nodes in an array (in-order traversal) */
    int pos = 0;
    fillNodesABR(T, nodes, &pos);

    /* 4. Counting: how many words have each frequency....counting sort */
    for (int i = 0; i < n; i++)
        start[nodes[i]->dict.freq]++;

    /* 5. Cumulative positions, highest frequency first */
    pos = 0;
    for (int f = max; f >= 1; f--) {
        int c = start[f];
        start[f] = pos;
        pos += c;
    }

    /* 6. Place each node at its position */
    for (int i = 0; i < n; i++)
        sorted[start[nodes[i]->dict.freq]++] = nodes[i];

    /* 7. Print the k most frequent */
    for (int i = 0; i < k && i < n; i++)
        printf("%d. %s : %d\n", i + 1, sorted[i]->dict.word, sorted[i]->dict.freq);

    /* 8. Free the helper arrays (not the tree nodes) */
    free(nodes);
    free(sorted);
    free(start);
}












