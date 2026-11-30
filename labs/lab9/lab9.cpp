#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>

const int MAX_LINE = 256;
const int MAX_WORDS = 64;
const int MAX_WORD_LEN = 64;

// Формирование текстового файла F1 (не менее 10 строк)
bool createFileF1(const char* filename, int lineCount) {
    FILE* f = std::fopen(filename, "w");
    if (!f) {
        std::perror("Ошибка создания файла F1");
        return false;
    }

    char buf[MAX_LINE];
    std::cout << "Введите " << lineCount << " строк для файла F1:\n";
    for (int i = 0; i < lineCount; ++i) {
        std::cout << "Строка " << (i + 1) << ": ";
        std::cin.getline(buf, MAX_LINE);
        std::fputs(buf, f);
        std::fputs("\n", f);
    }

    std::fclose(f);
    return true;
}

// Построчная печать текстового файла
bool printTextFile(const char* filename, const char* title) {
    FILE* f = std::fopen(filename, "r");
    if (!f) {
        std::perror("Ошибка открытия файла для чтения");
        return false;
    }

    std::cout << "\n" << title << "\n";
    char buf[MAX_LINE];
    int lineNum = 0;
    while (std::fgets(buf, MAX_LINE, f) != nullptr) {
        ++lineNum;
        std::cout << "  " << lineNum << ": " << buf;
        if (buf[std::strlen(buf) - 1] != '\n') {
            std::cout << "\n";
        }
    }

    if (lineNum == 0) {
        std::cout << "  (файл пуст)\n";
    }

    std::fclose(f);
    return true;
}

// Проверка, есть ли в строке хотя бы два одинаковых слова (без учета регистра)
bool hasDuplicateWords(const char* line) {
    char words[MAX_WORDS][MAX_WORD_LEN];
    int wordCount = 0;

    int i = 0;
    while (line[i] != '\0' && wordCount < MAX_WORDS) {
        while (line[i] != '\0' && !std::isalnum(static_cast<unsigned char>(line[i]))) {
            ++i;
        }
        if (line[i] == '\0') {
            break;
        }

        int len = 0;
        while (line[i] != '\0' && std::isalnum(static_cast<unsigned char>(line[i])) && len < MAX_WORD_LEN - 1) {
            words[wordCount][len++] = static_cast<char>(std::tolower(static_cast<unsigned char>(line[i])));
            ++i;
        }
        words[wordCount][len] = '\0';
        ++wordCount;
    }

    for (int a = 0; a < wordCount; ++a) {
        for (int b = a + 1; b < wordCount; ++b) {
            if (std::strcmp(words[a], words[b]) == 0) {
                return true;
            }
        }
    }
    return false;
}

// Копирование из F1 в F2 всех строк, содержащих одинаковые слова
bool copyLinesWithDuplicates(const char* srcFile, const char* dstFile) {
    FILE* fin = std::fopen(srcFile, "r");
    FILE* fout = std::fopen(dstFile, "w");
    if (!fin || !fout) {
        std::perror("Ошибка открытия файлов при копировании");
        if (fin) std::fclose(fin);
        if (fout) std::fclose(fout);
        return false;
    }

    char buf[MAX_LINE];
    while (std::fgets(buf, MAX_LINE, fin) != nullptr) {
        if (hasDuplicateWords(buf)) {
            std::fputs(buf, fout);
        }
    }

    std::fclose(fin);
    std::fclose(fout);
    return true;
}

// Подсчет количества гласных букв в последней строке файла
int countVowelsInLastLine(const char* filename) {
    FILE* f = std::fopen(filename, "r");
    if (!f) {
        std::perror("Ошибка открытия файла F2");
        return -1;
    }

    char buf[MAX_LINE];
    char lastLine[MAX_LINE] = "";
    while (std::fgets(buf, MAX_LINE, f) != nullptr) {
        if (buf[0] != '\n' && buf[0] != '\0') {
            std::strcpy(lastLine, buf);
        }
    }
    std::fclose(f);

    if (lastLine[0] == '\0') {
        return 0;
    }

    int vowels = 0;
    const char* vowelSet = "aeiouyAEIOUY";
    for (int i = 0; lastLine[i] != '\0'; ++i) {
        if (std::strchr(vowelSet, lastLine[i]) != nullptr) {
            ++vowels;
        }
    }
    return vowels;
}

int main() {
    const char* file1 = "F1.txt";
    const char* file2 = "F2.txt";

    int n;
    std::cout << "Введите количество строк для файла F1 (не менее 10): ";
    std::cin >> n;
    std::cin.ignore(1000, '\n');

    if (n < 10) {
        std::cout << "Ошибка: файл F1 должен содержать не менее 10 строк.\n";
        return 1;
    }

    if (!createFileF1(file1, n)) {
        return 1;
    }

    printTextFile(file1, "Содержимое файла F1:");

    if (!copyLinesWithDuplicates(file1, file2)) {
        return 1;
    }

    printTextFile(file2, "Содержимое файла F2 (строки с одинаковыми словами):");

    int vowels = countVowelsInLastLine(file2);
    if (vowels >= 0) {
        std::cout << "\nКоличество гласных букв в последней строке файла F2: " << vowels << "\n";
    }

    return 0;
}
