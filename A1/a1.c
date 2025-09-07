#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define ALPHABET_SIZE 26
#define MAX_CHILDREN 50
#define MAX_PAIRS 100


// Function to check for invalid cases
int checkInvalidCase(char parentsList[], char childrenList[], int totalCount) {
    int seenChild[ALPHABET_SIZE] = {0}; //checks is child is already seen as a child previously
    for (int i = 0; i < totalCount; i++) {
        int cIdx = childrenList[i] - 'A'; //intialize the index for each child

        //if this child was already a child earlier, INVALID
        if (seenChild[cIdx]) {
            return 0; // INVALID
        }

        //if not seen already mark this node as a child
        seenChild[cIdx] = 1;


        //check multiple inheritance of parents and children
        //REVISE THIS LOGIC?? 
        for(int i = 0; parentsList[i] != '\0'; i++) {
            for(int j = 0; childrenList[j] != '\0'; j++) {
                if(i != j && parentsList[i] == childrenList[j] && childrenList[i] == parentsList[j]) {
                    return 0; // INVALID
                }
            }
            
        }
    }
    return 1; 
}
void findroots(char parentsList[], char childrenList[], char roots[]) {
    int isChild[ALPHABET_SIZE] = {0}; //trackes if it is child 
    int isRootAdded[ALPHABET_SIZE] = {0}; //tracks if it is root 

    for (int i = 0; childrenList[i] != '\0'; i++) {
        int idx = childrenList[i] - 'A';
        isChild[idx] = 1;
        
    }

    int rootCount = 0;
    for (int i = 0; parentsList[i] != '\0'; i++) {
        int idx = parentsList[i] - 'A';
        if (!isChild[idx] && !isRootAdded[idx]) {
            roots[rootCount++] = parentsList[i];
            isRootAdded[idx] = 1;
        }
    }
    roots[rootCount] = '\0';
}

void parseFile(FILE *fp, char parentsList[], char childrenList[], char childMap[][MAX_CHILDREN], int *totalCount, int counts[]) {
    char parent, child;
    int seenChild[ALPHABET_SIZE] = {0}; // Tracks nodes that have been children before

    while (fscanf(fp, " %c%c", &parent, &child) == 2) {
        int pIdx = parent - 'A';
        int cIdx = child - 'A';

        // If this parent was already a child earlier, INVALID
        
        // Mark this node as a child
        seenChild[cIdx] = 1;

        // Store in your existing structures
        childMap[pIdx][counts[pIdx]++] = child;
        parentsList[*totalCount] = parent;
        childrenList[*totalCount] = child;
        (*totalCount)++;
    }
}

// Sort children alphabetically for each parent
// Maybe reduce this?? 
void sort_children(char childMap[][MAX_CHILDREN], int counts[]) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        for (int c = 0; c < counts[i] - 1; c++) {
            for (int d = c + 1; d < counts[i]; d++) {
                if (childMap[i][c] > childMap[i][d]) {
                    char tmp = childMap[i][c];
                    childMap[i][c] = childMap[i][d];
                    childMap[i][d] = tmp;
                }
            }
        }
    }
}

// Print hierarchy for a single root, level-by-level
void print_hierarchy_single_root(char root, char childMap[][MAX_CHILDREN], int counts[]) {
    char current_level[ALPHABET_SIZE + 1] = {0};
    char next_level[ALPHABET_SIZE + 1] = {0};

    current_level[0] = root;
    current_level[1] = '\0';

    while (current_level[0] != '\0') {
        // Print current level
        for (int i = 0; current_level[i] != '\0'; i++) {
            int idx = current_level[i] - 'A';
            if (idx >= 0 && idx < ALPHABET_SIZE && counts[idx] > 0) {
                for (int c = 0; c < counts[idx]; c++) {
                    printf("%c", childMap[idx][c]);
                    int next_idx = childMap[idx][c] - 'A';
                    if (next_idx >= 0 && next_idx < ALPHABET_SIZE) {
                        int len = strlen(next_level);
                        next_level[len] = childMap[idx][c];
                        next_level[len+1] = '\0';
                    }
                }
            } else {
                printf("#");
            }
            if (current_level[i+1] != '\0') printf(" ");
        }
        printf("\n");

        // Move to next level
        strcpy(current_level, next_level);
        next_level[0] = '\0';
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    char parentsList[MAX_PAIRS], childrenList[MAX_PAIRS];
    char childMap[ALPHABET_SIZE][MAX_CHILDREN] = {{0}};
    int counts[ALPHABET_SIZE] = {0};
    int totalCount = 0;

    parseFile(fp, parentsList, childrenList, childMap, &totalCount, counts);
    fclose(fp);
    if (!checkInvalidCase(parentsList, childrenList, totalCount)) {
        printf("INVALID\n");
        return 0;
    }

    parentsList[totalCount] = '\0';
    childrenList[totalCount] = '\0';

    char roots[ALPHABET_SIZE + 1] = {0};
    findroots(parentsList, childrenList, roots);

    // Sort roots alphabetically
    int len = strlen(roots);
    for (int i = 0; i < len - 1; i++) {
        for (int j = i + 1; j < len; j++) {
            if (roots[i] > roots[j]) {
                char tmp = roots[i];
                roots[i] = roots[j];
                roots[j] = tmp;
            }
        }
    }

    // Sort children for each parent
    sort_children(childMap, counts);

    // Print each root's hierarchy separately
    for (int i = 0; i < len; i++) {
        printf("%c\n", roots[i]); // print root itself
        print_hierarchy_single_root(roots[i], childMap, counts);
        printf("\n");
    }

    printf("\n");

    return 0;
}
