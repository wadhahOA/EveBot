//
// Created by turcat on 11/02/23.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#include "eve1.h"

record KnowledgeBase[] = {
        {"WHAT IS YOUR NAME",
                {"MY NAME IS EVE.",
                        "YOU CAN CALL ME EVE.",
                        "WHY DO YOU WANT TO KNOW MY NAME?"}
        },

        {"HI",
                {"HI THERE!",
                        "HOW ARE YOU?",
                        "HI!"}
        },

        {"HOW ARE YOU",
                {"I'M DOING FINE!",
                        "I'M DOING WELL AND YOU?",
                        "WHY DO YOU WANT TO KNOW HOW AM I DOING?"}
        },

        {"WHO ARE YOU",
                {"I'M AN A.I PROGRAM.",
                        "I THINK THAT YOU KNOW WHO I'M.",
                        "WHY ARE YOU ASKING?"}
        },

        {"ARE YOU INTELLIGENT",
                {"YES, OF COURSE.",
                        "WHAT DO YOU THINK?",
                        "ACTUALLY, I'M VERY INTELLIGENT!"}
        },

        {"ARE YOU REAL",
                {"DOES THAT QUESTION REALLY MATTER TO YOU?",
                        "WHAT DO YOU MEAN BY THAT?",
                        "I'M AS REAL AS I CAN BE."}
        }
};

const size_t nKnowledgeBaseSize = sizeof(KnowledgeBase)/sizeof(record);

bool isPunc(char c) {
    /*
    Function: isPunc
    Determines if a character is a punctuation character.
    input: c - a character
    returns: true if c is a punctuation character, false otherwise
    */
    const char* delim = " !$%&'()+,-./:;<=>?@[\\]^_`{|}~";  // String of punctuation characters
    return strchr(delim, c) != NULL;    // Check if c is in the string of punctuation characters
}

int min(int x, int y, int z) {
    //returns the minimum between 3 values
    return fmin(fmin(x, y), z);
}

void upper_case(char *str) {
    /*
    Function: upper_case
    Converts the characters of a string to uppercase
    Input: pointer to the string
    Output: None
    */
    int len = strlen(str);  // get the length of the string
    for (int i = 0; i < len; ++i) { // loop through each character of the string
        if (str[i] >= 'a' && str[i] <= 'z') {    // if the character is a lowercase letter
            str[i] -= 'a' - 'A';    // subtract 'a' - 'A' to convert it to uppercase
        }
    }
}

void remove_redundant(char *str) {
    int i = 0, j = 0;
    int len = strlen(str);
    while (i < len) {
        if (!isPunc(str[i]) && (str[i])!= ' ') {
            str[j++] = str[i];
        } else if (j > 0 && (str[j - 1])!= ' ') {
            i++;
            continue;
        }
        i++;
    }
    str[j] = '\0';
}

void clean_str(char * str){
    //Cleans the string: converts the lowercase letters to uppercase and removes punctuation and redundant spaces
    upper_case(str);
    remove_redundant(str);
}

int levenshtein_distance(const char *s, int len_s, const char *t, int len_t){
    /*
    Function: levenshtein_distance
    Calculates the Levenshtein distance between two strings s and t.
    s: pointer to the first string
    len_s: length of the first string
    t: pointer to the second string
    len_t: length of the second string
    returns: the Levenshtein distance between s and t
    */
    int d[len_s + 1][len_t + 1]; // Create 2D array to store intermediate values
    for (int i = 0; i <= len_s; i++) // Initialize the first row and column with values ranging from 0 to len_s or len_t
        d[i][0] = i;
    for (int j = 0; j <= len_t; j++)
        d[0][j] = j;

    for (int i = 1; i <= len_s; i++) { // Fill in the rest of the array based on the cost of each operation
        for (int j = 1; j <= len_t; j++) {
            int cost = (s[i - 1] == t[j - 1]) ? 0 : 1; // Cost is 0 if the characters at i-1 and j-1 are equal,
            // otherwise 1
            d[i][j] = min(d[i - 1][j] + 1, d[i][j - 1] + 1, d[i - 1][j - 1] + cost); // Choose the minimum
            // value from the three possible operations (insertion, deletion, substitution)
        }
    }
    // Return the value stored in the bottom right corner of the array
    return d[len_s][len_t];
}

double fuzzy_similarity(const char *s, int len_s, const char *t, int len_t) {
    /*
    Function: fuzzy_similarity
    Calculates the fuzzy similarity between two strings s and t.
            s: pointer to the first string
    len_s: length of the first string
    t: pointer to the second string
    len_t: length of the second string
    returns: the fuzzy similarity between s and t, a value in the range [0, 1]
    */
    int max_len = fmax(len_s, len_t);
    int lev_distance = levenshtein_distance(s, len_s, t, len_t);
    return 1.0 - (double)lev_distance / max_len;
}


const char *find_match(const char* input) {
    /*
    Function: find_match
    Searches for a match between the input sentence and the data in the knowledge base.
    input: pointer to the input sentence
    returns: a pointer to the matching response in the knowledge base, or NULL if no match is found
    */
    int len_input = strlen(input);
    int len_knowledge;
    double similarity;
    int distance;
    for (size_t i = 0; i < nKnowledgeBaseSize; ++i) {   // Check for exact match
        if (strcmp(KnowledgeBase[i].input, input) == 0) {
            return KnowledgeBase[i].responses[rand() % MAX_RESP];
        }
        if (len_input >= MIN_LENGTH) { // Check for fuzzy match if input length is greater than or equal to MIN_LENGTH
            len_knowledge = strlen(KnowledgeBase[i].input); // length of the sentence in the knowledge base
            similarity = fuzzy_similarity(input, len_input, KnowledgeBase[i].input, len_knowledge);
            distance = levenshtein_distance(input, len_input, KnowledgeBase[i].input, len_knowledge);
            if (similarity >= THRESHOLD || distance <= len_input /10) {  // Check if either similarity score is greater than or equal to THRESHOLD or distance is less than or equal to (1/10) of the length of the input
                return KnowledgeBase[i].responses[rand() %MAX_RESP]; // return a random response from the matching sentence
            }
        }
    }
    return NULL;
}


int main(void) {
    /*
    Function: main
    Main function for the AI program.
    This function takes input from the user and passes it to find_match for processing.
    If find_match returns a response, it is printed.
    If find_match returns NULL, a default message is printed.
    The program terminates when the user inputs "BYE".
    returns: 0 on successful termination of the program.
    */

    srand((unsigned) time(NULL));

    char input[100];  // Store the input from the user
    const char *response; // Store the response from find_match

    while (1) {
        printf(">");
        fgets(input, sizeof(input), stdin);  // Read the input from the user
        clean_str(input);  // Clean up the input string
        input[strcspn(input, "\r\n")] = 0;  // Remove newline characters from the end of the string

        if (strcmp(input, "BYE") == 0) {  // Check if the user wants to exit the program
            puts("IT WAS NICE TALKING TO YOU GOD, SEE YOU NEXT TIME!");
            break;
        }
        else if ((response = find_match(input)) == NULL) {  // If find_match returns NULL, print the default message
            puts("I'M NOT SURE IF I UNDERSTAND WHAT YOU ARE TALKING ABOUT.");
        }
        else {  // If find_match returns a response, print it
            puts(response);
        }
    }
    return 0;
}



