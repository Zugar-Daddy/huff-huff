#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct Node{
    bool is_leaf;
    size_t freq;
    unsigned char data;
    struct Node* left;
    struct Node* right;
} Node;


typedef struct MinHeap{
    Node* arr[256];
    size_t size;
} MinHeap;


typedef struct Code{
    unsigned char bits[256];
    int len;
} Code;

static inline char* return_name(const char* file){
    int n = 0;
    while(file[n] != '.' && file[n] != '\0'){
        n++;
    }

    char* name = (char*)malloc(n + 1);
    if(!name) return NULL;    

    memcpy(name, file, n);
    name[n] = '\0';

    return name;
}

static inline char* return_extension(char* file){
    while(*file != '.' && *file != '\0'){
        file++;
    }    
    return file;
}

static inline void free_tree(Node* root){
    if(!root) return;
    
    free_tree(root->left); free_tree(root->right);
    free(root);
}