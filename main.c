#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node{
    bool is_leaf;
    size_t freq;
    unsigned char data;
    struct Node* left;
    struct Node* right;
} Node;


void swap(Node** a, Node** b){
    Node* temp = *a;
    *a = *b; *b = temp;
}

typedef struct MinHeap{
    Node* arr[256];
    size_t size;
} MinHeap;

void sift_up(MinHeap* heap, int i){
    if(!heap) return;
    
    while(i > 0 && heap->arr[i]->freq < heap->arr[(i - 1) / 2]->freq){
        swap(&(heap->arr[i]), &(heap->arr[(i - 1) / 2]));
        i = (i - 1) / 2;
    }
}

void sift_down(MinHeap* heap){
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
void push(MinHeap* heap, Node* node){
    if(!heap || !node) return;

    heap->arr[heap->size++] = node;
    sift_up(heap, heap->size - 1);
}

Node* pop(MinHeap* heap){
    if(!heap || heap->size == 0) return NULL;

    swap(&heap->arr[--heap->size], &heap->arr[0]);
    Node* temp = heap->arr[heap->size];
    heap->arr[heap->size] = NULL;
    sift_down(heap);

    return temp;
}

Node* makeNode(size_t freq, int data){
    Node* node = malloc(sizeof(Node));
    if(!node) return NULL;
    if(data != -1){
        node->data = (char) data;
        node->is_leaf = true;
    }
    else{
        node->is_leaf = false;
    }
    node->freq = freq;
    node->left = NULL; node->right = NULL;
    return node;
}

// building tree
Node* merge(MinHeap* heap){
    Node* left = pop(heap);
    Node* right = pop(heap);

    Node* new = NULL;
    if(left && right){
        new = makeNode(left->freq + right->freq, -1);
        if(!new){
            return NULL;
        }
        new->left = left;
        new->right = right;
    }
    push(heap, new);

    return new;
}

// huffman code for characters
typedef struct Code{
    unsigned char bits[256];
    int len;
} Code;

bool give_code(Node* root, unsigned char req, short depth, Code* path, Code* out){
    if(!root) return false;

    if(root->is_leaf){
        if(root->data == req){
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

int main(){
    // file handling
    FILE* f = fopen("susFile.txt", "rb");
    if(!f){
        perror("File opening failed.");
        return EXIT_FAILURE;
    }
    
    // noting frequencies
    int ch; size_t freq[256] = {0}, distincts = 0;    
    while((ch = fgetc(f)) != EOF){
        if(freq[ch] == 0){
            distincts++;
        }
        freq[ch]++;        
    }
    if(distincts == 0){
        perror("Given File is Empty.");
        fclose(f);
        return EXIT_FAILURE;
    }


    // Heap
    MinHeap heap;
    heap.size = 0;

    // debug
    printf("Total Distincts: %zu\nUnsorted Elements:\n", distincts);
    for(int i = 0; i < 256; i++){
        if(freq[i] == 0) continue;

        push(&heap, makeNode(freq[i], i));        
        printf("Char %c appears %zu times\n", (char)i, freq[i]);
    }
    putchar('\n');

    // n elements take n - 1 merges
    for(int i = 0; i < distincts - 1; i++){
        if(!merge(&heap)){
            return EXIT_FAILURE;
        }
    }
    

    // Merge is done, now we traverse
    Code code_table[256] = {0};
    Code path = {0, 0};

    Node* root = pop(&heap);
    for(int i = 0; i < 256; i++){
        if(freq[i] == 0) continue;
        
        give_code(root, i, 0, &path, &code_table[i]);
    }
    



    // heapSort
    // Node* arr[distincts];
    // for(int i = 0; i < distincts; i++){
    //     Node* temp = pop(&heap);
    //     arr[i] = temp;
    // }

    // Debug x2
    // printf("Sorted Elements:\n");
    // for(int i = 0; i < distincts; i++){
        // printf("Char %c appears %zu times\n", heap.arr[i]->data, heap.arr[i]->freq);        
        // printf("Char %c appears %zu times\n", arr[i]->data, arr[i]->freq);        
    // }

    fclose(f);
    return 0;
}