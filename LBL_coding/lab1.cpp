#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <cstring>
#include <vector>
#include <string>

using namespace std;

struct FanoSymbol {
    unsigned char symbol;
    double probability;
    vector<int> code; 
    int codeLength;
};

bool file_opening_to_binary(const char* filename, int frequency[256], long long& total_bytes) {
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cout << "Не удалось открыть файл " << filename << "\n";
        return false;
    }
    char byte;
    total_bytes = 0;
    while (file.get(byte)) {
        frequency[(unsigned char)byte]++;
        total_bytes++;
    }
    file.close();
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

FanoSymbol* prepare_alphabet(int frequency[256], long long total_bytes, int unique_count) {
    FanoSymbol* symbols = new FanoSymbol[unique_count];
    int idx = 0;
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            symbols[idx].symbol = i;
            symbols[idx].probability = (double)frequency[i] / total_bytes;
            symbols[idx].codeLength = 0;
            symbols[idx].code.resize(20, 0); // Резервируем место под код
            idx++;
        }
    }
    sort_symbols(symbols, unique_count);
    return symbols;
}

int find_median(FanoSymbol* P, int L, int R) {
    double S_L = 0;
    for (int i = L; i <= R - 1; i++) {
        S_L = S_L + P[i].probability;
    }
    double S_R = P[R].probability;
    int m = R;
    while (S_L >= S_R) {
        m = m - 1;
        S_L = S_L - P[m].probability;
        S_R = S_R + P[m].probability;
    }
    return m;
}

void Fano(FanoSymbol* P, int L, int R, int k) {
    if (L < R) {
        int m = find_median(P, L, R);
        
        for (int i = L; i <= R; i++) {
            if (i <= m) {
                P[i].code[k] = 0;
            } else {
                P[i].code[k] = 1;
            }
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
        double diff = abs(leftSum - rightSum);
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
            if (i <= m) {
                P[i].code[k] = 0;
            } else {
                P[i].code[k] = 1;
            }
            P[i].codeLength++;
        }
        
        FanoA2(P, L, m, k + 1);
        FanoA2(P, m + 1, R, k + 1);
    }
}

void print_table_and_metrics(FanoSymbol* symbols, int unique_count, const char* title) {
    cout << "\n--- " << title << " ---\n";
    cout << left << setw(12) << "Символ" 
         << setw(15) << "Вероятность" 
         << setw(20) << "Код Фано" 
         << setw(10) << "Длина" << "\n";
    cout << string(60, '-') << "\n";

    double Lmidle = 0;
    double H = 0;
    double kraftSum = 0;

    for (int i = 0; i < unique_count; i++) {
        // Вывод символа
        if (symbols[i].symbol >= 32 && symbols[i].symbol <= 126) {
            cout << "'" << (char)symbols[i].symbol << "'";
        } else {
            cout << "0x" << hex << (int)symbols[i].symbol << dec;
        }
        cout << setw(12) << ""; // Отступ

        cout << fixed << setprecision(6) << symbols[i].probability;
        cout << setw(12) << ""; // Отступ

        for (int j = 0; j < symbols[i].codeLength; j++) {
            cout << symbols[i].code[j];
        }
        cout << setw(8) << ""; // Отступ

        cout << symbols[i].codeLength << "\n";

        Lmidle += symbols[i].probability * symbols[i].codeLength;
        if (symbols[i].probability > 0) {
            H -= symbols[i].probability * log2(symbols[i].probability);
        }
        kraftSum += pow(2, -symbols[i].codeLength);
    }

    double redundancy = Lmidle - H;
    bool kraftOk = (kraftSum <= 1.0 + 1e-9);

    cout << "\n" << string(60, '-') << "\n";
    cout << "Неравенство Крафта: Сумма(2^-li) = " << kraftSum 
         << " -> " << (kraftOk ? "Выполняется" : "НЕ выполняется") << "\n";
    cout << "Энтропия исходного текста (H): " << H << "\n";
    cout << "Средняя длина кодового слова (Lmidle): " << Lmidle << "\n";
    cout << "Избыточность кода Фано: " << redundancy << "\n";
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    const char* filename = "input.txt"; 
    int frequency[256] = {0};
    long long total_bytes = 0;

    if (!file_opening_to_binary(filename, frequency, total_bytes)) {
        return 1;
    }

    int unique_count = 0;
    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) unique_count++;
    }

    cout << "Всего байт в файле: " << total_bytes << "\n";
    cout << "Уникальных символов (байтов): " << unique_count << "\n";

    
    FanoSymbol* symbols_classic = prepare_alphabet(frequency, total_bytes, unique_count);
    Fano(symbols_classic, 0, unique_count - 1, 0);
    print_table_and_metrics(symbols_classic, unique_count, "ПУНКТ 2: Классический код Фано");

   
    FanoSymbol* symbols_a2 = prepare_alphabet(frequency, total_bytes, unique_count);
    FanoA2(symbols_a2, 0, unique_count - 1, 0);
    print_table_and_metrics(symbols_a2, unique_count, "ПУНКТ 4: Код Фано с медианой А2");

    delete[] symbols_classic;
    delete[] symbols_a2;

    return 0;
}