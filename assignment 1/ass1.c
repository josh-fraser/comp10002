/* Program to implement Australian House of Representatives preferential
voting and determine election outcomes from vote preference orderings.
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
#define NAME_LENGTH 21 // 20 + '\0'
#define MAX_VOTES 999

// Toggle "debug" mode (limited usage).
#define DEBUG 0

///////////////////////////////////////////////////////////////////////

/* Simple wrapper to format candidate data. Contains name, whether they
are still active (ie out = 0), and their current votes.
*/
typedef struct {
    char name[NAME_LENGTH]; 
    int out;
    int votes;
} Candidate_t;

///////////////////////////////////////////////////////////////////////

// Function declarations.
void initialise_arrays(Candidate_t candidates[], int ballot[][MAX_CANDIDATES]);
void load_input(int *m, int *voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]);
void reset_candidates(int m, Candidate_t candidates[]);

void stage_1(int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]);
void stage_2(int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]);
void stage_3(int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]);

int process_round(int round, int m, int voter_count,
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]);
int finish_round(int m, int leader, int voter_count, Candidate_t candidates[]);
void reset_totals(int m, Candidate_t candidates[]);
void tally_votes(int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]);
int is_winner(int leader_index, int voter_count, Candidate_t candidates[]);
void declare_winner(int leader_index, Candidate_t candidates[]);
int count_remaining(int m, Candidate_t candidates[]);
int tiebreaker(int m, Candidate_t candidates[]);
int get_lowest(int m, Candidate_t candidates[]);
void eliminate(int loser_index, Candidate_t candidates[]);
    
int process_sort(int round, int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]);
void build_array(int m, Candidate_t candidates[], int sorted[], int *counter);
int compare_candidates(const Candidate_t c[], int a, int b);
void insertion_sort(const Candidate_t c[], int sorted[], int n);

int getword(char W[], int limit);
int mygetchar();
void error_and_exit(char *error, int line);

///////////////////////////////////////////////////////////////////////

int
main(int argc, char *argv[]) {
    int m; // Number of candidates in ballot
    Candidate_t candidates[MAX_CANDIDATES]; // Array of candidate structs
    int ballot[MAX_VOTES][MAX_CANDIDATES]; // Array of ballot (as from input)
    int voter_count = 0; // Initialise number of voters

    // Initialise arrays to be empty, and then load the text input.
    initialise_arrays(candidates, ballot);
    load_input(&m, &voter_count, candidates, ballot);

    // Do the 3 stages of outputs.
    stage_1(m, voter_count, candidates, ballot);
    stage_2(m, voter_count, candidates, ballot);
    // Reset inputs before stage 3.
    reset_candidates(m, candidates);
    stage_3(m, voter_count, candidates, ballot);

    printf("tadaa!\n");
    
    return 0;
}

///////////////////////////////////////////////////////////////////////

/* initialise_arrays(): function to initialise the arrays of candidate
structs and ballots to 0-values, so that there is no extra garbage in 
memory.
*/
void 
initialise_arrays(Candidate_t candidates[], int ballot[][MAX_CANDIDATES]) {
    // Initialise candidates.
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        for (int j = 0; j < NAME_LENGTH; j++) {
            candidates[i].name[j] = '\0';
        }
        candidates[i].out = 0;
        candidates[i].votes = 0;
    }
    // Initialise ballots.
    for (int i = 0; i < MAX_VOTES; i++) {
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            ballot[i][j] = 0;
        }
    }
}

/* load_input(): function to load the parsed voter data. Separates out the 
number of candidates first, followed by the different candidates into
their own candidate struct, and finally records all the different lines
of voting. Assumes less than 999 votes and candidate names <= 20 chars.
*/
void 
load_input(int *m, int *voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]) {
    // Get value for 'm', the number of candidates.
    if (scanf("%d", m) != 1) {
        error_and_exit("Invalid candidate number", __LINE__);
    }

    // Read candidate names, according to m.
    for (int i = 0; i < *m; i++) {
        // Create temporary name storage, then, fetch the names.
        char temp[NAME_LENGTH];

        if (getword(temp, NAME_LENGTH-1) == EOF) {
            error_and_exit("Unexpected EOF returned by getword", __LINE__);
        }

        // Copy from temp into names array, ensuring termination.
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
}

/* reset_candidates(): function to reset voter data for stage 3.
*/
void 
reset_candidates(int m, Candidate_t candidates[]){
    for (int i = 0; i < m; i++) {
        candidates[i].out   = 0;
        candidates[i].votes = 0;
    }
}

/* stage_1(): print an output which contains the number of candidates,
number of votes, and the preferrential rankings given by the final voter,
all according to the required format.
*/
void
stage_1(int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]) {
    // Print out required header and lines.
    printf("\nStage 1\n=======\n");
    printf("read %d candidates and %d votes\n", m, voter_count);
    printf("voter %d preferences...\n", voter_count);
    
    // Extract the votes from the final voter.
    int *last_vote = ballot[voter_count - 1];

    // Iterate through preferences, 1->m, and get candidate names.
    for (int pref = 1; pref <= m; pref++) {
        // Store the index position of the candidate which is this preference.
        int candidate_index = 0;

        for (int j = 0; j < m; j++) {
            if (last_vote[j] == pref) {
                candidate_index = j;
                break; // assuming valid preferences as stated
            }
        }
        // Print last voter ranks with formatting.
        printf("    rank %2d: %s\n", pref, candidates[candidate_index].name);
    }
}

/* stage_2(): computes and prints first-preference votes, then iterates 
through rounds of deterministically eliminating the last-place candidate 
and distributing their votes to the remaining candidates.
*/
void
stage_2(int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]) {
    // Print out required header and lines.
    printf("\nStage 2\n=======\n");

    // Iterate through the stages, maximum m-1 times.
    for (int round = 1; round <= m; round++) {
        // Process round, returning index of leading candidate.
        int leader = process_round(round, m, voter_count, candidates, ballot);

        if (leader == -1) {
            error_and_exit("Unable to find leader this round.", __LINE__);
        }
        
        // Eliminate and continue, or find a winning candidate.
        if (finish_round(m, leader, voter_count, candidates)) {
            return;
        }

    }
}


/* stage_3(): computes and prints preferences as in stage 2, but additionally
sorts the output steps using an implementation of insertion sort, or, sorts
alphabetically if candidates have the same tally of votes.
*/
void
stage_3(int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]) {
    // Print header.
    printf("\nStage 3\n=======\n");

    // Iterate through the rounds.
    for (int round = 1; round <= m; round++) {
        // Do the sorted round processing, returning the leader.
        int leader = process_sort(round, m, voter_count, candidates, ballot);

        if (leader == -1) {
            error_and_exit("Unable to find leader this round.", __LINE__);
        }

        // Eliminate and continue, or find a winning candidate.
        if (finish_round(m, leader, voter_count, candidates)) {
            return;
        }
    }
}

///////////////////////////////////////////////////////////////////////

/* process_round(): stage 2 helper function which processes a given 'round'
of voting. Prints round number, and calculates votes for each candidate.
*/
int 
process_round(int round, int m, int voter_count,
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]) {
    printf("round %d...\n", round);

    // Reset vote tallies from previous rounds (if applicable).
    reset_totals(m, candidates);

    // Tally votes
    tally_votes(m, voter_count, candidates, ballot);
    
    // Initialise a round 'leader', with their index and round votes.
    int ldr_index = -1;
    int ldr_votes = 0;

    // Print votes and percent for each candidate.
    for (int i = 0; i < m; i++) {
        if (candidates[i].out) continue;
        int votes = candidates[i].votes;
        double percent = 0.0;
        // Calculate relative vote percentage.
        percent = (100.0 * votes) / voter_count;
        // Print with formatting.
        printf("    %-20s: %3d votes, %5.1f%%\n", 
            candidates[i].name, votes, percent);

        // Update leader
        if (votes > ldr_votes || ldr_index == -1) {
            ldr_index = i;
            ldr_votes = votes;
        }
    }
    // End round and return.
    printf("    ----\n");
    return ldr_index;
}

/* process_sort(): stage 3 helper which processess a round of voting, and 
prints to console sorted first by highest tally of votes, and then in
alphabetical order.
*/
int
process_sort(int round, int m, int voter_count,
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]) {
    printf("round %d...\n", round);

    // Reset totals and tally votes for recalculating
    reset_totals(m, candidates);
    tally_votes(m, voter_count, candidates, ballot);

    // Define array with one element per candidate to be sorted.
    int sorted[m], count = 0; // count is len of array each round.
    build_array(m, candidates, sorted, &count);

    // Sort the array to have the list of candidates in 'sorted' order.
    insertion_sort(candidates, sorted, count);

    // Initialise a round 'leader', with their index and round votes.
    // Leader is the candidate at sorted[0] if it exists.
    int ldr_index = (count > 0) ? sorted[0] : -1;
    int ldr_votes = 0;

    // Iterate through the SORTED list of candidates and then print/get leader.
    for (int i = 0; i < count; i++) {
        int index = sorted[i];
        int votes = candidates[index].votes;
        // Calculate relative vote percentage.
        double percent = 0.0;
        percent = (100.0 * votes) / voter_count;
        // Print with formatting.
        printf("    %-20s: %3d votes, %5.1f%%\n", 
            candidates[index].name, votes, percent);

        // Update leader
        if (votes > ldr_votes || ldr_index == -1) {
            ldr_index = index;
            ldr_votes = votes;
        }
    }

    // End round and return.
    printf("    ----\n");
    return ldr_index;
}

/* reset_totals(): stage 2/3 helper function to reset the vote totals of all 
candidates to 0 votes each, for when progressing through steps.
*/
void
reset_totals(int m, Candidate_t candidates[]) {
    for (int i = 0; i < m; i++) {
        candidates[i].votes = 0;
    }
}

/* tally_votes(): stage 2/3 helper which counts the preferential votes for all 
candidates.
*/
void tally_votes(int m, int voter_count, 
    Candidate_t candidates[], int ballot[][MAX_CANDIDATES]) {
    // Iterate through each line of votes.
    for (int v = 0; v < voter_count; v++) {
        // Initialise an index for the best candidate per round.
        int best_index = -1;
        // Initialise value for best vote found (lower is better).
        int best_rank = m+1;

        // Iterate through each candidate (column) per line of votes.
        for (int c = 0; c < m; c++) {
            // Check for valid candidate.
            if (candidates[c].out) continue;
            // Check if this 'column' is lowest (assume 1<=ballot[v][c]<=m).
            if (ballot[v][c] < best_rank) {
                best_rank = ballot[v][c];
                best_index  = c;
            }
        }
        // Ensure valid candidate found with lowest vote.
        if (best_index == -1) {
            error_and_exit("Unable to find valid lowest vote.", __LINE__);
        }
        // Increment the vote for the best candidate in that row.
        candidates[best_index].votes++;
    }   
}

/* is_winner(): stage 2/3 helper function that determines whether any candidate
has more than half of the popular vote. Returns 1 if the passed candidate has
a majority of the vote, else returns 0. Input can only ever be a valid number
as program isn't called when an invalid candidate is returned from the 
stage processing.
*/
int
is_winner(int leader_index, int voter_count, Candidate_t candidates[]) {
    if (candidates[leader_index].out) {
        error_and_exit("Leader is out (wut?)", __LINE__);
    }
    // Check for majority.
    if (candidates[leader_index].votes > (voter_count/2)) {
        return 1;
    }
    return 0;
}

/* finish_round(): helper which either eliminates a candidate and continues, 
or declares a canditate the winner and ends the round.
*/
int
finish_round(int m, int leader, int voter_count, Candidate_t candidates[]) {
    // Check if the round leader holds a majority (early exit).
    if (is_winner(leader, voter_count, candidates)) {
        declare_winner(leader, candidates);
        return 1;
    }
    // Check if only two candidates left (will never be less).
    if (count_remaining(m, candidates) == 2) {
        eliminate(tiebreaker(m, candidates), candidates);
    } else {
        // Get and elminate the lowest candidate
        eliminate(get_lowest(m, candidates), candidates);
    }
    return 0;
}

/* declare_winner(): stage 2/3 helper function that declares a winner out of
the list of candidates.
*/
void 
declare_winner(int leader_index, Candidate_t candidates[]){
    printf("    %s is declared elected\n\n", candidates[leader_index].name);
}

/* count_remaining(): stage 2/3 helper function that simply counts the number
of candidates who are still eligible to win the vote.
*/
int 
count_remaining(int m, Candidate_t candidates[]) {
    int count = 0;
    // Count each candidate which is not labelled as out.
    for (int i = 0; i < m; i++) {
        if (!candidates[i].out) count++;
    }
    return count;
}

/* tiebreaker(): stage 2/3 helper function that returns the LOSER when only
two candidates remain, including processing when both candidates have an
equal share of the vote. Only called when exactly two candidates remain.
*/
int 
tiebreaker(int m, Candidate_t candidates[]) {
    // Initialise indexes for the two remaining candidates to be found.
    int cnd_a = -1, cnd_b = -1;

    // Search for the candidates.
    for (int i = 0; i < m; i++) {
        // Candidate active, so store their index (first a, then b).
        if (!candidates[i].out) {
            if (cnd_a == -1) {
                cnd_a = i;
            } else {
                cnd_b = i;
            }
        }
    }

    // Error check - if b = -1, then theres 0 or 1 candidates left.
    // Should not be possible.
    if (cnd_b == -1) {
        error_and_exit("Less than two candidates left", __LINE__);
    }

    // Neither holds a majority, so check if one has more votes than the other.
    if (candidates[cnd_a].votes > candidates[cnd_b].votes) {
        // a wins, so return b.
        return cnd_b;
    } else {
        // b has more votes, or its a tie, and a is then eliminated regardless.
        return cnd_a;
    }
}

/* get_lowest(): stage 2/3 helper function that finds the candidate
with the lowest amount of votes. If no single candidate has the least amount
of votes, then deterministically find the candidate which appears
first in the array of candidates.
*/
int 
get_lowest(int m, Candidate_t candidates[]){
    // Initialise a 'worst' candidate and their votes for comparison.
    int min_candidate = -1;
    int lowest_count = 0;

    // Iterate through candidates, to find lowest.
    for (int i = 0; i < m; i++) {
        if (candidates[i].out) continue;
        if (min_candidate == -1 || candidates[i].votes < lowest_count) {
            min_candidate = i;
            lowest_count = candidates[i].votes;
        }
    }

    return min_candidate;
}

/* eliminate(): stage 2/3 helper function that eliminates a candidate given 
their index.
*/
void
eliminate(int loser_index, Candidate_t candidates[]) {
    // Eliminate candidate and then announce
    candidates[loser_index].out = 1;
    printf("    %s is eliminated and votes distributed\n\n", 
        candidates[loser_index].name);
}

/* build_array(): stage 3 helper which builds an array of simply the indexes
of the candidates which are not yet out, to be sorted later.
*/
void
build_array(int m, Candidate_t candidates[], int sorted[], int *counter) {
    *counter = 0;
    // Iterate through candidates, then add them to array if not out yet.
    for (int i = 0; i < m; i++) {
        if (!candidates[i].out) {
            // Store index then increase count
            sorted[*counter] = i;
            (*counter)++;
        }
    }
}

/* compare_candidates(): stage 3 helper to compare two candidates, first 
sorting by vote count and then by alphabetical order. Negative return indicates
a goes before b, and positive return indicates the opposite.
*/
int
compare_candidates(const Candidate_t candidate[], int a, int b) {
    // Compare the candidates based on votes first.
    if (candidate[a].votes > candidate[b].votes) {
        return -1;
    } else if (candidate[a].votes < candidate[b].votes) {
        return 1;
    } else{
        // Return negative if A is alphabetically first, and "".
        return strcmp(candidate[a].name, candidate[b].name);  
    }
}

/* insertion_sort(): stage 3 helper implementation of insertion sort. Created 
with guidance from Hritik Shah's implementation of insertion sort, and lecture
notes. The sort moves all elements which are 'sorted' as 'higher' than the key 
element to a position higher until all elements which are comparatively higher
than the key are above it. Hritik Shah's implementation can be found online, 
at https://www.geeksforgeeks.org/dsa/insertion-sort-algorithm/.
*/
void
insertion_sort(const Candidate_t candidates[], int sorted[], int count) {
    for (int i = 1; i < count; i++) {
        int key = sorted[i];
        int j = i - 1;
        // Shift elements before the key which are 'greater' to above the key.
        while (j >= 0 && compare_candidates(candidates, sorted[j], key) > 0) {
            sorted[j+1] = sorted[j];
            j--;
        }
        // Shift the key.
        sorted[j+1] = key;
    }
}

///////////////////////////////////////////////////////////////////////
// SMALLER HELPER FUNCTIONS SOURCED.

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
