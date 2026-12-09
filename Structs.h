#include <stdlib.h>
#include <stdbool.h>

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

typedef struct BitWriter{
    unsigned char buf;
    int count;
} BitWriter;

static inline char* return_extension(char* file){
    while(*file != '.'){
        file++;
    }
    return file;
}