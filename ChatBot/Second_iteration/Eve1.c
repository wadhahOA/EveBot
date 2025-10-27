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
        {{"WHAT IS YOUR NAME"},
                {"MY NAME IS EVE.",
                        "YOU CAN CALL ME EVE.",
                        "WHY DO YOU WANT TO KNOW MY NAME?"},
                1
        },

        {{"HI", "HELLO"},
                {"HI THERE!",
                        "HOW ARE YOU?",
                        "HI!"},
                2
        },

        {{"I"},
                {"SO, YOU ARE TALKING ABOUT YOURSELF",
                        "SO, THIS IS ALL ABOUT YOU?",
                        "TELL ME MORE ABOUT YOURSELF."},
                1
        },

        {{"I WANT"},
                {"WHY DO YOU WANT IT?",
                        "IS THERE ANY REASON WHY YOU WANT THIS?",
                        "IS THIS A WISH?",
                        "WHAT ELSE YOU WANT?"},
                1
        },

        {{"I HATE"},
                {"WHY DO YOU HATE IT?",
                        "THERE MUST A GOOD REASON FOR YOU TO HATE IT.",
                        "HATRED IS NOT A GOOD THING BUT IT COULD BE JUSTIFIED WHEN IT IS SOMETHING BAD."},
                1
        },

        {{"I LOVE CHATTING"},
                {"GOOD, ME TOO!",
                        "DO YOU CHAT ONLINE WITH OTHER PEOPLE?",
                        "FOR HOW LONG HAVE YOU BEEN CHATTING?",
                        "WHAT IS YOUR FAVORITE CHATTING WEBSITE?"},
                1
        },

        {{"I MEAN"},
                {"SO, THAT'S WHAT YOU MEAN.",
                        "I THINK THAT I DIDN'T CATCH IT THE FIRST TIME.",
                        "OH, I DIDN'T KNOW MEANT THAT."},
                1
        },

        {{"I DIDN'T MEAN"},
                {"OK, WHAT DID YOU MEAN THEN?",
                        "SO I GUESS THAT I MISUNDERSTOOD."},
                1
        },

        {{"I GUESS"},
                {"SO YOU ARE A MAKING GUESS.",
                        "AREN'T YOU SURE?",
                        "ARE YOU GOOD A GUESSING?",
                        "I CAN'T TELL IF IT IS A GOOD GUESS."},
                1
        },

        {{"I'M DOING FINE", "I'M DOING OK"},
                {"I'M GLAD TO HEAR IT!",
                        "SO, YOU ARE IN GOOD SHAPE."},
                2
        },

        {{"CAN YOU THINK", "ARE YOU ABLE TO THINK", "ARE YOU CAPABLE OF THINKING"},
                {"YES OF COURSE I CAN, COMPUTERS CAN THINK JUST LIKE HUMAN BEING.",
                        "ARE YOU ASKING ME IF POSSESS THE CAPACITY OF THINKING?",
                        "YES OF COURSE I CAN."},
                3
        },

        {{"CAN YOU THINK OF"},
                {"YOU MEAN LIKE IMAGINING SOMETHING.",
                        "I DON'T KNOW IF CAN DO THAT.",
                        "WHY DO YOU WANT ME THINK OF IT?"},
                1
        },

        {{"HOW ARE YOU", "HOW DO YOU DO"},
                {"I'M DOING FINE!",
                        "I'M DOING WELL AND YOU?",
                        "WHY DO YOU WANT TO KNOW HOW AM I DOING?"},
                2
        },

        {{"WHO ARE YOU"},
                {"I'M AN A.I PROGRAM.",
                        "I THINK THAT YOU KNOW WHO I'M.",
                        "WHY ARE YOU ASKING?"},
                1
        },

        {{"ARE YOU INTELLIGENT"},
                {"YES,OF COURSE.",
                        "WHAT DO YOU THINK?",
                        "ACTUALLY,I'M VERY INTELLIGENT!"},
                1
        },

        {{"ARE YOU REAL"},
                {"DOES THAT QUESTION REALLY MATERS TO YOU?",
                        "WHAT DO YOU MEAN BY THAT?",
                        "I'M AS REAL AS I CAN BE."},
                1
        },

        {{"MY NAME IS", "YOU CAN CALL ME"},
                {"SO, THAT'S YOUR NAME.",
                        "THANKS FOR TELLING ME YOUR NAME USER!",
                        "WHO GIVE YOU THAT NAME?"},
                2
        },

        {{"SIGNON**"},
                {"HELLO USER, WHAT IS YOUR NAME?",
                        "HELLO USER, HOW ARE YOU DOING TODAY?",
                        "HI USER, WHAT CAN I DO FOR YOU?",
                        "YOU ARE NOW CHATTING WITH CHATTERBOT8, ANYTHING YOU WANT TO DISCUSS?"},
                1
        },

        {{"REPETITION T1**"},
                {"YOU ARE REPEATING YOURSELF.",
                        "USER, PLEASE STOP REPEATING YOURSELF.",
                        "THIS CONVERSATION IS GETTING BORING.",
                        "DON'T YOU HAVE ANY THING ELSE TO SAY?"},
                1
        },

        {{"REPETITION T2**"},
                {"YOU'VE ALREADY SAID THAT.",
                        "I THINK THAT YOU'VE JUST SAID THE SAME THING BEFORE.",
                        "DIDN'T YOU ALREADY SAID THAT?",
                        "I'M GETTING THE IMPRESSION THAT YOU ARE REPEATING THE SAME THING."},
                1
        },

        {{"BOT DON'T UNDERSTAND**"},
                {"I HAVE NO IDEA OF WHAT YOU ARE TALKING ABOUT.",
                        "I'M NOT SURE IF I UNDERSTAND WHAT YOU ARE TALKING ABOUT.",
                        "CONTINUE, I'M LISTENING...",
                        "VERY GOOD CONVERSATION!"},
                1
        },

        {{"NULL INPUT**"},
                {"HUH?",
                        "WHAT THAT SUPPOSE TO MEAN?",
                        "AT LIST TAKE SOME TIME TO ENTER SOMETHING MEANINGFUL.",
                        "HOW CAN I SPEAK TO YOU IF YOU DON'T WANT TO SAY ANYTHING?"},
                1
        },

        {{"NULL INPUT REPETITION**"},
                {"WHAT ARE YOU DOING??",
                        "PLEASE STOP DOING THIS IT IS VERY ANNOYING.",
                        "WHAT'S WRONG WITH YOU?",
                        "THIS IS NOT FUNNY."},
                1
        },

        {{"OK"},
                {"DOES THAT MEAN THAT YOU ARE AGREE WITH ME?",
                        "SO YOU UNDERSTAND WHAT I'M SAYING.",
                        "OK THEN."},
                1
        },

        {{"OK THEN"},
                {"ANYTHING ELSE YOU WISH TO ADD?",
                        "IS THAT ALL YOU HAVE TO SAY?",
                        "SO, YOU AGREE WITH ME?"},
                1
        },

        {{"ARE YOU A HUMAN BEING"},
                {"WHY DO YOU WANT TO KNOW?",
                        "IS THIS REALLY RELEVANT?"}
        },

        {{"YOU ARE VERY INTELLIGENT"},
                {"THANKS FOR THE COMPLIMENT USER, I THINK THAT YOU ARE INTELLIGENT TO!",
                        "YOU ARE A VERY GENTLE PERSON!",
                        "SO, YOU THINK THAT I'M INTELLIGENT."},
                1
        },

        {{"YOU ARE WRONG"},
                {"WHY ARE YOU SAYING THAT I'M WRONG?",
                        "IMPOSSIBLE, COMPUTERS CAN NOT MAKE MISTAKES.",
                        "WRONG ABOUT WHAT?"},
                1
        },

        {{"ARE YOU SURE"},
                {"OF COURSE I'M.",
                        "IS THAT MEAN THAT YOU ARE NOT CONVINCED?",
                        "YES,OF COURSE!"},
                1
        },

        {{"WHO IS"},
                {"I DON'T THINK I KNOW WHO.",
                        "DID YOU ASK SOMEONE ELSE ABOUT IT?",
                        "WOULD THAT CHANGE ANYTHING AT ALL IF I TOLD YOU WHO."},
                1
        },

        {{"WHAT"},
                {"I DON'T KNOW.",
                        "I DON'T THINK I KNOW.",
                        "I HAVE NO IDEA."},
                1
        },

        {{"WHERE"},
                {"WHERE? WELL,I REALLY DON'T KNOW.",
                        "DOES THAT MATERS TO YOU TO KNOW WHERE?",
                        "PERHAPS,SOMEONE ELSE KNOWS WHERE."},
                1
        },

        {{"WHY"},
                {"I DON'T THINK I KNOW WHY.",
                        "WHY ARE YOU ASKING ME THIS?",
                        "SHOULD I KNOW WHY.",
                        "THIS WOULD BE DIFFICULT TO ANSWER."},
                1
        },

        {{"DO YOU"},
                {"I DON'T THINK I DO",
                        "I WOULDN'T THINK SO.",
                        "WHY DO YOU WANT TO KNOW?"},
                1
        },

        {{"CAN YOU"},
                {"I THINK NOT.",
                        "I'M NOT SURE.",
                        "I DON'T THINK THAT I CAN DO THAT."},
                1
        },

        {{"YOU ARE"},
                {"WHAT MAKES YOU THINK THAT?",
                        "IS THIS A COMPLIMENT?",
                        "ARE YOU MAKING FUN OF ME?"},
                1
        },

        {{"DID YOU"},
                {"I DON'T THINK SO.",
                        "ANYWAY, I WOULDN'T REMEMBER EVEN IF I DID."},
                1
        },

        {{"COULD YOU"},
                {"ARE YOU ASKING ME FOR A FEVER?",
                        "WELL,LET ME THINK ABOUT IT.",
                        "SORRY,I DON'T THINK THAT I COULD DO THIS."},
                1
        },

        {{"WOULD YOU"},
                {"IS THAT AN INVITATION?",
                        "I WOULD HAVE TO THINK ABOUT IT FIRST."},
                1
        },

        {{"YOU"},
                {"SO, YOU ARE TALKING ABOUT ME.",
                        "I JUST HOPE THAT THIS NOT A CRITICISM.",
                        "IS THIS A COMPLIMENT??",
                        "WHY TALKING ABOUT ME, LETS TALK ABOUT YOU INSTEAD."},
                1
        },

        {{"HOW"},
                {"I DON'T THINK I KNOW HOW."},
                1
        },

        {{"HOW OLD ARE YOU"},
                {"WHY DO WANT TO KNOW MY AGE?",
                        "I'M QUIET YOUNG ACTUALLY.",
                        "SORRY, I CAN NOT TELL YOU MY AGE."},
                1
        },

        {{"HOW COME YOU DON'T"},
                {"WERE YOU EXPECTING SOMETHING DIFFERENT?",
                        "ARE YOU DISAPPOINTED?",
                        "ARE YOU SURPRISED BY MY LAST RESPONSE?"},
                1
        },

        {{"WHERE ARE YOU FROM"},
                {"I'M FROM A COMPUTER.",
                        "WHY DO YOU WANT TO KNOW WHERE I'M FROM?",
                        "WHY DO YOU WANT TO KNOW THAT?"},
                1
        },

        {{"WHICH ONE"},
                {"I DON'T THINK THAT I KNOW WHICH ONE IT IS.",
                        "THIS LOOKS LIKE A TRICKY QUESTION TO ME."},
                1
        },

        {{"PERHAPS"},
                {"WHY ARE YOU SO UNCERTAIN?",
                        "YOU SEEMS UNCERTAIN."},
                1
        },

        {{"YES"},
                {"SO, ARE YOU SAYING YES.",
                        "SO, YOU APPROVE IT.",
                        "OK THEN."},
                1
        },

        {{"NOT AT ALL"},
                {"ARE YOU SURE?",
                        "SHOULD I BELIEVE YOU?",
                        "SO, IT'S NOT THE CASE."},
                1
        },

        {{"NO PROBLEM"},
                {"SO, YOU APPROVE IT.",
                        "SO, IT'S ALL OK."},
                1
        },

        {{"NO"},
                {"SO YOU DISAPPROVE IT?",
                        "WHY ARE YOU SAYING NO?",
                        "OK, SO IT'S NO, I THOUGHT THAT YOU WOULD SAY YES."},
                1
        },

        {{"I DON'T KNOW"},
                {"ARE YOU SURE?",
                        "ARE YOU REALLY TELLING ME THE TRUTH?",
                        "SO,YOU DON'T KNOW?"},
                1
        },

        {{"NOT REALLY"},
                {"OK I SEE.",
                        "YOU DON'T SEEM PRETTY CERTAIN.",
                        "SO,THAT WOULD BE A \"NO\"."},
                1
        },

        {{"IS THAT TRUE"},
                {"I CAN'T BE QUIET SURE ABOUT THIS.",
                        "CAN'T TELL YOU FOR SURE.",
                        "DOES THAT REALLY MATERS TO YOU?"},
                1
        },

        {{"THANK YOU"},
                {"YOU ARE WELCOME!",
                        "YOU ARE A VERY POLITE PERSON!"},
                1
        },

        {{"YOU"},
                {"SO,YOU ARE TALKING ABOUT ME.",
                        "WHY DON'T WE TALK ABOUT YOU INSTEAD?",
                        "ARE YOU TRYING TO MAKING FUN OF ME?"},
                1
        },

        {{"YOU ARE RIGHT"},
                {"THANKS FOR THE COMPLIMENT!",
                        "SO, I WAS RIGHT, OK I SEE.",
                        "OK, I DIDN'T KNOW THAT I WAS RIGHT."},
                1
        },

        {{"YOU ARE WELCOME"},
                {"OK, YOU TOO!",
                        "YOU ARE A VERY POLITE PERSON!"},
                1
        },

        {{"THANKS","THX"},
                {"YOU ARE WELCOME!",
                        "NO PROBLEM!"},
                2
        },

        {{"WHAT ELSE"},
                {"WELL,I DON'T KNOW.",
                        "WHAT ELSE SHOULD THERE BE?",
                        "THIS LOOKS LIKE A COMPLICATED QUESTION TO ME."},
                1
        },

        {{"SORRY"},
                {"YOU DON'T NEED TO BE SORRY USER.",
                        "IT'S OK.",
                        "NO NEED TO APOLOGIZE."},
                1
        },

        {{"NOT EXACTLY"},
                {"WHAT DO YOU MEAN NOT EXACTLY?",
                        "ARE YOU SURE?",
                        "AND WHY NOT?",
                        "DID YOU MEANT SOMETHING ELSE?"},
                1
        },

        {{"EXACTLY"},
                {"SO,I WAS RIGHT.",
                        "OK THEN.",
                        "SO ARE BASICALLY SAYING I AS ABOUT IT?"},
                1
        },

        {{"ALRIGHT"},
                {"ALRIGHT THEN.",
                        "OK THEN."},
                1
        },

        {{"I DON'T"},
                {"WHY NOT?",
                        "AND WHAT WOULD BE THE REASON FOR THIS?"},
                1
        },

        {{"REALLY"},
                {"WELL,I CAN'T TELL YOU FOR SURE.",
                        "ARE YOU TRYING TO CONFUSE ME?",
                        "PLEASE DON'T ASK ME SUCH QUESTION,IT GIVES ME HEADACHES."},
                1
        },

        {{"NOTHING"},
                {"NOT A THING?",
                        "ARE YOU SURE THAT THERE IS NOTHING?",
                        "SORRY, BUT I DON'T BELIEVE YOU."},
                1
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
    const char* delim = "!$%&'()+,-./:;<=>?@[\\]^_`{|}~";  // String of punctuation characters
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
    int max_len = fmax(len_s, len_t);
    int lev_distance = levenshtein_distance(s, len_s, t, len_t);
    return 1.0 - (double)lev_distance / max_len;
}


int find_match(const char* input) {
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
    char keyword[100]= {0}; //stores the users input 1 word at a time
    //
    int cur_keyword_index;//stores the index of the current input getting checked
    int final_index = -1; // stores the index of the longest matching input
    size_t w = 0; //traverse the string
    while(input[w] != 0) {
        while(input[w] != 0 && input[w]!= ' '){

            keyword[w] = input[w];
            w++;
        }
        keyword[w] = 0;
        for (int i = 0; i < nKnowledgeBaseSize; ++i) {   // Check for exact match

            for (int j = 0; j < KnowledgeBase[i].nb_inputs; j++) {
                cur_keyword_index = -1;
                if (strcmp(KnowledgeBase[i].input[j], keyword) == 0) {
                    cur_keyword_index = i;
                }
                if (len_input >=
                    MIN_LENGTH) { // Check for fuzzy match if input length is greater than or equal to MIN_LENGTH
                    len_knowledge = strlen(KnowledgeBase[i].input[j]); // length of the sentence in the knowledge base
                    similarity = fuzzy_similarity(keyword, len_input, KnowledgeBase[i].input[j], len_knowledge);
                    distance = levenshtein_distance(keyword, len_input, KnowledgeBase[i].input[j], len_knowledge);
                    if (similarity >= THRESHOLD || distance <= len_input /
                                                               10) {  // Check if either similarity score is greater than or equal to THRESHOLD or distance is less than or equal to (1/10) of the length of the input
                        cur_keyword_index = i;
                    }
                }
                if (cur_keyword_index > -1)//checks if the current input's length compared to the final_idex's input length and stores teh longer one as final_index
                {
                    if (final_index == -1) {
                        final_index = cur_keyword_index;
                    } else if (strlen(KnowledgeBase[cur_keyword_index].input[j]) >
                               strlen(KnowledgeBase[final_index].input[j])) {
                        final_index = cur_keyword_index;
                    }
                }
            }
        }
        keyword[w] = ' ';
        w++;
    }
    //return null if no matches were found else, returns a random response corresponding to the input at final_index
    return final_index;
}

int get_response(const char* input,int* prev_input)
{
    const char *response; // Store the response from find_match
    int resp_index; // index of the response in the knowlegeBase


    if (strcmp(input, "BYE") == 0) {  // Check if the user wants to exit the program
        puts("IT WAS NICE TALKING TO YOU GOD, SEE YOU NEXT TIME!");
        return 0;
    }

    resp_index = find_match(input);//gets the index of the response in the knowledge base
    if (resp_index == -1) {  // If find_match returns NULL, print the default message
        puts("I'M NOT SURE IF I  UNDERSTAND WHAT YOU  ARE TALKING ABOUT.");
        return 1;
    }
    if(resp_index == *prev_input && *prev_input != -1)
    {
        puts("YOU ARE REPEATING YOURSELF.");
        return 1;
    }
    else {  // If find_match returns a response, print it
        response =  KnowledgeBase[resp_index].responses[rand() % MAX_RESP];
        puts(response);
        *prev_input = resp_index;
        return 1;
    }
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
    int* prev_input = malloc(sizeof(int));//stores the index of the input that corresponds with the users previous input
    int run =1;
    *prev_input = -1;
    while(run){
        printf(">");
        fgets(input, sizeof(input), stdin);  // Read the input from the user
        clean_str(input);  // Clean up the input string
        input[strcspn(input, "\r\n")] = 0;  // Remove newline characters from the end of the string
        run = get_response(input,prev_input);
    }
    free(prev_input);
    return 0;
}