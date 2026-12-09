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

static inline void swap(Node** a, Node** b){
    Node* temp = *a;
    *a = *b; *b = temp;
}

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
static inline void sift_up(MinHeap* heap, int i){
    if(!heap) return;
    
    while(i > 0 && heap->arr[i]->freq < heap->arr[(i - 1) / 2]->freq){
        swap(&(heap->arr[i]), &(heap->arr[(i - 1) / 2]));
        i = (i - 1) / 2;
    }
}

static inline void sift_down(MinHeap* heap){
    if(!heap) return;

    size_t curr = 0;
    while (1) {
        size_t left = curr * 2 + 1;
        size_t right = curr * 2 + 2;
        size_t smallest = curr;

        if (left < heap->size && heap->arr[left]->freq < heap->arr[smallest]->freq){
            smallest = left;
        }
        if (right < heap->size && heap->arr[right]->freq < heap->arr[smallest]->freq){
            smallest = right;
        }
        if (smallest == curr) break;

        swap(&heap->arr[curr], &heap->arr[smallest]);
        curr = smallest;
    }
}
static inline void push(MinHeap* heap, Node* node){
    if(!heap || !node) return;

    heap->arr[heap->size++] = node;
    sift_up(heap, heap->size - 1);
}

static inline Node* pop(MinHeap* heap){
    if(!heap || heap->size == 0) return NULL;

    swap(&heap->arr[--heap->size], &heap->arr[0]);
    Node* temp = heap->arr[heap->size];
    heap->arr[heap->size] = NULL;
    sift_down(heap);

    return temp;
}


// huffman code for characters
static inline bool give_code(Node* root, unsigned char req, short depth, Code* path, Code* out){
    if(!root) return false;

    if(root->is_leaf){
        if(root->data == req){
            if(depth == 0){
                out->bits[0] = 1;
                out->len = 1;
                return true;
            }
            for(int i = 0; i < depth; i++){
                out->bits[i] = path->bits[i];
            }
            out->len = depth;
            return true;
        }
        return false;
    }
    
    path->bits[depth] = 0;
    if(give_code(root->left, req, depth + 1, path, out)) return true;

    path->bits[depth] = 1;
    if(give_code(root->right, req, depth + 1, path, out)) return true;

    return false;
}
