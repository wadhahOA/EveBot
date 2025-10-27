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
#include "neural_network.c"
#include <errno.h>



record* Create_Kowledgebase(const char* file,size_t* knowledgebasesize ){
    /*
       Function: Create_Kowledgebase
       Creates the Knowledgebase array which will contain all the inputs and responses
       input: file - The name of the file that contains the database
       returns: pointer to the first element in the knowledge base
       */

    FILE *fptr; // create the pointer to the file
    fptr = fopen(file, "r");// Open a file in read mode
    if(!fptr)
    {
        printf("%s\n", strerror(errno));
        exit(EXIT_FAILURE);
    }
    char* buffer = malloc(400); // buffer that takes in the string at the current line
    int is_cont = 0;// bool for whether the current input is contextual or not
    char* ptr_buffer = 0;// pointer used to traverse the buffer
    int prev_isp =0; //bool that says whether or not the previous line was a prompt or not
    size_t index = 0; // cuurent index in the knowledgebase
    size_t resp_index = 0;
    char* run =fgets(buffer, 400, fptr);
    *knowledgebasesize = atoi(buffer);
    record* knowledgebase = calloc(*knowledgebasesize, sizeof(record ));//create the knowledgebase pointer
    printf("/n");
    // Read the content and print it
    while(run && index < knowledgebasesize) {
        is_cont = 0;


        if(buffer[0] != 'P') {

            if(prev_isp) {
                char **resp_list = calloc(MAX_RESP, sizeof(char *));//list of responses
                resp_index = 0; //reset the index for response list

                while (run && buffer[0] == 'R' && resp_index < MAX_RESP) {
                    ptr_buffer = buffer + 2;
                    size_t len = strlen(ptr_buffer);
                    char *resp = malloc(len + 1);//pointer to the current response string
                    ptr_buffer[strcspn(ptr_buffer, "\r\n")] = 0;
                    strcpy(resp, ptr_buffer);

                    resp_list[resp_index] = resp;
                    resp_index++;
                    run = fgets(buffer, 400, fptr);
                }
                knowledgebase[index].nb_resp = resp_index;
                knowledgebase[index].responses = resp_list;
                index++;
                prev_isp = 0;
            }
            else
            {
                run = fgets(buffer, 400, fptr);

            }
        }
        if(run && buffer[0] == 'P')
        {

            if(buffer[1] == 'C')
            {
                is_cont = 1;
                ptr_buffer = buffer+3;
            }
            else
            {
                ptr_buffer = buffer+ 2;
            }
            size_t len = strlen(ptr_buffer);
            char* input = malloc(len+1);//pointer to the current input string
            strcpy(input,ptr_buffer);
            clean_str(input);  // Clean up the input string
            input[strcspn(input, "\r\n")] = 0;  // Remove newline characters from the end of the string
            knowledgebase[index].input = input;
            knowledgebase[index].contextual = is_cont;
            run = fgets(buffer, 400, fptr);
            prev_isp = 1;
        }


    }

    // Close the file


    free(buffer);


    return knowledgebase;

}



//..............................................................................

char* info[3]={NULL};


bool isPunc(char c) {
    /*
    Function: isPunc
    Determines if a character is a punctuation character.
    input: c - a character
    returns: true if c is a punctuation character, false otherwise
    */
    const char* delim = "!$%&'()+,-./:;<=>?@[\\]^_`{|}~";  // String of punctuation characters
    return strchr(delim, c) != NULL;    // Check if c is in the string of punctuation characters
}

int min(int x, int y, int z) {
    //returns the minimum between 3 values
    return (int) fmin(fmin(x, y), z);
}

void upper_case(char *str) {
    /*
    Function: upper_case
    Converts the characters of a string to uppercase
    Input: pointer to the string
    Output: None
    */
    int len = (int) strlen(str);  // get the length of the string
    for (int i = 0; i < len; ++i) { // loop through each character of the string
        if (str[i] >= 'a' && str[i] <= 'z') {    // if the character is a lowercase letter
            str[i] -= 'a' - 'A';    // subtract 'a' - 'A' to convert it to uppercase
        }
    }
}

void remove_redundant(char *str) {

    int i = 0, j = 0;
    int len = (int) strlen(str);
    while (i < len) {
        if (!isPunc(str[i])){
            str[j++] = str[i];
        } else if (j > 0 && (str[j - 1]) == ' ') {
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
    int max_len = (int) fmax(len_s, len_t);
    int lev_distance = levenshtein_distance(s, len_s, t, len_t);
    return 1.0 - (double)lev_distance / max_len;
}


int find_match(const char* input, record* knowledgebase,const size_t knowledgebasesize) {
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
    char* keyword= calloc(100,sizeof(char)); //stores the users input 1 word at a time
    int cur_keyword_index;//stores the index of the current input getting checked
    int final_index = -1; // stores the index of the longest matching input
    size_t w = 0; //traverse the string

    while(input[w] != 0) {
        while(input[w] != 0 && input[w]!= ' '){

            keyword[w] = input[w];
            w++;
        }
        keyword[w] = 0;
        for (int i = 0; i < knowledgebasesize; ++i) {   // Check for exact match

            cur_keyword_index = -1;
            if (strcmp(knowledgebase[i].input, keyword) == 0) {
                cur_keyword_index = i;
            }
            if (len_input >=
                MIN_LENGTH) { // Check for fuzzy match if input length is greater than or equal to MIN_LENGTH
                len_knowledge = strlen(knowledgebase[i].input); // length of the sentence in the knowledge base
                similarity = fuzzy_similarity(keyword, len_input, knowledgebase[i].input, len_knowledge);
                distance = levenshtein_distance(keyword, len_input, knowledgebase[i].input, len_knowledge);
                if (similarity >= THRESHOLD || distance <= len_input /
                            10) {  // Check if either similarity score is greater than or equal to THRESHOLD or distance is less than or equal to (1/10) of the length of the input
                    cur_keyword_index = i;
                }
            }
            if (cur_keyword_index > -1)//checks if the current input's length compared to the final_index's input length and stores the longer one as final_index
            {
                if (final_index == -1) {
                    final_index = cur_keyword_index;

                } else if (strlen(knowledgebase[cur_keyword_index].input) >
                             strlen(knowledgebase[final_index].input) && cur_keyword_index != 3) {
                    final_index = cur_keyword_index;

                }
            }

        }
        keyword[w] = ' ';
        w++;
    }
    //return null if no matches were found else, returns a random response corresponding to the input at final_index
    return final_index;
}

void context(const char* input, int resp_index) {
    char* information = malloc(sizeof(char) * 100);
    memset(information, 0, 100);
    int r = 0;
    if (resp_index == -2) {
        const char* word1 = "MY";
        const char* word2 = "NAME";
        const char* word3 = "IS";
        const char* pos = strstr(input, word1);
        if (pos != NULL) {
            pos += strlen(word1) + 1;
            const char* pos2 = strstr(pos, word2);
            if (pos2 != NULL) {
                pos2 += strlen(word2) + 1;
                const char* pos3 = strstr(pos2, word3);
                if (pos3 != NULL) {
                    pos3 += strlen(word3) + 1;
                    strncpy(information, pos3, 99);
                    r = 0;
                    printf("%s, ROLLS RIGHT OFF THE TONGUE!\n", information);
                }
            }
        }
    }
    if (resp_index == -3) {
        const char* digits = "0123456789";
        const char* pos = strpbrk(input, digits);

        if (pos != NULL) {
            int length = (int) strcspn(pos, " ");
            strncpy(information, pos, length);
            r = 1;
            printf("WHAT A GREAT AGE, %s!\n", information);
        }
    }
    if (resp_index == -4) {
        const char* word1 = "I";
        const char* word2 = "LIVE";
        const char* word3 = "IN";
        const char* pos = strstr(input, word1);
        if (pos != NULL) {
            pos += strlen(word1) + 1;
            const char* pos2 = strstr(pos, word2);

            if (pos2 != NULL) {
                pos2 += strlen(word2) + 1;
                const char* pos3 = strstr(pos2, word3);

                if (pos3 != NULL) {
                    pos3 += strlen(word3) + 1;
                    strncpy(information, pos3, 99);
                    r = 2;
                    printf("I WISH I COULD LIVE IN %s!\n", information);
                }
            }
        }
    }
    //info[r]=information;
    if (info[r] != NULL) {
        free(info[r]); // Free previously allocated memory
    }
    info[r] = malloc(strlen(information) + 1); // Allocate memory for the target element
    strcpy(info[r], information); // Copy the string into the target element
    free(information); // Free the dynamically allocated string
}



int get_response(const char* input,char** prev_response, record* KnowledgeBase,const size_t knowledgebasesize)
{
    const char *response =NULL; // Store the response from find_match
    int resp_index= -1; // index of the response in the knowledgeBase
    char Word_list[15][20] = {"HOW","ARE","YOU","WHAT","IS",
                              "YOUR","NAME","WHO", "MY",
                              "I","AM", "YEARS", "OLD",
                              "LIVE", "IN"};
    double Word_vector[16] = {0};// word vector where each index corresponds to a certain word

    if (strcmp(input, "BYE") == 0) {  // Check if the user wants to exit the program
        puts("IT WAS NICE TALKING TO YOU GOD, SEE YOU NEXT TIME!");
        return 0;
    }
    if(input[0] == 0)//checking if the user typed nothing
    {
        resp_index = find_match("NULL INPUT**", KnowledgeBase,knowledgebasesize);

    }
    if(strcmp(input, "WHAT IS MY NAME")==0 || strcmp(input, "WHAT AM I CALLED")==0)
    {
        if(strcmp(info[0],"name")==0)
            puts("I DO NOT KNOW YOUR NAME YET");
        else
            printf("YOU ARE CALLED %s\n", info[0]);
        return 1;
    }
    if(strcmp(input, "WHAT IS MY AGE")==0 || strcmp(input, "HOW OLD AM I")==0)
    {
        if(strcmp(info[1],"age")==0)
            puts("I DO NOT KNOW YOUR AGE YET");
        else
            printf("YOU ARE %s YEARS OLD\n", info[1]);
        return 1;
    }
    if(strcmp(input, "WHERE DO I LIVE")==0)
    {
        if(strcmp(info[2],"city")==0)
            puts("I DO NOT KNOW WHERE YOU LIVE YET");
        else
            printf("YOU LIVE IN %s\n", info[2]);
        return 1;
    }
    else
    {
        size_t w = 0; //used to traverse the string
        size_t z = 0; //used to traverse the word

        while(input[w] != 0) {

            char* keyword = malloc(100* sizeof(char));// stores the users input one word at a time
            memset(keyword, 0, 100);
            z = 0;
            while (input[w] != 0 && input[w] != ' ') {

                keyword[z] = input[w];
                w++;
                z++;
            }
            keyword[z] = 0;
            if(input[w] != 0)
            {
                w++;
            }
            double similarity = 0.0;
            int distance = 0;

            //checking if the word is a greeting
            if(strcmp(keyword,"HI") == 0 || strcmp(keyword,"HELLO") == 0 || strcmp(keyword,"HEY") == 0 || strcmp(keyword,"GREETINGS") == 0  )
            {
                Word_vector[0] = 1;
            }
            //checking if the word belongs to the words vector
            for(int x = 0; x < 16; x++)
            {
                similarity = fuzzy_similarity(keyword, (int)strlen(keyword),Word_list[x], (int)strlen(Word_list[x]));
                distance = levenshtein_distance(keyword, (int)strlen(keyword),Word_list[x], (int)strlen(Word_list[x]));
                if (similarity >= THRESHOLD || distance <= (int)strlen(keyword) /10) {  // Check if either similarity score is greater than or equal to THRESHOLD or distance is less than or equal to (1/10) of the length of the input
                    {
                        Word_vector[x+1] = 1;
                        break;
                    }
                }
            }
        }
        //run the neural network
        resp_index = -1;
        double* neural_resp = calloc(8,sizeof(double));
        NN(Word_vector,neural_resp);
        //neural network
        //equate the output of the neural network to the correct response
        int greeting =0;
        for(int x = 0; x < 8 ; x++)
        {
            if(neural_resp[x] > 0.95)
            {
                if(x == 0)
                {
                    resp_index = 1;
                    greeting = 1;
                }
                if(x == 1)
                {
                    resp_index = 12;
                }
                if(x == 2 )
                {
                    resp_index = 0;
                }
                if(x == 3)
                {
                    resp_index = 13;
                }
                if(x == 4)
                {
                    resp_index = -1;
                }
                if(x==5)
                {
                    resp_index=-2;
                }
                if(x==6)
                {
                    resp_index=-3;
                }
                if(x==7)
                {
                    resp_index=-4;
                }
            }
        }
        if(greeting==1 && resp_index!=1 && resp_index!=-1)
            printf("HELLO, ");
        //if the answer was not found using the neural network use keyword matching
        if(resp_index==-2 || resp_index==-3 || resp_index==-4)
        {
            context(input, resp_index);
            return 1;
        }
        if(resp_index == -1)
        {
            resp_index = find_match(input, KnowledgeBase,knowledgebasesize);//gets the index of the response in the knowledge base
            if (resp_index == -1) {  // If the find_match returns NULL, print the default message

                resp_index = find_match("BOT DON'T UNDERSTAND**", KnowledgeBase,knowledgebasesize);
            }
        }
    }

    // return the appropriate response
    response = KnowledgeBase[resp_index].responses[rand() % KnowledgeBase[resp_index].nb_resp];
    while (!strcmp(response, *prev_response))
    {
        response = KnowledgeBase[resp_index].responses[rand() % KnowledgeBase[resp_index].nb_resp];
    }
    *prev_response = response;
    puts(response);


    return 1;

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

    //call to the function that creates the database
    size_t knowledgebasesize = 0;
    record* knowledgebase = Create_Kowledgebase(DB_NAME,&knowledgebasesize);

    srand((unsigned) time(NULL));

    // Initialize info with specific values
    info[0] = malloc(strlen("name") + 1);
    strcpy(info[0], "name");
    info[1] = malloc(strlen("age") + 1);
    strcpy(info[1], "age");
    info[2] = malloc(strlen("city") + 1);
    strcpy(info[2], "city");

    //SIGN ON MESSAGE
    //printf(">");
    //puts(knowledgebase[find_match("SIGNON**", knowledgebase)].responses[0]);

    //char input[100];
    char* input= malloc(200* sizeof(char));  // Store the input from the user
    memset(input, 0, 200);//stores the index of the input that corresponds with the users previous input
    int run =1;
    char* prev_response = knowledgebase[0].responses[0];
    while(run){
        printf(">");
        fgets(input, 200, stdin);  // Read the input from the user
        clean_str(input);  // Clean up the input string
        input[strcspn(input, "\r\n")] = 0;  // Remove newline characters from the end of the string
        run = get_response(input,&prev_response, knowledgebase,knowledgebasesize);
    }
    // Free allocated memory
    for (int i = 0; i < 3; i++) {
        if (info[i] != NULL) {
            free(info[i]);
        }
    }
    for(size_t j = 0; j < knowledgebasesize; j++)
    {
        free(knowledgebase[j].input);
        for(size_t k = 0; k < knowledgebase[j].nb_resp;k++)
        {
            free(knowledgebase[j].responses[k]);
        }
        free(knowledgebase[j].responses);
    }
    free(knowledgebase);
    free(input);
    return 0;
}