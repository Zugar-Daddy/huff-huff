#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "./Structs.h"

void swap(Node** a, Node** b){
    Node* temp = *a;
    *a = *b; *b = temp;
}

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
bool give_code(Node* root, unsigned char req, short depth, Code* path, Code* out){
    if(!root) return false;

    if(root->is_leaf){
        if(root->data == req){
            if(depth == 0){
                out->bits[0] = 0;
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

int main(int argc, char* argv[]){
    // called via "huff-huff compress susFile.txt"
    // decompress via "huff-huff decompress susFile.huff"

    if(argc < 3){
        printf("Usage: %s <huff-huff> <compress/decompress> <file-name-with-extension>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* extension = return_extension(argv[2]);
    char* name = return_name(argv[2]);

    if(name[0] == '\0'){
        printf("Invalid File Name.\n");
        return EXIT_FAILURE;
    }

    if(strcmp(argv[1], "decompress") == 0){
        if(strcmp(extension, ".huff") == 0){
            // decompress
            // layout: File extension length: n followed by '.' then n - 1 extension
            // total_bytes of size_t
            // distincts
            // unsigned char 0 - 255 followed by its frequency size_t



            // decompress
            return EXIT_SUCCESS;            
        }
        else{
            printf("Can't decompress a non \".huff\" file.\n");
            free(name);
            return EXIT_FAILURE;
        }
    }

    // compress
    else if(strcmp(argv[1], "compress") == 0){
        // file handling
        FILE* f = fopen(argv[2], "rb");
        if(!f){
            printf("File %s opening failed.", argv[2]);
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

        // making tree + noting total bytes for code header
        size_t total_bytes = 0;
        for(int i = 0; i < 256; i++){
            if(freq[i] == 0) continue;

            total_bytes += freq[i];
            push(&heap, makeNode(freq[i], i));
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
        Code path = {0};

        Node* root = pop(&heap);

        for(int i = 0; i < 256; i++){
            if(freq[i] == 0) continue;
            
            give_code(root, i, 0, &path, &code_table[i]);        
        }
        free_tree(root);

        // shenanigan for concatenation
        char out_name[256];
        snprintf(out_name, sizeof(out_name), "%s.huff", name);

        // writing it out
        FILE* out = fopen(out_name, "wb");
        if(!out) {
            fclose(f);
            free(name);
            return EXIT_FAILURE;
        }

        // for decoder, writing freq and totalbytes to file
        size_t ext_len = strlen(extension);
        fwrite(&ext_len, sizeof(size_t), 1, out);
        fwrite(extension, sizeof(char), ext_len, out);
        fwrite(&total_bytes, sizeof(size_t), 1, out);
        fwrite(&distincts, sizeof(distincts), 1, out);

        for(int i = 0; i < 256; i++){
            if(freq[i] == 0) continue;

            fputc(i, out);
            fwrite(&freq[i], sizeof(size_t), 1, out);
        }

        rewind(f);

        // now we have code, writing it in file by looking in code table
        // write codes into 8 bits
        // then pack that bit in the unsigned char buf
        // 3 cases: perfect fit- do nothing move on

        // bit is unfilled and the next bit has more size than remaining bits-
        // pack the remaining part in the byte and store rest for the next byte

        // last bit remained, pad the remaining with 0,
        // the header's total_bytes will take care of it, and not read remaining 0s

        int in; short curr_size = 0;
        unsigned char buf = 0;
        while((in = fgetc(f)) != EOF){

            for(int i = 0; i < code_table[(unsigned char)in].len; i++){
                buf = (unsigned char)(buf << 1) | code_table[(unsigned char)in].bits[i];
                curr_size++;

                if(curr_size == 8){
                    putc(buf, out);
                    curr_size = 0; buf = 0;
                }
            }
        }
        if(curr_size > 0){
            for(int i = 0; i < 8 - curr_size; i++){
                buf = (unsigned)(buf << 1) | 0;
            }
            putc(buf, out);
        }

        fclose(f); fclose(out);

        printf("Compression of %s successful!\n", name);
        free(name); // free(extension);

        return EXIT_SUCCESS;
    }
    else{
        printf("Usage: %s <huff-huff> <compress/decompress> <file-name-with-extension>\n", argv[0]);
        free(name);
        return EXIT_FAILURE;
    }

    // all branches return so no return here, if code comes here something's wrong
    printf("something is wrong\n");
    return EXIT_FAILURE;    
}