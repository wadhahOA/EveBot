//
// Created by turcat on 11/02/23.
//

#ifndef EVE_EVE1_H
#define EVE_EVE1_H



#include <stdbool.h>
#define THRESHOLD 0.9 // Similarity threshold for fuzzy search
#define MIN_LENGTH 4 // Minimum length for input string to be considered for fuzzy search
#define MAX_RESP 4
#define DB_NAME "dataset.txt"


typedef struct {
    char *input;
    char **responses;
    int contextual;
    size_t nb_resp;

}record;


bool isPunc(char c);

int min(int x, int y, int z);

void upper_case(char *str);

void remove_redundant(char *str);

void clean_str(char * str);

int levenshtein_distance(const char *s, int len_s, const char *t, int len_t);

double fuzzy_similarity(const char *s, int len_s, const char *t, int len_t);

int find_match(const char* input,record* knowledgebase,const size_t knowledgebasesize);




#endif //EVE_EVE1_H
