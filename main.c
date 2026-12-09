#include <stdio.h>
#include "./Structs.h"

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



            FILE* f = fopen(argv[2], "rb");
            if(!f){
                printf("File %s opening failed.", argv[2]);
                free(name);
                return EXIT_FAILURE;
            }

            char* real_ext = NULL;
            size_t ext_len, total_bytes; int distincts;
            size_t freq[256] = {0};

            fread(&ext_len, sizeof(size_t), 1, f);
            real_ext = malloc(ext_len + 1);
            if(!real_ext){
                fclose(f);
                free(name);
                return EXIT_FAILURE;
            }
            fread(real_ext, sizeof(char), ext_len, f);
            real_ext[ext_len] = '\0';
            fread(&total_bytes, sizeof(size_t), 1, f);
            fread(&distincts, sizeof(int), 1, f);

            for(int i = 0; i < distincts; i++){
                if(total_bytes <= 0) break;
                unsigned char token = fgetc(f);
                fread(&freq[token], sizeof(size_t), 1, f);
            }

            // now repeat process, make tree
            MinHeap heap = {0};

            for(int i = 0; i < 256; i++){
                if(freq[i] == 0) continue;

                push(&heap, makeNode(freq[i], i));
            }

            for(int i = 0; i < distincts - 1; i++){
                if(!merge(&heap)){
                    return EXIT_FAILURE;
                }
            }
            
            Node* root = pop(&heap);

            // opening decompressed file
            char out_name[256];
            snprintf(out_name, sizeof(out_name), "%s_decoded%s", name, real_ext);
            free(real_ext);
            FILE* out = fopen(out_name, "wb");
            if(!out){
                free(name);
                fclose(f);
                free_tree(root);
                return EXIT_FAILURE;
            }

            // now the pointer is at the first file byte, we should use its bits and traverse our root
            // when is_leaf = true, we write that to the out file

            int byte;
            if(distincts == 1){
                while(total_bytes > 0 && (byte = fgetc(f)) != EOF){
                    for(int i = 0; i < 8; i++){
                        fputc(root->data, out);
                        if(--total_bytes == 0) break;
                    }
                }
            }
            else{
                Node* ptr = root;
                while(total_bytes > 0 && (byte = fgetc(f)) != EOF){
                    for(int i = 0; i < 8; i++){
                        int bit = (byte >> (7 - i)) & 1;

                        if(bit == 0) ptr = ptr->left;
                        else ptr = ptr->right;

                        if(ptr->is_leaf){
                            fputc(ptr->data, out);
                            ptr = root;
                            if(--total_bytes == 0) break;
                        }
                    }
                }
            }
            printf("Decompression of %s successful.", name);

            free_tree(root); free(name);
            fclose(out); fclose(f);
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
            free(name);
            return EXIT_FAILURE;
        }
        
        // noting frequencies
        int ch; size_t freq[256] = {0}; int distincts = 0;    
        while((ch = fgetc(f)) != EOF){
            if(freq[ch] == 0){
                distincts++;
            }
            freq[ch]++;        
        }
        if(distincts == 0){
            perror("Given File is Empty.");
            fclose(f);
            free(name);
            return EXIT_FAILURE;
        }


        // Heap
        MinHeap heap = {0};

        // making tree + noting total bytes for code header
        size_t total_bytes = 0;
        for(int i = 0; i < 256; i++){
            if(freq[i] == 0) continue;

            total_bytes += freq[i];
            push(&heap, makeNode(freq[i], i));
        }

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
        snprintf(out_name, sizeof(out_name), "%s_compressed.huff", name);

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