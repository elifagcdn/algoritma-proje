#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int getStringLength(char* string) {
    int i = 0;

    while (string[i] != '\0') {
        i++;
    }
    // kelime sonunda \0'a gelene kadar sayar.
    return i;
}

int getMin(int a, int b, int c) {
    // verilen 3 integer değişkenden minimumunu bulur
    // levenshtein için gerekli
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
    // uzun olan -> source / uzunluk n / satır / index=i
    // kısa olan -> target / uzunluk m / sütun / index=j
    if (n < m) {
        char* temp = source;
        source = target;
        target = temp;
        // stringleri ve uzunluklarını yer değiştiriyoruz
        // sütun sütun geziyoruz ve bellekte tutuyoruz, dolayısıyla 
        // kısa olanın sütunda olmasını istiyoruz
        int tempLength = n;
        n = m;
        m = tempLength;
    }
    int previous[m + 1];
    int current[m + 1];

    for(int r = 0; r <= m; r++){
        previous[r]= r;
        // m(kısa olan kelimenin uzunluğu)
        // kısa olan kelimeyle boş string ile yapılacak karşılaştırmalar için dizi oluşturur
        // örneğin m=5 için [0, 1, 2, 3, 4, 5]
    }

    for (int i = 1; i <= n; i++) {
        // previous'u doldurduğumuz for döngüsünü, burada sütun için yapıyoruz
        // previous gibi tekte bir array dolduramayacağımız için(sadece bir önceki ve şimdiki satırlara erişebiliyoruz
        // dolayısıyla tek bir sütun değerine erişimimiz var)
        // tek tek boş stringe olan uzaklık değerini dolduruyoruz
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

    return previous[m];
}
// Mac OS 9 öncesi -> \r
// Windows -> \r\n (Program şu anda Windows üzerinde çalışıyor)
// Linux/Unix -> \n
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

    // benzerlik = 1 - (levenshtein_uzaklığı / kaynak_kelime_uzunluğu)
    // direkt olarak harf eşleşmesi kullanmama sebebimiz harf silme veya eklemede 0 çıkması
    // örneğin alem -> kalem 
    // levenshtein ile: uzaklık -> 1(k ekle) benzerlik -> 1 / 4 = 0.25 
    // eşleşme ile: 0 harf eşleşmesi -> 0.00
    float benzerlik = 1.0f - (float)closest.distance / wordLength;
    if(benzerlik <= 0){
        printf("no matching\n");
    } else {
        printf("bunu mu demek istediniz? %s (%.2f)\n", closest.word, benzerlik);
        // en yakın kelimeye yönlendir
        // benzerlik oranını çıktı ver
    }

    return 0;
}
