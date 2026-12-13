#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <cstring>
#include <vector>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <utility>

using namespace std;

struct FanoSymbol {
    int symbol;              
    double probability;
    vector<int> code;
    int codeLength;
};

int utf8Len(const char* s) {
    int n = 0;
    while (*s) {
        if (((unsigned char)*s & 0xC0) != 0x80) n++;
        s++;
    }
    return n;
}

void encodeUTF8(int cp, char* out) {
    if (cp < 0x80) {
        out[0] = cp; out[1] = 0;
    } else if (cp < 0x800) {
        out[0] = 0xC0 | (cp >> 6);
        out[1] = 0x80 | (cp & 0x3F);
        out[2] = 0;
    } else if (cp < 0x10000) {
        out[0] = 0xE0 | (cp >> 12);
        out[1] = 0x80 | ((cp >> 6) & 0x3F);
        out[2] = 0x80 | (cp & 0x3F);
        out[3] = 0;
    } else {
        out[0] = 0xF0 | (cp >> 18);
        out[1] = 0x80 | ((cp >> 12) & 0x3F);
        out[2] = 0x80 | ((cp >> 6) & 0x3F);
        out[3] = 0x80 | (cp & 0x3F);
        out[4] = 0;
    }
}

int decodeUTF8(const unsigned char* b, long size, int* out) {
    int cnt = 0;
    long i = 0;
    while (i < size) {
        int c = b[i];
        int cp = c;
        int adv = 1;
        if ((c & 0xE0) == 0xC0 && i + 1 < size) {
            cp = ((c & 0x1F) << 6) | (b[i + 1] & 0x3F);
            adv = 2;
        } else if ((c & 0xF0) == 0xE0 && i + 2 < size) {
            cp = ((c & 0x0F) << 12) | ((b[i + 1] & 0x3F) << 6) | (b[i + 2] & 0x3F);
            adv = 3;
        } else if ((c & 0xF8) == 0xF0 && i + 3 < size) {
            cp = ((c & 0x07) << 18) | ((b[i + 1] & 0x3F) << 12) |
                 ((b[i + 2] & 0x3F) << 6) | (b[i + 3] & 0x3F);
            adv = 4;
        }
        out[cnt++] = cp;
        i += adv;
    }
    return cnt;
}

void symbolName(int cp, char* buf) {
    if (cp == ' ')          strcpy(buf, "_");
    else if (cp == '\n')    strcpy(buf, "\\n");
    else if (cp == '\r')    strcpy(buf, "\\r");
    else if (cp == '\t')    strcpy(buf, "\\t");
    else if (cp < 32)       sprintf(buf, "U+%04X", cp);
    else                    encodeUTF8(cp, buf);
}

bool file_opening_to_binary(const char* filename, vector<int>& symbols, long& totalSymbols, long& fileSizeBytes) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл " << filename << "\n";
        return false;
    }
    file.seekg(0, ios::end);
    fileSizeBytes = file.tellg(); 
    file.seekg(0, ios::beg);
    if (fileSizeBytes <= 0) {
        cout << "Файл пустой\n";
        return false;
    }
    unsigned char* buf = new unsigned char[fileSizeBytes + 1];
    file.read((char*)buf, fileSizeBytes);
    file.close();

    symbols.resize(fileSizeBytes + 1);
    totalSymbols = decodeUTF8(buf, fileSizeBytes, symbols.data());
    symbols.resize(totalSymbols);
    delete[] buf;
    return true;
}

void sort_symbols(FanoSymbol* symbols, int unique_count) {
    for (int j = 0; j < unique_count - 1; j++) {
        for (int i = 0; i < unique_count - 1 - j; i++) {
            if (symbols[i].probability < symbols[i + 1].probability) {
                swap(symbols[i], symbols[i + 1]);
            }
        }
    }
}

int find_median(FanoSymbol* P, int L, int R) {
    double S_L = 0;
    for (int i = L; i <= R - 1; i++) S_L += P[i].probability;
    double S_R = P[R].probability;
    int m = R;
    while (S_L >= S_R) {
        m--;
        S_L -= P[m].probability;
        S_R += P[m].probability;
    }
    return m;
}

void Fano(FanoSymbol* P, int L, int R, int k) {
    if (L < R) {
        int m = find_median(P, L, R);
        for (int i = L; i <= R; i++) {
            P[i].code[k] = (i <= m) ? 0 : 1;
            P[i].codeLength++;
        }
        Fano(P, L, m, k + 1);
        Fano(P, m + 1, R, k + 1);
    }
}

int find_median_A2(FanoSymbol* P, int left, int right) {
    if (left >= right) return left;

    double total = 0;
    for (int i = left; i <= right; i++) total += P[i].probability;

    double sum = 0;
    int best = left;
    double bestDiff = total;

    for (int i = left; i <= right; i++) {
        double leftSum = sum;
        double rightSum = total - sum - P[i].probability;
        double diff = fabs(leftSum - rightSum);
        if (diff < bestDiff) {
            bestDiff = diff;
            best = i;
        }
        sum += P[i].probability;
    }
    return best;
}

void FanoA2(FanoSymbol* P, int L, int R, int k) {
    if (L < R) {
        int m = find_median_A2(P, L, R);
        for (int i = L; i <= R; i++) {
            P[i].code[k] = (i <= m) ? 0 : 1;
            P[i].codeLength++;
        }
        FanoA2(P, L, m, k + 1);
        FanoA2(P, m + 1, R, k + 1);
    }
}

void printLine(int w) {
    for (int i = 0; i < w; i++) putchar('-');
    putchar('\n');
}

void print_code_table(FanoSymbol* symbols, int n, const char* title) {
    printf("\n%s\n", title);
    printLine(81);
    printf("|  Символ  | Вероятность символа |   Кодовое слово   | Длина кодового слова |\n");
    printLine(81);
    for (int i = 0; i < n; i++) {
        char name[16];
        symbolName(symbols[i].symbol, name);
        int pad = 6 - utf8Len(name);
        if (pad < 0) pad = 0;

        string codeStr;
        for (int j = 0; j < symbols[i].codeLength; j++)
            codeStr += char('0' + symbols[i].code[j]);

        printf("|    %s%*s| %-19.6f | %-18s| %-20d |\n",
               name, pad, "", symbols[i].probability,
               codeStr.c_str(), symbols[i].codeLength);
    }
    printLine(81);
}

void print_check_table(FanoSymbol* symbols, int n, const char* title) {
    double Lmidle = 0, H = 0, kraftSum = 0;
    for (int i = 0; i < n; i++) {
        Lmidle += symbols[i].probability * symbols[i].codeLength;
        if (symbols[i].probability > 0)
            H -= symbols[i].probability * log2(symbols[i].probability);
        kraftSum += pow(2, -symbols[i].codeLength);
    }
    double redundancy = Lmidle - H;
    bool kraftOk = (kraftSum <= 1.0 + 1e-9);

    printf("\n%s\n", title);
    printLine(109);
    printf("| Неравенство Крафта | Энтропия исходного текста | Средняя длина кодового слова | Избыточность кода Фано |\n");
    printLine(109);
    printf("| %-18.6f | %-25.6f | %-28.6f | %-22.6f |\n",
           kraftSum, H, Lmidle, redundancy);
    printLine(109);
    printf("Неравенство Крафта %s (сумма 2^(-L) = %.6f <= 1)\n",
           kraftOk ? "выполняется" : "не выполняется", kraftSum);

    printf("Сравнение: Средняя длина (L = %.6f) %s энтропии (H = %.6f). Разница = %.6f\n",
        Lmidle, (Lmidle > H) ? ">" : "<=", H, redundancy);
}

void print_compression_stats(FanoSymbol* symbols, int n, const vector<int>& text, int totalSymbols, const char* title) {
    long originalBytes = 0;
    for (int i = 0; i < totalSymbols; i++) {
        int cp = text[i];
        if (cp < 0x80) originalBytes += 1;
        else if (cp < 0x800) originalBytes += 2;
        else if (cp < 0x10000) originalBytes += 3;
        else originalBytes += 4;
    }
    long originalBits = originalBytes * 8;
    long encodedBits = 0;
    for (int i = 0; i < totalSymbols; i++) {
        int cp = text[i];
        for (int j = 0; j < n; j++) {
            if (symbols[j].symbol == cp) {
                encodedBits += symbols[j].codeLength;
                break;
            }
        }
    }

    printf("\n %s \n", title);
    printf("Длина закодированной последовательности: %ld бит\n", encodedBits);
    printf("Исходный размер текста в UTF-8: %ld бит (%ld байт)\n", originalBits, originalBytes);
    if (encodedBits > 0) {
        printf("Коэффициент сжатия: %.2f (%.2f%% от исходного)\n",
               (double)originalBits / encodedBits,
               (double)encodedBits / originalBits * 100.0);
    }
}

int main(int argc, char* argv[]) {
    const char* filename = (argc > 1) ? argv[1] : "Naruto.txt";

    vector<int> symbols;
    long totalSymbols = 0;
    long fileSizeBytes = 0;
    if (!file_opening_to_binary(filename, symbols, totalSymbols, fileSizeBytes)) return 1;

    cout << "Размер файла: " << fileSizeBytes << " байт";
    if (fileSizeBytes >= 1024) {
        cout << " (" << fixed << setprecision(1) << (double)fileSizeBytes / 1024.0 << " Кбайт)";
    }
    cout << "\n";
    cout << "Всего символов в файле: " << totalSymbols << "\n";
    vector<pair<int,int>> freqVec;
    for (int i = 0; i < totalSymbols; i++) {
        int cp = symbols[i];
        bool found = false;
        for (auto& p : freqVec) {
            if (p.first == cp) { p.second++; found = true; break; }
        }
        if (!found) freqVec.push_back({cp, 1});
    }

    int unique_count = (int)freqVec.size();
    cout << "Уникальных символов: " << unique_count << "\n";

    auto makeAlphabet = [&]() -> FanoSymbol* {
        FanoSymbol* arr = new FanoSymbol[unique_count];
        for (int i = 0; i < unique_count; i++) {
            arr[i].symbol = freqVec[i].first;
            arr[i].probability = (double)freqVec[i].second / totalSymbols;
            arr[i].codeLength = 0;
            arr[i].code.resize(64, 0);
        }
        sort_symbols(arr, unique_count);
        return arr;
    };

    FanoSymbol* classic = makeAlphabet();
    Fano(classic, 0, unique_count - 1, 0);
    print_code_table(classic, unique_count, "Код Фано");
    print_check_table(classic, unique_count, "Проверка кода Фано");

    print_compression_stats(classic, unique_count, symbols, totalSymbols, "Сжатие классическим кодом Фано");

    FanoSymbol* a2 = makeAlphabet();
    FanoA2(a2, 0, unique_count - 1, 0);
    print_code_table(a2, unique_count, "Код Фано с медианой A2");
    print_check_table(a2, unique_count, "Проверка кода Фано с медианой A2");

    print_compression_stats(a2, unique_count, symbols, totalSymbols, "Сжатие кодом Фано с медианой A2");
    delete[] classic;
    delete[] a2;
    return 0;
}