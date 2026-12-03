#include <stdio.h>
#include <stdlib.h>

// can automate this cleanly
// #define TEST_MALLOC (x) if(!x) return NULL;

typedef struct Node{
    int data;
    struct Node* left;
    struct Node* right;
} Node;

int main(){
    FILE* f = fopen("susFile.txt", "rb");

    if(!f){
        perror("File opening failed.");
        return EXIT_FAILURE;
    }
    
    size_t freq[256] = {0};
    int ch;
    size_t distincts = 0;
    while((ch = fgetc(f)) != EOF){
        if(freq[ch] == 0){
            distincts++;
        }
        freq[ch]++;        
    }




    Node* node = malloc(sizeof(Node));
    // check malloc
    node->data = 5;
    node->left = malloc(sizeof(Node));
    Node* left = node->left;
    left->data = 10;

    printf("parent: %d, child: %d, child but through parent:%d\n", node->data, left->data, node->left->data);





    if(distincts == 0){
        perror("Given File is Empty.");
        return EXIT_FAILURE;
    }


    // debug
    printf("Total Distincts: %zu\n\n", distincts);
    for(int i = 0; i < 256; i++){
        if(freq[i] == 0) continue;

        printf("Char %c appears %zu times\n", (char)i, freq[i]);
    }

    fclose(f);
    return 0;
}