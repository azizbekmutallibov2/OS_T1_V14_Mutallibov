/*
 * 1-topshiriq, 14-variant
 * Bajardi: Mutallibov Azizbek, 312-24 guruh
 *
 * 1-masala: saralangan massivda ikkilik qidiruv, qadamlar sonini chiqarish.
 *           Massiv saralanmagan bo'lsa, xabar chiqariladi.
 * 2-masala: int *qidir(int *a, int n, int x) - topilgan elementga pointer
 *           yoki NULL qaytaradi; indeks pointerlar ayirmasi (p - a) bilan topiladi.
 */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#define MAX 100

/* Satr oxiridagi bo'shliq va '\n' belgilarini o'tkazib yuboradi */
static const char *bosh_joy_otkaz(const char *s)
{
    while (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\r')
        s++;
    return s;
}

/* Bitta butun sonni xavfsiz o'qiydi (harf kiritilsa 0 qaytaradi) */
static int butun_oqi(const char *taklif, int *natija)
{
    char buf[128];
    char *end;
    long v;

    printf("%s", taklif);
    fflush(stdout);
    if (fgets(buf, sizeof buf, stdin) == NULL)
        return 0;
    errno = 0;
    v = strtol(buf, &end, 10);
    if (end == buf || errno == ERANGE || v < INT_MIN || v > INT_MAX)
        return 0;
    if (*bosh_joy_otkaz(end) != '\0')
        return 0;
    *natija = (int)v;
    return 1;
}

/* Bir qatorda bo'sh joy bilan ajratilgan n ta butun sonni o'qiydi */
static int massiv_oqi(int a[], int n)
{
    char buf[2048];
    const char *s = buf;
    char *end;
    long v;
    int i;

    printf("%d ta elementni bo'sh joy bilan kiriting: ", n);
    fflush(stdout);
    if (fgets(buf, sizeof buf, stdin) == NULL)
        return 0;
    for (i = 0; i < n; i++) {
        errno = 0;
        v = strtol(s, &end, 10);
        if (end == s || errno == ERANGE || v < INT_MIN || v > INT_MAX)
            return 0;               /* son emas yoki sonlar yetarli emas */
        a[i] = (int)v;
        s = end;
    }
    return *bosh_joy_otkaz(s) == '\0'; /* ortiqcha belgi bo'lmasligi kerak */
}

/* Massiv o'sish tartibida saralanganmi? */
static int saralanganmi(const int a[], int n)
{
    int i;
    for (i = 1; i < n; i++)
        if (a[i - 1] > a[i])
            return 0;
    return 1;
}

/* 1-masala: indekslar bilan ikkilik qidiruv.
 * Topilsa indeks, aks holda -1 qaytaradi; qadamlar soni *qadam ga yoziladi. */
static int ikkilik_qidiruv(const int a[], int n, int x, int *qadam)
{
    int chap = 0, ong = n - 1, orta;

    *qadam = 0;
    while (chap <= ong) {
        (*qadam)++;
        orta = chap + (ong - chap) / 2;   /* (chap+ong)/2 to'lib ketmasligi uchun */
        if (a[orta] == x)
            return orta;
        if (a[orta] < x)
            chap = orta + 1;
        else
            ong = orta - 1;
    }
    return -1;
}

/* 2-masala: faqat pointerlar bilan ikkilik qidiruv.
 * Topilgan elementga pointer yoki NULL qaytaradi. */
int *qidir(int *a, int n, int x)
{
    int *chap = a;
    int *ong = a + n - 1;
    int *orta;

    while (chap <= ong) {
        orta = chap + (ong - chap) / 2;   /* pointer + butun son */
        if (*orta == x)
            return orta;
        if (*orta < x)
            chap = orta + 1;
        else
            ong = orta - 1;
    }
    return NULL;
}

int main(void)
{
    int a[MAX];
    int n, x, qadam, indeks;
    int *p;

    if (!butun_oqi("Massiv o'lchamini kiriting (1..100): ", &n)) {
        printf("Xato: butun son kiritilmadi!\n");
        return 1;
    }
    if (n <= 0 || n > MAX) {
        printf("Xato: o'lcham 1 dan %d gacha bo'lishi kerak!\n", MAX);
        return 1;
    }
    if (!massiv_oqi(a, n)) {
        printf("Xato: aynan %d ta butun son kiritilishi kerak!\n", n);
        return 1;
    }
    if (!saralanganmi(a, n)) {
        printf("Xato: massiv o'sish tartibida saralanmagan!\n");
        return 1;
    }
    if (!butun_oqi("Qidiriladigan sonni kiriting: ", &x)) {
        printf("Xato: butun son kiritilmadi!\n");
        return 1;
    }

    /* ---- 1-masala ---- */
    printf("\n--- 1-masala (indekslar bilan) ---\n");
    indeks = ikkilik_qidiruv(a, n, x, &qadam);
    if (indeks >= 0)
        printf("%d soni topildi, indeksi: %d\n", x, indeks);
    else
        printf("%d soni massivda yo'q\n", x);
    printf("Qidiruv qadamlari soni: %d\n", qadam);

    /* ---- 2-masala ---- */
    printf("\n--- 2-masala (pointerlar bilan) ---\n");
    printf("Massiv boshi manzili (a): %p\n", (void *)a);
    p = qidir(a, n, x);
    if (p != NULL) {
        printf("Topilgan element manzili (p): %p\n", (void *)p);
        printf("Qiymat *p = %d, indeks p - a = %ld\n", *p, (long)(p - a));
    } else {
        printf("qidir() NULL qaytardi: %d soni topilmadi\n", x);
    }
    return 0;
}
