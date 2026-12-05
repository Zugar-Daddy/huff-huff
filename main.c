#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

// #define TEST_MALLOC(x) do { \
//     if (!(x)) { \
//         return EXIT_FAILURE; \
//     } \
// } while (0)


typedef struct Node{
    size_t freq;
    unsigned char data;
    struct Node* left;
    struct Node* right;
} Node;

// comparator for qsort
// int compare_nodes(const void *a, const void *b){
//     Node* nodeA = *(Node**) a;
//     Node* nodeB = *(Node**) b;
//     return (nodeA->freq - nodeB->freq);
// }

void swap(Node** a, Node** b){
    Node* temp = *a;
    *a = *b; *b = temp;
}

// IMPlement heap sort, MIND BLOWNN
typedef struct MinHeap{
    Node* arr[256];
    size_t size;
} MinHeap;

void sift_up(MinHeap* heap, int i){
    if(!heap) return;
    
    while(i > 0 && heap->arr[i]->freq < heap->arr[i / 2]->freq){
        swap(&(heap->arr[i]), &(heap->arr[i / 2]));
        i /= 2;
    }
}

void sift_down(MinHeap* heap){
    if(!heap) return;

    int curr = 0;
    short is_left = 1;
    int greater_child = heap->arr[curr * 2 + 1]->freq > heap->arr[curr * 2 + 2]->freq ? 
                           (is_left = 1, curr * 2 + 1) : (is_left = 0, curr * 2 + 2);

    while(greater_child < heap->size && heap->arr[curr]->freq > heap->arr[greater_child]->freq){
        swap(&heap->arr[curr], &heap->arr[greater_child]);
        curr = greater_child;
        greater_child = heap->arr[curr * 2 + 1]->freq > heap->arr[curr * 2 + 2]->freq ? 
                           (is_left = 1, curr * 2 + 1) : (is_left = 0, curr * 2 + 2);
    }

}
void push(MinHeap* heap, Node* node){
    if(!heap || !node) return;

    heap->arr[heap->size++] = node;
    sift_up(heap, heap->size - 1);
}

void pop(MinHeap* heap){
    if(!heap) return;
    // Node temp = *(heap->arr[0]);

    swap(&heap->arr[heap->size - 1], &heap->arr[0]);
    free(heap->arr[heap->size - 1]);
    heap->arr[--heap->size] = NULL;
    sift_down(heap);

    // return temp;
}


Node* makeNode(size_t freq, int data){
    Node* node = malloc(sizeof(Node));
    if(!node) return NULL;
    node->data = (char) data;
    node->freq = freq;
    node->left = NULL; node->right = NULL;
    return node;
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

    // sorting
    // qsort(heap.arr, distincts, sizeof(Node*), compare_nodes);

    // debug x2
    // Node* arr[distincts];
    // for(int i = 0; i < distincts; i++){
    //     Node temp = pop(&heap);
    //     arr[i] = &temp;
    // }

    printf("Sorted Elements:\n");
    for(int i = 0; i < distincts; i++){
        printf("Char %c appears %zu times\n", heap.arr[i]->data, heap.arr[i]->freq);        
        // printf("Char %c appears %zu times\n", arr[i]->data, arr[i]->freq);        
    }

    fclose(f);
    return 0;
}