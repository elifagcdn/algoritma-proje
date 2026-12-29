#include <stdio.h>
#include "stdlib.h"
#include "string.h"
#include <ctype.h>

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

int similar_text(char* source, char* target) {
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
            int cost = tolower((unsigned char)source[i - 1]) != tolower((unsigned char)target[j - 1]);
            // büyük küçük harfler arası eşleşme de dahil edildi
            // harfler aynıysa 0, aynı değilse 1 döndürür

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


/*
Mac OS 9 and earlier -> \r
Windows -> \r\n
Linux/Unix -> \n
https://stackoverflow.com/questions/1472537/c-trimming-newline-character-when-reading-input-from-file
*/


int main(void) {
    char word[255];
    

    printf("Aramak istediginiz kelimeyi girin: ");
    scanf("%254s", word); // taşma olmaması için maksimum olarak 254 karakter uzunlukta kelime alır
    // printf("%s", word);
    int wordLength = getStringLength(word);

    struct distance {
        char word[255];
        short distance;
    } closest;
    closest.distance = 32767;


    FILE* pf = fopen("words.txt", "r");
    if(pf == NULL){
        perror("Kelime listesi(./words.txt) okunurken hata oluştu: ");
        exit(1);
        
    }
    char buffer[256];
    while (fgets(buffer, 255, pf) != NULL){
        //printf("%s", buffer);
        buffer[strcspn(buffer, "\r\n")] = '\0'; // kelimelerin sonundaki return ve newline karakterleri strip edilir
        int distance = similar_text(buffer, word);
        if(distance < closest.distance){
            closest.distance = (short)distance;
            strcpy(closest.word, buffer);
            if(distance == 0){
            break; // tam eşleşme bulundu, daha iyisi olamaz
            }   

        }
    }
    fclose(pf);

    // benzerlik = 1- levenshtein_uzaklığı / kaynak_kelime_uzunluğu
    float benzerlik = 1.0f - (float)closest.distance / wordLength;
    if(benzerlik <= 0){
        printf("no matching\n");
    } else {
        printf("bunu mu demek istediniz? %s (%.2f)\n", closest.word, benzerlik);
        // en yakın kelimeye yönlendir
        // benzerlik oranını çıktı ver
    }


    
    
    
    // int distance = similar_text(source, target);

    // printf("Distance: %d\n", distance);

    return 0;
}
 // kaynak i satır
// hedef j sütun
