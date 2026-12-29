#include <stdio.h>
#include "stdlib.h"
#include "string.h"

int getStringLength(char* string) {
    int i = 0;

    while (string[i] != '\0') {
        i++;
    }

    return i;
}

int getMin(int a, int b, int c) {
    int min = a;

    if (b < min) {
        min = b;
    }

    if (c < min) {
        min = c;
    }

    return min;
}

int getLevenshtein(char* source, char* target) {
    int n = getStringLength(source);
    int m = getStringLength(target);

    // Shorter string: columns
    // Longer string: rows
    if (n < m) {
        char* temp = source;
        source = target;
        target = temp;

        int tempLength = n;
        n = m;
        m = tempLength;
    }

    int previous[m + 1];
    int current[m + 1];

    for(int r = 0; r <= m; r++){
        previous[r]= r;
    }

    for (int i = 1; i <= n; i++) {
        current[0] = i;

        for (int j = 1; j <= m; j++) {
            int cost = source[i - 1] != target[j - 1];

            int deletion = previous[j] + 1;
            int insertion = current[j - 1] + 1;
            int replacement = previous[j - 1] + cost;

            current[j] = getMin(deletion, insertion, replacement);
        }

        int* temp = previous;
        int* previousPtr = current;
        int* currentPtr = temp;

        for (int j = 0; j <= m; j++) {
            previous[j] = previousPtr[j];
            current[j] = currentPtr[j];
        }
    }

    // Levenshtein algorithm

    return previous[m];
}


char wordlist[5000][255];


/*
Mac OS 9 and earlier -> \r
Windows -> \r\n
Linux/Unix -> \n
https://stackoverflow.com/questions/1472537/c-trimming-newline-character-when-reading-input-from-file
*/

short readFile(){
    FILE* pf = fopen("wordlist.txt", "r");
    if(pf == NULL){
        perror("Error reading file");
        return 1;
    }
    char buffer[256];
    short i = 0;
    while (fgets(buffer, 255, pf) != NULL){
        //printf("%s", buffer);
        buffer[strcspn(buffer, "\r\n")] = '\0';
        strcpy(wordlist[i], buffer);
        i++;
    }
    return i;

    
}


int main(void) {
    char word[255];
    

    printf("Aramak istediginiz kelimeyi girin: ");
    scanf("%s", word);
    // printf("%s", word);
    short length = readFile();
    int wordLength = getStringLength(word);

    struct distance {
        char word[255];
        short distance;
    } closest;
    closest.distance = 32767;


    for (size_t i = 0; i < length; i++){  
        int distance = getLevenshtein(wordlist[i], word);
        if(distance < closest.distance){
            closest.distance = (short)distance;
            strcpy(closest.word, wordlist[i]);
        }
    }
    printf("%s -> %s, uzaklik: %d", word, closest.word, closest.distance);


    
    
    
    // int distance = getLevenshtein(source, target);

    // printf("Distance: %d\n", distance);

    return 0;
}
 // kaynak i satır
// hedef j sütun
