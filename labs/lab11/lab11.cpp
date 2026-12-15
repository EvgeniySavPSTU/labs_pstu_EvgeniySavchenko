#include <iostream>
#include <cstdio>
#include <cstring>

const int MAX_STR = 256;

// Узел двунаправленного списка со строковым ключом (char*)
struct Node {
    char* key;
    Node* prev;
    Node* next;
};

// Структура двунаправленного списка
struct List {
    Node* head;
    Node* tail;
};

// Инициализация пустого списка
void initList(List& list) {
    list.head = nullptr;
    list.tail = nullptr;
}

// Создание нового узла с копированием строки str
Node* createNode(const char* str) {
    Node* node = new Node;
    std::size_t len = std::strlen(str);
    node->key = new char[len + 1];
    std::strcpy(node->key, str);
    node->prev = nullptr;
    node->next = nullptr;
    return node;
}

// Добавление элемента в конец списка
void pushBack(List& list, const char* str) {
    Node* node = createNode(str);
    if (list.tail == nullptr) {
        list.head = node;
        list.tail = node;
    } else {
        node->prev = list.tail;
        list.tail->next = node;
        list.tail = node;
    }
}

// Добавление элемента в начало списка
void pushFront(List& list, const char* str) {
    Node* node = createNode(str);
    if (list.head == nullptr) {
        list.head = node;
        list.tail = node;
    } else {
        node->next = list.head;
        list.head->prev = node;
        list.head = node;
    }
}

// 1. Создание списка из n элементов, вводимых с клавиатуры
void createList(List& list, int n) {
    initList(list);
    char buf[MAX_STR];
    std::cout << "Введите " << n << " строк для формирования списка:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << "Элемент " << (i + 1) << ": ";
        std::cin.getline(buf, MAX_STR);
        pushBack(list, buf);
    }
}

// 4. Печать списка
void printList(const List& list) {
    if (list.head == nullptr) {
        std::cout << "Список пустой\n";
        return;
    }
    Node* cur = list.head;
    int idx = 1;
    while (cur != nullptr) {
        std::cout << "  " << idx << ". " << cur->key << "\n";
        cur = cur->next;
        ++idx;
    }
}

// 3. Удаление первого элемента с заданным ключом
bool deleteByKey(List& list, const char* key) {
    Node* cur = list.head;
    while (cur != nullptr) {
        if (std::strcmp(cur->key, key) == 0) {
            if (cur->prev != nullptr) {
                cur->prev->next = cur->next;
            } else {
                list.head = cur->next;
            }
            if (cur->next != nullptr) {
                cur->next->prev = cur->prev;
            } else {
                list.tail = cur->prev;
            }
            delete[] cur->key;
            delete cur;
            return true;
        }
        cur = cur->next;
    }
    return false;
}

// 2. Добавление по K элементов в начало и в конец списка
void addKToStartAndEnd(List& list, int k) {
    char buf[MAX_STR];
    std::cout << "Введите " << k << " элементов для добавления в начало списка:\n";
    for (int i = 0; i < k; ++i) {
        std::cout << "В начало (" << (i + 1) << "): ";
        std::cin.getline(buf, MAX_STR);
        pushFront(list, buf);
    }
    std::cout << "Введите " << k << " элементов для добавления в конец списка:\n";
    for (int i = 0; i < k; ++i) {
        std::cout << "В конец (" << (i + 1) << "): ";
        std::cin.getline(buf, MAX_STR);
        pushBack(list, buf);
    }
}

// 5. Запись списка в файл
bool saveToFile(const List& list, const char* filename) {
    FILE* f = std::fopen(filename, "w");
    if (!f) {
        std::perror("Ошибка открытия файла для записи");
        return false;
    }
    Node* cur = list.head;
    while (cur != nullptr) {
        std::fputs(cur->key, f);
        std::fputs("\n", f);
        cur = cur->next;
    }
    std::fclose(f);
    return true;
}

// 6. Уничтожение списка с освобождением всей динамической памяти
void destroyList(List& list) {
    Node* cur = list.head;
    while (cur != nullptr) {
        Node* next = cur->next;
        delete[] cur->key;
        delete cur;
        cur = next;
    }
    list.head = nullptr;
    list.tail = nullptr;
}

// 7. Восстановление списка из файла
bool loadFromFile(List& list, const char* filename) {
    destroyList(list);
    FILE* f = std::fopen(filename, "r");
    if (!f) {
        std::perror("Ошибка открытия файла для чтения");
        return false;
    }
    char buf[MAX_STR];
    while (std::fgets(buf, MAX_STR, f) != nullptr) {
        std::size_t len = std::strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[--len] = '\0';
        }
        pushBack(list, buf);
    }
    std::fclose(f);
    return true;
}

int main() {
    const char* filename = "list11.txt";
    List list;

    int n;
    std::cout << "Введите начальное количество элементов списка: ";
    std::cin >> n;
    std::cin.ignore(1000, '\n');

    if (n < 1) {
        std::cout << "Ошибка: количество элементов должно быть положительным.\n";
        return 1;
    }

    createList(list, n);
    std::cout << "\nИсходный список:\n";
    printList(list);

    char delKey[MAX_STR];
    std::cout << "\nВведите ключ (строку) для удаления: ";
    std::cin.getline(delKey, MAX_STR);
    if (deleteByKey(list, delKey)) {
        std::cout << "Список после удаления элемента \"" << delKey << "\":\n";
    } else {
        std::cout << "Элемент \"" << delKey << "\" не найден.\n";
    }
    printList(list);

    int k;
    std::cout << "\nВведите K (количество элементов для добавления в начало и в конец): ";
    std::cin >> k;
    std::cin.ignore(1000, '\n');
    if (k > 0) {
        addKToStartAndEnd(list, k);
    }
    std::cout << "\nСписок после добавления по " << k << " элементов в начало и в конец:\n";
    printList(list);

    if (saveToFile(list, filename)) {
        std::cout << "\nСписок записан в файл " << filename << ".\n";
    }

    destroyList(list);
    std::cout << "После уничтожения списка: ";
    printList(list);

    if (loadFromFile(list, filename)) {
        std::cout << "\nСписок после восстановления из файла:\n";
        printList(list);
    }

    destroyList(list);
    return 0;
}
