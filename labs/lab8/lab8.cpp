#include <iostream>
#include <cstdio>
#include <cstring>
#include <iomanip>

struct State {
    char name[64];
    char language[64];
    char currency[32];
    double rateToUSD;
};

// Ввод одной структуры "Государство" с клавиатуры
State inputState() {
    State st{};
    std::cout << "  Название государства: ";
    std::cin.getline(st.name, sizeof(st.name));
    std::cout << "  Государственный язык: ";
    std::cin.getline(st.language, sizeof(st.language));
    std::cout << "  Денежная единица: ";
    std::cin.getline(st.currency, sizeof(st.currency));
    std::cout << "  Курс валюты относительно $: ";
    std::cin >> st.rateToUSD;
    std::cin.ignore(1000, '\n');
    return st;
}

// Формирование двоичного файла из count записей
bool createFile(const char* filename, int count) {
    FILE* f = std::fopen(filename, "wb");
    if (!f) {
        std::perror("Ошибка открытия файла для записи");
        return false;
    }

    for (int i = 0; i < count; ++i) {
        std::cout << "Запись #" << (i + 1) << ":\n";
        State st = inputState();
        if (std::fwrite(&st, sizeof(State), 1, f) != 1 || std::ferror(f)) {
            std::cerr << "Ошибка записи структуры в файл.\n";
            std::fclose(f);
            return false;
        }
    }

    std::fclose(f);
    return true;
}

// Печать содержимого двоичного файла
bool printFile(const char* filename, const char* title) {
    FILE* f = std::fopen(filename, "rb");
    if (!f) {
        std::perror("Ошибка открытия файла для чтения");
        return false;
    }

    std::cout << "\n" << title << "\n";
    State st{};
    int idx = 0;
    while (std::fread(&st, sizeof(State), 1, f) == 1) {
        ++idx;
        std::cout << idx << ". " << st.name
                  << " | Язык: " << st.language
                  << " | Валюта: " << st.currency
                  << " | Курс к $: " << std::fixed << std::setprecision(4) << st.rateToUSD << "\n";
    }

    if (std::ferror(f)) {
        std::cerr << "Ошибка чтения из файла.\n";
        std::fclose(f);
        return false;
    }

    if (idx == 0) {
        std::cout << "  (файл пуст)\n";
    }

    std::fclose(f);
    return true;
}

// Поиск записи с указанным названием государства
bool findStateByName(const char* filename, const char* targetName) {
    FILE* f = std::fopen(filename, "rb");
    if (!f) {
        std::perror("Ошибка открытия файла при поиске");
        return false;
    }

    State st{};
    bool found = false;
    while (std::fread(&st, sizeof(State), 1, f) == 1) {
        if (std::strcmp(st.name, targetName) == 0) {
            found = true;
            break;
        }
    }

    if (std::ferror(f)) {
        std::cerr << "Ошибка чтения файла при поиске.\n";
    }

    std::fclose(f);
    return found;
}

// Удаление элемента с указанным названием через вспомогательный файл
bool deleteByName(const char* filename, const char* targetName) {
    if (!findStateByName(filename, targetName)) {
        std::cout << "\nГосударство \"" << targetName << "\" не найдено в файле.\n";
        return false;
    }

    const char* tempName = "temp_states.dat";
    FILE* fin = std::fopen(filename, "rb");
    FILE* fout = std::fopen(tempName, "wb");
    if (!fin || !fout) {
        std::perror("Ошибка открытия файла при удалении");
        if (fin) std::fclose(fin);
        if (fout) std::fclose(fout);
        return false;
    }

    State st{};
    while (std::fread(&st, sizeof(State), 1, fin) == 1) {
        if (std::strcmp(st.name, targetName) != 0) {
            if (std::fwrite(&st, sizeof(State), 1, fout) != 1) {
                std::cerr << "Ошибка записи во вспомогательный файл.\n";
                std::fclose(fin);
                std::fclose(fout);
                return false;
            }
        }
    }

    std::fclose(fin);
    std::fclose(fout);

    if (std::remove(filename) != 0 || std::rename(tempName, filename) != 0) {
        std::perror("Ошибка замены файла после удаления");
        return false;
    }

    return true;
}

// Добавление addCount элементов в конец файла
bool appendStates(const char* filename, int addCount) {
    FILE* f = std::fopen(filename, "ab");
    if (!f) {
        std::perror("Ошибка открытия файла для добавления");
        return false;
    }

    for (int i = 0; i < addCount; ++i) {
        std::cout << "Добавление записи #" << (i + 1) << ":\n";
        State st = inputState();
        if (std::fwrite(&st, sizeof(State), 1, f) != 1 || std::ferror(f)) {
            std::cerr << "Ошибка дозаписи структуры в файл.\n";
            std::fclose(f);
            return false;
        }
    }

    std::fclose(f);
    return true;
}

int main() {
    const char* filename = "states.dat";

    int n;
    std::cout << "Введите количество государств (не менее 5): ";
    std::cin >> n;
    std::cin.ignore(1000, '\n');

    if (n < 5) {
        std::cout << "Ошибка: необходимо ввести не менее 5 записей.\n";
        return 1;
    }

    if (!createFile(filename, n)) {
        return 1;
    }
    printFile(filename, "Исходное содержимое файла:");

    char target[64];
    std::cout << "\nВведите название государства для удаления: ";
    std::cin.getline(target, sizeof(target));

    if (deleteByName(filename, target)) {
        printFile(filename, "Содержимое файла после удаления:");
    }

    std::cout << "\nДобавление 2 элементов в конец файла:\n";
    if (appendStates(filename, 2)) {
        printFile(filename, "Итоговое содержимое файла после добавления:");
    }

    return 0;
}
