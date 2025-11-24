#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define QUOTE_FILE "/home/skrao/Dev/quotes.txt"
#define BUF_SIZE 1024
#define LIST_SIZE 100

int get_rand_n(int upper_boumd)
{
    srand((unsigned)time(NULL));
    return rand() % (upper_boumd - 1);
}
char **load_file_contents(char *file_path, int *length)
{
    char **file_base = NULL;
    char *entry = NULL;
    char buf[BUF_SIZE];
    FILE *fp = NULL;
    int n_reads = 0;

    fp = fopen(file_path, "r");
    if (fp == NULL)
    {
        fputs("failed to read file", stderr);
        return NULL;
    }

    file_base = (char **)malloc(sizeof(char *) * LIST_SIZE);
    if (file_base == NULL)
    {
        puts("failed to allocate memory for files");
        return NULL;
    }

    while (!feof(fp))
    {
        entry = (char *)malloc(sizeof(char) * BUF_SIZE + 1);
        if (entry == NULL)
        {
            puts("failed to allocate memory to hold new quote");
            return NULL;
        }

        fgets(buf, BUF_SIZE, fp);
        strncpy(entry, buf, BUF_SIZE);

        if (n_reads % LIST_SIZE == 0)
        {
            file_base = realloc(file_base, sizeof(char *) * (LIST_SIZE + n_reads));
        }
        *(file_base + n_reads++) = entry;
    }

    *length = n_reads;
    fclose(fp);
    return file_base;
}

int main()
{
    int ctr = 0;
    char **quotes = load_file_contents(QUOTE_FILE, &ctr);

    char *qotd = quotes[get_rand_n(ctr)];

    printf("Qotd: %s\n", qotd);
    free(quotes);
    return EXIT_SUCCESS;
}