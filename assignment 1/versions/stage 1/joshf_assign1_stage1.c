/* Program to implement Australian House of Representatives preferential
voting and determine election outcomes from vote pref orderings.
Skeleton program written by Alistair Moffat, ammoffat@unimelb.edu.au,
August 2025, with the intention that it be modified by students
to add functionality, as required by the assignment specification.
All included code is (c) Copyright University of Melbourne, 2025
Student Authorship Declaration:
(1) I certify that except for the code provided in the initial skeleton
file, the program contained in this submission is completely my own
individual work, except where explicitly noted by further comments that
provide details otherwise. I understand that work that has been
developed by another student, or by me in collaboration with other
students, or by non-students as a result of request, solicitation, or
payment, may not be submitted for assessment in this subject. I
understand that submitting for assessment work developed by or in
collaboration with other students or non-students constitutes Academic
Misconduct, and may be penalized by mark deductions, or by other
penalties determined via the University of Melbourne Academic Honesty
Policy, as described at https://academicintegrity.unimelb.edu.au.
(2) I also certify that I have not provided a copy of this work in either
softcopy or hardcopy or any other form to any other student, and nor will
I do so until after the marks are released. I understand that providing
my work to other students, regardless of my intention or any undertakings
made to me by that other student, is also Academic Misconduct.
(3) I further understand that providing a copy of the assignment
specification to any form of code authoring or assignment tutoring
service, or drawing the attention of others to such services and code
that may have been made available via such a service, may be regarded as
Student General Misconduct (interfering with the teaching activities of
the University and/or inciting others to commit Academic Misconduct). I
understand that an allegation of Student General Misconduct may arise
regardless of whether or not I personally make use of such solutions or
sought benefit from such actions.
Signed by: Joshua Fraser - 1757959
Dated: 18/09/25
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <assert.h>

///////////////////////////////////////////////////////////////////////

// Program constants as defined in task outline.
#define MAX_CANDIDATES 20
#define NAME_LENGTH 21
#define MAX_VOTES 999

// Toggle "debug" mode (limited usage).
#define DEBUG 0

///////////////////////////////////////////////////////////////////////

/* Simple wrapper to format candidate data. Contains name, whether they
are still active (ie eliminated = 0), and their current votes.
*/
typedef struct {
    char name[NAME_LENGTH]; 
    int eliminated;
    int votes;
} Candidate;

///////////////////////////////////////////////////////////////////////

// Function declarations.
void initialise_arrays(Candidate candidates[], int ballot[][MAX_CANDIDATES]);
void load_input(int *m, int *voter_count, 
    Candidate candidates[], int ballot[][MAX_CANDIDATES]);

void stage_1(int m, int voter_count, 
    Candidate candidates[], int ballot[][MAX_CANDIDATES]);
void stage_2();
void stage_3();

int getword(char W[], int limit);
int mygetchar();
void error_and_exit(char *error, int line);

///////////////////////////////////////////////////////////////////////

int
main(int argc, char *argv[]) {
    int m; // Number of candidates in ballot
    Candidate candidates[MAX_CANDIDATES]; // Array of candidate structs
    int ballot[MAX_VOTES][MAX_CANDIDATES]; // Array of ballot (as from input)
    int voter_count = 0; // Initialise number of voters

    // Initialise arrays to be empty, and then load the text input.
    initialise_arrays(candidates, ballot);
    load_input(&m, &voter_count, candidates, ballot);

    // Do the 3 stages of outputs.
    stage_1(m, voter_count, candidates, ballot);
    
    return 0;
}

///////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////
// MAIN FUNCTIONS

/* initialise_arrays(): function to initialise the arrays of candidate
structs and ballots to 0-values, so that there is no extra garbage in 
memory.
*/
void 
initialise_arrays(Candidate candidates[], int ballot[][MAX_CANDIDATES]) {
    // Initialise candidates.
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        for (int j = 0; j < NAME_LENGTH; j++) {
            candidates[i].name[j] = '\0';
        }
        candidates[i].eliminated = 0;
        candidates[i].votes = 0;
    }
    // Initialise ballots.
    for (int i = 0; i < MAX_VOTES; i++) {
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            ballot[i][j] = 0;
        }
    }
    // Natural end of function is good.
}

/* load_input(): function to load the parsed voter data. Separates out the 
number of candidates first, followed by the different candidates into
their own candidate struct, and finally records all the different lines
of voting. Assumes less than 999 votes and candidate names <= 20 chars.
*/
void 
load_input(int *m, int *voter_count, 
    Candidate candidates[], int ballot[][MAX_CANDIDATES]) {
    // Get value for 'm', the number of candidates.
    if (scanf("%d", m) != 1) {
        error_and_exit("Invalid candidate number", __LINE__);
    }

    // Read candidate names, according to m.
    for (int i = 0; i < *m; i++) {
        // Temporarily store names.
        char temp[NAME_LENGTH];

        /* Safely get candidate name. NAME_LENGTH-1 refers to the actual 20 
        char limit, instead of the 20 char + terminator length used in the
        arrays.
        */
        if (getword(temp, NAME_LENGTH-1) == EOF) {
            error_and_exit("Unexpected EOF returned by getword", __LINE__);
        }

        // Copy from temp into names array, ensuring termination with '\0'.
        int j = 0;
        while (j < NAME_LENGTH-1) {
            candidates[i].name[j] = temp[j];
            if (temp[j] == '\0') {
                break;
            }
            j++;
        }

    }
    
    // Read ballots (assuming n<=999).
    int num_votes = 0;
    int temp_input;
    while (scanf("%d", &temp_input) == 1) {
        // Scan for first vote in ballot.
        ballot[num_votes][0] = temp_input;
        
        // Given there is a 'vote' on this line, read the rest of the line.
        for (int k = 1; k < *m; k++) {
            if (scanf("%d", &temp_input) != 1) {
                // line is wrong??
                error_and_exit("Incomplete voting line in input", __LINE__);
            }
            ballot[num_votes][k] = temp_input;
        }
        num_votes++;
    }

    // Ensure at least one voter was read for later validity.
    if (num_votes == 0) {
        error_and_exit("No votes detected.", __LINE__);
    }

    // Save number of voters.
    *voter_count = num_votes;

    // Debugging.
    if (DEBUG) {
        printf("DEBUG: voters=%d\n", *voter_count);
        for (int v = 0; v < *voter_count; v++) {
            printf("DEBUG: vote line %2d: ", v+1);
            for (int c = 0; c < *m; c++) printf("%d ", ballot[v][c]);
            printf("\n");
        }
    }

    // Natural end of function, happy days.
}

/* stage_1(): print an output which contains the number of candidates,
number of votes, and the preferrential rankings given by the final voter,
all according to the required format.
*/
void
stage_1(int m, int voter_count, 
    Candidate candidates[], int ballot[][MAX_CANDIDATES]) {
    // Print out required header and lines
    printf("Stage 1 \n=======\n");
    printf("read %d candidates and %d votes\n", m, voter_count);
    printf("voter %d prefs...\n", voter_count);
    
    // Extract the votes from the final voter
    int *last_vote = ballot[voter_count - 1];

    // Iterate through prefs, 1->m, and get candidate names
    for (int pref = 1; pref <= m; pref++) {
        // Store the index position of the candidate which is this pref
        int candidate_index = 0;

        for (int j = 0; j < m; j++) {
            if (last_vote[j] == pref) {
                candidate_index = j;
                break; // assuming valid prefs as stated
            }
        }

        printf("    rank %2d: %s\n", pref, candidates[candidate_index].name);
    }

    


}

///////////////////////////////////////////////////////////////////////
// SMALL HELPER FUNCTIONS RECOMMENDED FOR COMPLETENESS

/* getword(): extract a single word out of the standard input, of not
more than limit characters, argument array W must be
limit+1 characters or bigger. Adapted to use mygetchar() function.
Function adapted from Figure 7.13 of Programming, Problem Solving,
and Abstraction with C, by Alistair Moffat
*/
int
getword(char W[], int limit) {
    int c, len=0;
    /* first, skip over any non alphabetics */
    while ((c=mygetchar())!=EOF && !isalpha(c)) {
        /* do nothing more */
    }
    if (c==EOF) {
        return EOF;
    }
    /* ok, first character of next word has been found */
    W[len++] = c;
    while (len<limit && (c=mygetchar())!=EOF && isalpha(c)) {
        /* another character to be stored */
        W[len++] = c;
    }
    /* now close off the string */
    W[len] = '\0';
    return 0;
}

/* mygetchar(): function to replace getchar(), due to compilation on a unix 
system. Implemented as recommended. Honestly not sure if I need this but I am
compiling using WSL, so I think so, Sourced from mygetchar() from 
programming_tips.html in the list of tips for Assignment 1. Written by 
Alistair Moffat.
*/
int
mygetchar() {
    int c;
    while ((c=getchar())=='\r') {
    }
    return c;
}

/* error_and_exit(): print the given error message and then exit the program. 
Function sourced from error_and_exit() from `ass1-soln-2020.c`, a sample 
solution of Assignment 1 for COMP10002 in 2020, by Alistair Moffat.
*/
void
error_and_exit(char *error, int line) {
    printf("Problem at line %3d: %s\n", line, error);
    exit(EXIT_FAILURE);
}

// algorithms are fun!
