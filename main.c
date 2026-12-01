#include <stdio.h>
#include <stdlib.h>

int main(){
    // FILE* f = fopen("susFile.txt", "rb");
    FILE* f = fopen("susFile.txt", "r");
    int* buffer = (int*) malloc(2 * sizeof(int));

    if(buffer == NULL){
        fclose(f);
        return 1;
    }
    // fread(buffer, 4, 2, f);g
    fscanf(f, "%d %d", &buffer[0], &buffer[1]);
    printf("%d", buffer[0]);




    fclose(f);
    free(buffer);
    return 0;
}