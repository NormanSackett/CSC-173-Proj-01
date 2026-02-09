#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef struct {
    int *states;
    char *alphabet;
    int alphabet_size;

    //Matrix of transitions, with the rows corresponding to the possible states and the columns corresponding to the character alphabet.
    //Each entry in the matrix gives the state reached when the corresponding input is seen at the corresponding state.
    //A null entry will reject the input string.
    int **transition_func;
    int start_state;
    int *accepting_states;
    int num_accept_states;
} DFA;

//DFA constructor takes a 2d array of transitions representing the full transition function matrix
// with rows as states and columns as inputs
DFA dfa(int *states, char *alphabet, int alpha_size, int **transitions, int start, int *accept_states, int total_accept) {
    DFA d;
    d.states = states;
    d.alphabet = alphabet;
    d.alphabet_size = alpha_size;
    d.transition_func = transitions;
    d.start_state = start;
    d.accepting_states = accept_states;
    d.num_accept_states = total_accept;
    return d;
}

typedef struct {
    int *states;
    int num_states;
    char *alphabet;
    int alphabet_size;

    //The transition function for an NFA is a table similar to that of the DFA
    // but with a list of possible states as entries rather than a single state
    // and true or false values based on whether the transition for that state is defined or not
    bool ***transition_func;
    int start_state;
    int *accepting_states;
    int num_accept_states;
} NFA;

NFA nfa(int *states, int num_states, char *alphabet, int alpha_size, bool ***transitions, int start, int *accept_states, int total_accept) {
    NFA n;
    n.states = states;
    n.num_states = num_states;
    n.alphabet = alphabet;
    n.alphabet_size = alpha_size;
    n.transition_func = transitions;
    n.start_state = start;
    n.accepting_states = accept_states;
    n.num_accept_states = total_accept;
    return n;
}

void print_states(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        if (i != 0) {
            printf(", ");
        }
        printf("%d", arr[i]);
    }
    printf("\n");
}

int transition(int current_state, int input_char, DFA d) {
    int next_state = d.transition_func[current_state][input_char];
    return next_state;
}

bool contained(int target, int *arr, int arr_size) {
    for (int i = 0; i < arr_size; i++) {
        if (arr[i] == target) {return true;}
    }
    return false;
}

int find_char(char *alphabet, int alphabet_size, char input) {
    for (int i = 0; i < alphabet_size; i++) {
        if (alphabet[i] == input) {return i;}
    }
    return -1;
}

bool DFA_run(DFA dfa, char *str, int str_len) {
    int cur_state = dfa.start_state;
    
    for (int i = 0; i < str_len; i++) {
        int input = find_char(dfa.alphabet, dfa.alphabet_size, str[i]);
        cur_state = transition(cur_state, input, dfa);
        if (cur_state == -1) {return false;}
    }
    if (contained(cur_state, dfa.accepting_states, dfa.num_accept_states)) {return true;}
    else {return false;}
}

void DFA_repl (DFA dfa) {
    char input[64];
    while (true) {
        int length = 0;
        printf("input ('quit' to quit): ");
        fgets(input, sizeof(input), stdin);
        if (input[0] == 'q' && input[1] == 'u' && input[2] == 'i' && input[3] == 't' && input[4] == '\n') {
            return;
        }

        while (input[length] != '\0') {
            if (input[length] == '\n') {
                input[length] = '\0';
                break;
            }
            length++;
        }
        printf("%s\n", DFA_run(dfa, input, length) ? "true" : "false");
    }
}

//Constructs a full transition function from a basic mapping of initial states onto final states with certain inputs.
//State map is an array of 3-tuples in the form: {[init_state], [input_char], [final_state]}.
//Inputs are defined by an ASCII code and -1 is used as the code for all inputs in the alphabet.
int **construct_transition_function(int state_map[][3], int state_map_size, int total_states, int alphabet_size) {
    int **transition_func = malloc(total_states * sizeof(int *));

    for (int i = 0; i < total_states; i++) {
        transition_func[i] = malloc(alphabet_size * sizeof(int));
        for (int j = 0; j < alphabet_size; j++) {
            transition_func[i][j] = -1; //initialize the matrix to have "null" state values
        }
    }

    for (int j = 0; j < state_map_size; j++) {
        if (state_map[j][1] == -1) {
            for (int k = 0; k < alphabet_size; k++) {
                transition_func[state_map[j][0]][k] = state_map[j][2];
            }
        }
        transition_func[state_map[j][0]][state_map[j][1]] = state_map[j][2];
    }
    return transition_func;
}


//definitions for the required DFA's
DFA DFA_for_equals_cba() {
    static int states[4] = {0, 1, 2, 3};
    char *alphabet = malloc(95 * sizeof(int));
    for (int i = 0; i < 95; i++) {
        alphabet[i] = i + 32;
    }
    //map from start states to end states in the form [init_state, input, end_state]
    //-1 input signifies all symbols in the alphabet
    //inputs are based on ASCII character codes, but 32 is subtracted as these input values are actually indicies of the alphabet array
    //a -1 end state represents a "null," or auto-reject, state
    int state_map[][3] = {
        {0, 99 - 32, 1},
        {1, 98 - 32, 2},
        {2, 97 - 32, 3}
    };
    int state_map_size = sizeof(state_map) / sizeof(state_map[0]);
    int **transition_func = construct_transition_function(state_map, state_map_size, 4, 95);

    static int accepting_states[1] = {3};
    return dfa(states, alphabet, 95, transition_func, 0, accepting_states, 1);
}

DFA DFA_for_ends_ad_or_ed() {
    static int states[3] = {0, 1, 2};
    char *alphabet = malloc(95 * sizeof(int));
    for (int i = 0; i < 95; i++) {
        alphabet[i] = i + 32;
    }

    int state_map[][3] = {
        {0, -1, 0},
        {0, 65 - 32, 1},
        {0, 97 - 32, 1},
        {0, 69 - 32, 1},
        {0, 101 - 32, 1},
        {1, -1, 0},
        {1, 68 - 32, 2},
        {1, 100 -32, 2}
    };
    int state_map_size = sizeof(state_map) / sizeof(state_map[0]);
    int **transition_func = construct_transition_function(state_map, state_map_size, 3, 95);

    static int accepting_states[1] = {2};
    return dfa(states, alphabet, 95, transition_func, 0, accepting_states, 1);
}

DFA DFA_for_contains_1_digit() {
    static int states[2] = {0, 1};
    char *alphabet = malloc(95 * sizeof(int));
    for (int i = 0; i < 95; i++) {
        alphabet[i] = i + 32;
    }

    int state_map[][3] = {
        {0, -1, 0},
        {0, 48 - 32, 1},
        {0, 49 - 32, 1},
        {0, 50 - 32, 1},
        {0, 51 - 32, 1},
        {0, 52 - 32, 1},
        {0, 53 - 32, 1},
        {0, 54 - 32, 1},
        {0, 55 - 32, 1},
        {0, 56 - 32, 1},
        {0, 57 - 32, 1},
        {1, -1, 1},
        {1, 48 - 32, -1},
        {1, 49 - 32, -1},
        {1, 50 - 32, -1},
        {1, 51 - 32, -1},
        {1, 52 - 32, -1},
        {1, 53 - 32, -1},
        {1, 54 - 32, -1},
        {1, 55 - 32, -1},
        {1, 56 - 32, -1},
        {1, 57 - 32, -1},
    };
    int state_map_size = sizeof(state_map) / sizeof(state_map[0]);
    int **transition_func = construct_transition_function(state_map, state_map_size, 2, 95);

    static int accepting_states[1] = {1};
    return dfa(states, alphabet, 95, transition_func, 0, accepting_states, 1);
}

DFA DFA_for_even_0_odd_1() {
    static int states[4] = {0, 1, 2, 3};
    char *alphabet = malloc(2 * sizeof(int));
    for (int i = 0; i < 2; i++) {
        alphabet[i] = i + 48; //alphabet for binary input
    }

    int state_map[][3] = {
        {0, 0, 1},
        {0, 1, 3},
        {1, 0, 0},
        {1, 1, 2},
        {2, 0, 3},
        {2, 1, 1},
        {3, 0, 2},
        {3, 1, 0}
    };
    int state_map_size = sizeof(state_map) / sizeof(state_map[0]);
    int **transition_func = construct_transition_function(state_map, state_map_size, 4, 2);

    static int accepting_states[1] = {3};
    return dfa(states, alphabet, 95, transition_func, 0, accepting_states, 1);
}



//TODO: make these work for an NFA instead of a DFA
bool *NFA_transition(bool *current_states, int input_char, NFA n) {
    bool *possible_states = calloc(n.num_states, sizeof(bool));

    for (int i = 0; i < n.num_states; i++) {
        if (current_states[i]) {
            for (int j = 0; j < n.num_states; j++) {
                if (n.transition_func[i][input_char][j]) {
                    possible_states[j] = true;
                }
            }
        }
    }
    return possible_states;
}

bool NFA_run(NFA nfa, char *str, int str_len) {
    bool *cur_states = calloc(nfa.num_states, sizeof(bool));
    cur_states[nfa.start_state] = true;

    for (int i = 0; i < str_len; i++) {
        int input = find_char(nfa.alphabet, nfa.alphabet_size, str[i]);
        cur_states = NFA_transition(cur_states, input, nfa);
    }
    for (int i = 0; i < nfa.num_states; i++) {
        if (cur_states[i] && contained(i, nfa.accepting_states, nfa.num_accept_states)) {return true;}
    }
    return false;
}

void NFA_repl (NFA nfa) {
    char input[64];
    while (true) {
        int length = 0;
        printf("input ('quit' to quit): ");
        fgets(input, sizeof(input), stdin);
        if (input[0] == 'q' && input[1] == 'u' && input[2] == 'i' && input[3] == 't' && input[4] == '\n') {
            return;
        }

        while (input[length] != '\0') {
            if (input[length] == '\n') {
                input[length] = '\0';
                break;
            }
            length++;
        }
        printf("%s\n", NFA_run(nfa, input, length) ? "true" : "false");
    }
}

//Constructs a transition function for an NFA
bool ***construct_NFA_transition_function(int total_states, int state_map[][3][total_states], int state_map_size, int alphabet_size) {
    bool ***transition_func = malloc(total_states * sizeof(bool **));

    for (int i = 0; i < total_states; i++) {
        transition_func[i] = malloc(alphabet_size * sizeof(bool *));
        for (int j = 0; j < alphabet_size; j++) {
            //sizes the list based on the total possible states that could be mapped to
            transition_func[i][j] = malloc(total_states * sizeof(bool));
            for (int k = 0; k < total_states; k++) {
                transition_func[i][j][k] = false; //initializes the transitions to undefined
            }
        }
    }

    for (int j = 0; j < state_map_size; j++) {
        bool  *boolean_states = malloc(total_states * sizeof(bool));
        for (int i = 0; i < total_states; i++) {
            boolean_states[i] = state_map[j][2][i];
        }
        if (state_map[j][1][0] == -1) {
            for (int k = 0; k < alphabet_size; k++) {
                transition_func[state_map[j][0][0]][k] = boolean_states;
            }
        }
        transition_func[state_map[j][0][0]][state_map[j][1][0]] = boolean_states;
    }
    return transition_func;
}


//definitions for required NFA's
NFA NFA_for_ends_mad() {
    static int states[4] = {0, 1, 2, 3};
    char *alphabet = malloc(95 * sizeof(int));
    for (int i = 0; i < 95; i++) {
        alphabet[i] = i + 32;
    }

    //state map for NFA uses a true/false mapping from the current state to any other state in the network
    int state_map[][3][4] = {
        {{0}, {-1}, {1, 0, 0, 0}},
        {{0}, {77 - 32}, {1, 1, 0, 0}},
        {{0}, {109 - 32}, {1, 1, 0, 0}},
        {{1}, {-1}, {1, 0, 0, 0}},
        {{1}, {65 - 32}, {1, 0, 1, 0}},
        {{1}, {97 - 32}, {1, 0, 1, 0}},
        {{2}, {-1}, {1, 0, 0, 0}},
        {{2}, {68 - 32}, {1, 0, 0, 1}},
        {{2}, {100 - 32}, {1, 0, 0, 1}},
        {{3}, {-1}, {1, 0, 0, 0}}
    };
    int state_map_size = sizeof(state_map) / sizeof(state_map[0]);
    bool ***transition_func = construct_NFA_transition_function(4, state_map, state_map_size, 95);

    static int accepting_states[1] = {3};
    return nfa(states, 4, alphabet, 95, transition_func, 0, accepting_states, 1);
}

NFA NFA_for_contains_abc() {
    static int states[4] = {0, 1, 2, 3};
    char *alphabet = malloc(95 * sizeof(int));
    for (int i = 0; i < 95; i++) {
        alphabet[i] = i + 32;
    }

    int state_map[][3][4] = {
        {{0}, {-1}, {1, 0, 0, 0}},
        {{0}, {65 - 32}, {1, 1, 0, 0}},
        {{0}, {97 - 32}, {1, 1, 0, 0}},
        {{1}, {66 - 32}, {0, 0, 1, 0}},
        {{1}, {98 - 32}, {0, 0, 1, 0}},
        {{2}, {67 - 32}, {0, 0, 0, 1}},
        {{2}, {99 - 32}, {0, 0, 0, 1}},
        {{3}, {-1}, {0, 0, 0, 1}}
    };
    int state_map_size = sizeof(state_map) / sizeof(state_map[0]);
    bool ***transition_func = construct_NFA_transition_function(4, state_map, state_map_size, 95);

    static int accepting_states[1] = {3};
    return nfa(states, 4, alphabet, 95, transition_func, 0, accepting_states, 1);
}

NFA NFA_for_partial_anagram() {
    static int states[19] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};
    char *alphabet = malloc(95 * sizeof(int));
    for (int i = 0; i < 95; i++) {
        alphabet[i] = i + 32;
    }

    int state_map[][3][19] = {
        {{0}, {-1}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {87 - 32}, {1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {119 - 32}, {1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {68 - 32}, {1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {100 - 32}, {1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {80 - 32}, {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {112 - 32}, {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {67 - 32}, {1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {99 - 32}, {1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {75 - 32}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {107 - 32}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {82 - 32}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {114 - 32}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0}},
        {{0}, {79 - 32}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0}},
        {{0}, {111 - 32}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0}},
        {{0}, {69 - 32}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}},
        {{0}, {101 - 32}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}},
        {{1}, {-1}, {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{1}, {87 - 32}, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{1}, {119 - 32}, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{3}, {-1}, {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{3}, {68 - 32}, {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{3}, {100 - 32}, {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{5}, {-1}, {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{5}, {80 - 32}, {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{5}, {112 - 32}, {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{7}, {-1}, {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{7}, {67 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{7}, {99 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{9}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{9}, {75 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{9}, {107 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{11}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0}},
        {{11}, {82 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0}},
        {{11}, {114 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0}},
        {{13}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0}},
        {{13}, {79 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0}},
        {{13}, {111 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0}},
        {{14}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0}},
        {{14}, {79 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {{14}, {111 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {{16}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0}},
        {{16}, {69 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0}},
        {{16}, {101 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0}},
        {{17}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0}},
        {{17}, {69 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
        {{17}, {101 - 32}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}},
        {{2}, {-1}, {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{4}, {-1}, {0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{6}, {-1}, {0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{8}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{10}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0}},
        {{12}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0}},
        {{15}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
        {{18}, {-1}, {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}
    };
    int state_map_size = sizeof(state_map) / sizeof(state_map[0]);
    bool ***transition_func = construct_NFA_transition_function(19, state_map, state_map_size, 95);

    static int accepting_states[8] = {2, 4, 6, 8, 10, 12, 15, 18};
    return nfa(states, 19, alphabet, 95, transition_func, 0, accepting_states, 8);
}


//Subset Construction
bool **resize_matrix(bool **old_matrix, int old_size, int new_size, int const_param) {
    bool **new_matrix = malloc(new_size * sizeof(bool *));
    
    for (int i = 0; i < old_size; i++) {
        new_matrix[i] = old_matrix[i];
    }
    free(old_matrix);
    return new_matrix;
}

int *resize_arr(int *old_arr, int old_size, int new_size) {
    int *new_arr = calloc(new_size, sizeof(int));
    for (int i = 0; i < old_size; i++) {
        new_arr[i] = old_arr[i];
    }
    free(old_arr);
    return new_arr;
}

bool matrix_contains_arr(bool* target_arr, bool **matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        bool matching = true;
        for (int j = 0; j < cols; j++) {
            if (target_arr[j] != matrix[i][j]) {
                matching = false;
            }
        }
        if (matching) {return true;}
    }
    return false;
}

int *convert_states_to_ids(bool **DFA_states, int num_DFA_states, int num_NFA_states) {
    int *states = malloc(num_DFA_states * sizeof(int));
    for  (int i = 0; i < num_DFA_states; i++) {
        int state_id = 0;
        for (int j = 0; j < num_NFA_states; j++) {
            state_id <<= 1;
            state_id |= DFA_states[i][j];
        }
        states[i] = state_id;
    }
    return states;
}

int get_subset_id(bool *subset, bool **DFA_states, int num_states, int n) {
    for (int i = 0; i < num_states; i++) {
        bool same = true;
        for (int j = 0; j < n; j++)
            if (subset[j] != DFA_states[i][j])
                same = false;
        if (same) return i;
    }
    return -1;
}

DFA NFA_to_DFA(NFA nfa) {
    bool **DFA_states = malloc(sizeof(bool *));
    DFA_states[0] = calloc(nfa.num_states, sizeof(bool));
    DFA_states[0][nfa.start_state] = true;
    int num_states = 1;
    int **DFA_transitions = malloc((1 << nfa.num_states) * sizeof(int *));
    for (int i = 0; i < (1 << nfa.num_states); i++) {
        DFA_transitions[i] = malloc(nfa.alphabet_size * sizeof(int));
        for (int j = 0; j < nfa.alphabet_size; j++) {
            DFA_transitions[i][j] = -1; //initial null transition
        }
    }
    int *DFA_accepting = NULL;
    int num_accepting = 0;

    bool **queue = malloc(sizeof(bool *));
    queue[0] = calloc(nfa.num_states, sizeof(bool));
    queue[0][nfa.start_state] = true;
    int queue_head = 0;
    int queue_size = 1;
    int start_state_id = 0;

    while (queue_head < queue_size) {
        bool *cur_subset;
        cur_subset = queue[queue_head++];
        
        for (int i = 0; i < nfa.alphabet_size; i++) {
            bool *next_subset = calloc(nfa.num_states, sizeof(bool));
            
            for (int j = 0; j < nfa.num_states; j++) {
                if (cur_subset[j]) {
                    for (int k = 0; k < nfa.num_states; k++) {
                        if (nfa.transition_func[j][i][k]) {
                            next_subset[k] = true;
                        }
                    }
                }
            }

            if (!matrix_contains_arr(next_subset, DFA_states, num_states, nfa.num_states)) {
                DFA_states = resize_matrix(DFA_states, num_states, num_states + 1, nfa.num_states);
                DFA_states[num_states++] = next_subset;

                queue = resize_matrix(queue, queue_size, queue_size + 1, nfa.num_states);
                queue[queue_size++] = next_subset;
            }

            int cur_id = get_subset_id(cur_subset, DFA_states, num_states, nfa.num_states);
            int next_id = get_subset_id(next_subset, DFA_states, num_states, nfa.num_states);

            DFA_transitions[cur_id][i] = next_id;
        }
    }
    for (int i = 0; i < num_states; i++) {
        for (int j = 0; j < nfa.num_states; j++) {
            int subset_id = 0;
            for (int k = 0; k < nfa.num_states; k++) {
                subset_id <<= 1;
                subset_id |= DFA_states[i][k];
            }
            if (DFA_states[i][j] && contained(j, nfa.accepting_states, nfa.num_accept_states)) {
                DFA_accepting = resize_arr(DFA_accepting, num_accepting, num_accepting + 1);
                DFA_accepting[num_accepting++] = i;
                break;
            }
        }
    }
    int *final_states = convert_states_to_ids(DFA_states, num_states, nfa.num_states);
    for (int i = 0; i < num_states; i++) {
        final_states[i] = i;
    }
    printf("number of states: %d\n", num_states);
    return dfa(final_states, nfa.alphabet, nfa.alphabet_size, DFA_transitions, start_state_id, DFA_accepting, num_accepting);
}


void clear_stdin_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); //read characters until eof or newline is hit
}

int main() {
    DFA dfa;
    NFA nfa;
    bool is_dfa = false;
    int input;


    printf("select finite automaton:\n");
    printf("DFAs:\n");
    printf("(1) exactly \"cba\"\n");
    printf("(2) ends in -ad or -ed\n");
    printf("(3) contains exactly one digit\n");
    printf("(4) even number of zeroes, odd number of ones - binary input\n");
    printf("NFAs:\n");
    printf("(5) ends in \"mad\"\n");
    printf("(6) contains\"abc\"\n");
    printf("(7) strings that are NOT partial anagrams of \"woodpecker\"\n");

    scanf("%d", &input);
    switch(input) {
        case 1:
            dfa = DFA_for_equals_cba();
            is_dfa = true;
            break;
        case 2:
            dfa = DFA_for_ends_ad_or_ed();
            is_dfa = true;
            break;
        case 3:
            dfa = DFA_for_contains_1_digit();
            is_dfa = true;
            break;
        case 4:
            dfa = DFA_for_even_0_odd_1();
            is_dfa = true;
            break;
        case 5:
            nfa = NFA_for_ends_mad();
            break;
        case 6:
            nfa = NFA_for_contains_abc();
            break;
        case 7:
            nfa = NFA_for_partial_anagram();
            break;
    }
    //the stdin buffer has to be flushed to prevent the dfa from running on the newline entered to select a dfa
    clear_stdin_buffer();
    if (is_dfa) {
        DFA_repl(dfa);
    } else {
        NFA_repl(nfa);
    }

    printf("\nconverting NFA for a string that ends in \"mad\" into a DFA\n");
    DFA_repl(NFA_to_DFA(NFA_for_ends_mad()));
    printf("\nconverting NFA for a string that caontains \"abc\" into a DFA\n");
    DFA_repl(NFA_to_DFA(NFA_for_contains_abc()));

    //optional code:
    //printf("\nconverting NFA for a string that is definitely NOT a partial anagram of \"woodpecker\"\n");
    //DFA_repl(NFA_to_DFA(NFA_for_partial_anagram()));
}