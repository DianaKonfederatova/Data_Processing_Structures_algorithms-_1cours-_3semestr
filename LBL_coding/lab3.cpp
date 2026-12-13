#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <locale.h>

#define MAX_SYMBOLS 256

struct Node {
    int ch;
    int count;
    double p;
    int length;
    char code[64];
};

double P[MAX_SYMBOLS * 2]; 
char C[MAX_SYMBOLS * 2][64]; 
int L[MAX_SYMBOLS * 2];      

unsigned char* readFile(const char* path, long* size) {
    FILE* f = fopen(path, "rb");
    if (f == NULL) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    rewind(f);
    unsigned char* buf = (unsigned char*)malloc(n + 1);
    if (fread(buf, 1, n, f) != (size_t)n) {
        fclose(f); free(buf); return NULL;
    }
    buf[n] = 0; fclose(f); *size = n;
    return buf;
}

int decodeUTF8(const unsigned char* b, long size, int* out) {
    int cnt = 0; long i = 0;
    while (i < size) {
        int c = b[i]; int cp = c; int adv = 1;
        if ((c & 0xE0) == 0xC0 && i + 1 < size) {
            cp = ((c & 0x1F) << 6) | (b[i + 1] & 0x3F); adv = 2;
        } else if ((c & 0xF0) == 0xE0 && i + 2 < size) {
            cp = ((c & 0x0F) << 12) | ((b[i + 1] & 0x3F) << 6) | (b[i + 2] & 0x3F); adv = 3;
        } else if ((c & 0xF8) == 0xF0 && i + 3 < size) {
            cp = ((c & 0x07) << 18) | ((b[i + 1] & 0x3F) << 12) | ((b[i + 2] & 0x3F) << 6) | (b[i + 3] & 0x3F); adv = 4;
        }
        out[cnt++] = cp; i += adv;
    }
    return cnt;
}

void encodeUTF8(int cp, char* out) {
    if (cp < 0x80) { out[0] = cp; out[1] = 0; }
    else if (cp < 0x800) { out[0] = 0xC0 | (cp >> 6); out[1] = 0x80 | (cp & 0x3F); out[2] = 0; }
    else if (cp < 0x10000) {
        out[0] = 0xE0 | (cp >> 12); out[1] = 0x80 | ((cp >> 6) & 0x3F); out[2] = 0x80 | (cp & 0x3F); out[3] = 0;
    } else {
        out[0] = 0xF0 | (cp >> 18); out[1] = 0x80 | ((cp >> 12) & 0x3F);
        out[2] = 0x80 | ((cp >> 6) & 0x3F); out[3] = 0x80 | (cp & 0x3F); out[4] = 0;
    }
}

int utf8Bytes(int cp) {
    if (cp < 0x80) return 1; if (cp < 0x800) return 2; if (cp < 0x10000) return 3; return 4;
}

int utf8Len(const char* s) {
    int n = 0; while (*s) { if (((unsigned char)*s & 0xC0) != 0x80) n++; s++; } return n;
}

void symbolName(int cp, char* buf) {
    if (cp == ' ') strcpy(buf, "_");
    else if (cp == '\n') strcpy(buf, "\\n");
    else if (cp == '\r') strcpy(buf, "\\r");
    else if (cp == '\t') strcpy(buf, "\\t");
    else if (cp < 32) sprintf(buf, "U+%04X", cp);
    else encodeUTF8(cp, buf);
}

int Up(int n, double q) {
    int j = 0;
    int i;

    for (i = n - 1; i >= 1; i--) {
        if (P[i - 1] <= q) {
            P[i] = P[i - 1];
        } else {
            j = i;
            break; 
        }
    }
    if (i == 0) j = 0; 
    P[j] = q;
    return j;
}

void Down(int n, int j) {
    char S[64];
    int len_S;
    
    strcpy(S, C[j]);
    len_S = L[j];
    
    for (int i = j; i <= n - 2; i++) {
        strcpy(C[i], C[i + 1]);
        L[i] = L[i + 1];
    }
    
    strcpy(C[n - 2], S);
    L[n - 2] = len_S;
    C[n - 2][len_S] = '0';
    C[n - 2][len_S + 1] = '\0';
    L[n - 2] = len_S + 1;
    
    strcpy(C[n - 1], S);
    L[n - 1] = len_S;
    C[n - 1][len_S] = '1';
    C[n - 1][len_S + 1] = '\0';
    L[n - 1] = len_S + 1;
}

void Huffman(int n) {
    if (n == 2) {
        strcpy(C[0], "0"); L[0] = 1;
        strcpy(C[1], "1"); L[1] = 1;
    } else {
        double q = P[n - 2] + P[n - 1];
        int j = Up(n, q);
        Huffman(n - 1);
        Down(n, j);
    }
}


void printLine(int w) { for (int i = 0; i < w; i++) putchar('-'); putchar('\n'); }

void printCodeTable(struct Node items[], int n) {
    printf("\nКод Хаффмана\n");
    printLine(77);
    printf("|  Символ  | Вероятность символа |   Кодовое слово   | Длина кодового слова |\n");
    printLine(77);
    for (int i = 0; i < n; i++) {
        char name[16];
        symbolName(items[i].ch, name);
        int pad = 6 - utf8Len(name);
        if (pad < 0) pad = 0;
        printf("|    %s%*s| %-19.4f | %-18s| %-20d |\n", name, pad, "", items[i].p, items[i].code, items[i].length);
    }
    printLine(77);
}

void printCheckTable(double K, double H, double L, const char* title) {
    printf("\n%s\n", title);
    printLine(109);
    printf("| Неравенство Крафта | Энтропия исходного текста | Средняя длина кодового слова | Избыточность кода Хаффмана|\n");
    printLine(109);
    printf("| %-18.4f | %-25.4f | %-28.4f | %-25.4f |\n", K, H, L, L - H);
    printLine(109);
    printf("Неравенство Крафта %s (сумма 2^(-L) = %.4f <= 1)\n", K <= 1.0 + 1e-9 ? "выполняется" : "НЕ выполняется", K);
}

void encodeFragment(struct Node items[], int n, int* cps, int total) {
    int frag = total < 100 ? total : 100;
    long bits = 0, bytes = 0;

    printf("\nЗакодированные первые %d символов\n", frag);
    for (int i = 0; i < frag; i++) {
        int k = -1;
        for (int j = 0; j < n; j++) {
            if (items[j].ch == cps[i]) { k = j; break; }
        }
        printf("%s", items[k].code);
        bits += items[k].length;
        bytes += utf8Bytes(cps[i]);
    }
    printf("\n\nДлина закодированной последовательности: %ld бит\n", bits);
    printf("Исходный размер: %ld бит (%ld байт)\n", bytes * 8, bytes);
    printf("Коэффициент сжатия: %.2f (%.2f%% от исходного)\n", (double)(bytes * 8) / bits, (double)bits / (bytes * 8) * 100.0);
}

int countSymbols(int* cps, int total, struct Node* items) {
    int n = 0;
    for (int i = 0; i < total; i++) {
        int found = -1;
        for (int j = 0; j < n; j++) {
            if (items[j].ch == cps[i]) { found = j; break; }
        }
        if (found >= 0) items[found].count++;
        else if (n < MAX_SYMBOLS) {
            items[n].ch = cps[i]; items[n].count = 1;
            items[n].p = 0; items[n].length = 0; items[n].code[0] = 0;
            n++;
        }
    }
    for (int i = 0; i < n; i++) items[i].p = (double)items[i].count / total;
    return n;
}

int compareProb(const void *a, const void *b) {
    struct Node *nodeA = (struct Node *)a;
    struct Node *nodeB = (struct Node *)b;
    if (nodeA->p < nodeB->p) return 1;
    if (nodeA->p > nodeB->p) return -1;
    return 0;
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Russian");

    const char* filename = "Naruto.txt";
    if (argc > 1) filename = argv[1];

    long size = 0;
    unsigned char* bytes = readFile(filename, &size);
    if (bytes == NULL) {
        printf("\nФайл %s не найден\n", filename);
        return 1;
    }

    int* cps = (int*)malloc(sizeof(int) * (size + 1));
    int total = decodeUTF8(bytes, size, cps);
    free(bytes);

    if (total == 0) { printf("\nФайл пустой\n"); free(cps); return 1; }

    struct Node items[MAX_SYMBOLS];
    int n = countSymbols(cps, total, items);

    printf("\nРазмер файла: %ld байт\n", size);
    printf("Символов в файле: %d, различных: %d\n", total, n);

    qsort(items, n, sizeof(struct Node), compareProb);

    for (int i = 0; i < n; i++) {
        P[i] = items[i].p;
        C[i][0] = '\0';
        L[i] = 0;
    }

    Huffman(n);

    for (int i = 0; i < n; i++) {
        strcpy(items[i].code, C[i]);
        items[i].length = L[i];
    }

    double K = 0.0, H = 0.0, avgL = 0.0;
    for (int i = 0; i < n; i++) {
        K += pow(2.0, -items[i].length);
        H -= items[i].p * log2(items[i].p);
        avgL += items[i].p * items[i].length;
    }

    printCodeTable(items, n);
    printCheckTable(K, H, avgL, "Код Хаффмана");
    encodeFragment(items, n, cps, total);

    free(cps);
    return 0;
}