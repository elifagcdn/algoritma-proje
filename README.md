# Google "Bunu mu demek istediniz?" Algoritması

Google ve benzeri arama motorlarında arama yapılırken, kelime yanlış yazıldığında arama motoru doğru olabilecek kelimeyi bulur ve "Bunu mu demek istediniz?" şeklinde önünüze çıkarır.

Bu program da aynı mantıkla çalışır. Kullanıcıdan bir kelime alır, `words.txt` dosyasındaki kelimelerle karşılaştırır ve en yakın olanı benzerlik oranıyla birlikte önerir. Program Windows ile uyumludur.

## Algoritma

Kelimeler arasındaki yakınlık Levenshtein uzaklığı ile bulunur. Bu uzaklık, bir kelimeyi diğerine çevirmek için gereken en az işlem sayısıdır. İşlemler harf ekleme, harf silme ve harf değiştirmedir.

Harfleri sadece aynı sırada karşılaştırmak yeterli değildir, çünkü bir harf eksik veya fazla olduğunda diğer harfler kayar. Örneğin `alem` ile `kalem` aynı sırada karşılaştırıldığında hiçbir harf eşleşmez. Levenshtein ise başa sadece `k` eklenmesi gerektiğini bulur ve uzaklık 1 olur.

## Benzerlik Oranı

Benzerlik oranı şu şekilde hesaplanır:

```
benzerlik = 1 - uzaklık / girilen kelimenin uzunluğu
```

`alem` girildiğinde `kalem` bulunursa benzerlik 1 - 1/4 = 0.75 olur. Oran 0 veya daha küçükse program `no matching` yazar.

## Örnek

```
Aramak istediginiz kelimeyi girin: alem
bunu mu demek istediniz? kalem (0.75)
```

Bu örnek için `kalem` kelimesinin listede bulunması gerekir.

## Notlar

- Kelime listesinde her satırda bir kelime olmalıdır.
- İngilizce harflerde büyük küçük harf ayrımı yapılmaz.
- Türkçe karakterler 2 bayt tuttuğu için sonuç beklenenden farklı çıkabilir.
- Aynı uzaklıkta birden fazla kelime varsa listede önce gelen seçilir.
- Tam eşleşme bulunduğunda arama durur.
