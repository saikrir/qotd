
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUF_SIZE 64

char *contents_of_file(char *fname) {
    char buffer[BUF_SIZE];
    char *contents = malloc(sizeof(char) * BUF_SIZE * 10);

    FILE *fp = fopen(fname, "r");

    if (fp == NULL) {
        printf("File not found\n");
        return NULL;
    }

    int bytes_read=0;
    for (int ctr = 1; fgets(buffer, BUF_SIZE, fp); ctr++) {
        if (ctr % 10 == 0) {
            contents = (char *) realloc(contents, BUF_SIZE*ctr*10);
        }
        strncat(contents, buffer, BUF_SIZE);
        size_t read = strlen(buffer);
        bytes_read += read;
    }
    contents[bytes_read] = '\0';
    printf("File read %i bytes\n", bytes_read);

    fclose(fp);
    return contents;
}

int main() {
    char *path = "/home/skrao/Dev/quotes.txt";

    char *contents = contents_of_file(path);

    char *pch = strtok(contents, "\n");

   while(pch != NULL) {
       printf("%s\n", pch);
       pch = strtok(NULL, "\n");
   }

    free(contents);

    return EXIT_SUCCESS;
}
