#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

char normalizeRussianChar(char c) {
    if (c >= 'а' && c <= 'я') return c - 'а' + 'А';
    else if (c == 'ё') return 'Е';
    else if (c == 'Ё') return 'Е';
    else if (c == 'й') return 'И';
    else if (c == 'Й') return 'И';
    return c;
}

char normalizeEnglishChar(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a' + 'A';
    return c;
}

bool isRussianLetter(char c) {
    return (c >= 'А' && c <= 'Я') || (c >= 'а' && c <= 'я') || c == 'ё' || c == 'Ё';
}

bool isEnglishLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

void createVigenereTable(char** table, const string& alphabet) {
    int n = alphabet.length();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            table[i][j] = alphabet[(i + j) % n];
        }
    }
}

void printVigenereTable(char** table, const string& alphabet, const string& language) {
    int n = alphabet.length();

    cout << "Таблица Вижинера (" << language << "):" << endl;
    cout << "   ";
    for (int i = 0; i < n; i++) {
        cout << alphabet[i] << " ";
    }
    cout << endl;

    cout << "   ";
    for (int i = 0; i < n; i++) {
        cout << "--";
    }
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << alphabet[i] << "| ";
        for (int j = 0; j < n; j++) {
            cout << table[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}
string encryptRussianVigenere(const string& text, const string& key, char** table, const string& alphabet) {
    string encrypted = "";
    string clean_text = "";

    for (char c : text) {
        char normalized = normalizeRussianChar(c);
        if (normalized >= 'А' && normalized <= 'Я') {
            clean_text += normalized;
        }
    }

    string clean_key = "";
    for (char c : key) {
        char normalized = normalizeRussianChar(c);
        if (normalized >= 'А' && normalized <= 'Я') {
            clean_key += normalized;
        }
    }

    if (clean_key.empty()) {
        cout << "Ошибка: ключ не содержит русских букв!" << endl;
        return "";
    }

    cout << "\nПроцесс шифрования (русский):" << endl;
    cout << "Очищенный текст: " << clean_text << endl;
    cout << "Ключ: " << clean_key << endl;
    cout << "Длина ключа: " << clean_key.length() << endl;
    cout << endl;

    for (int i = 0; i < clean_text.length(); i++) {
        char text_char = clean_text[i];
        char key_char = clean_key[i % clean_key.length()];

        int row = -1, col = -1;
        for (int j = 0; j < alphabet.length(); j++) {
            if (alphabet[j] == key_char) {
                row = j;
            }
            if (alphabet[j] == text_char) {
                col = j;
            }
        }

        if (row != -1 && col != -1) {
            char encrypted_char = table[row][col];
            encrypted += encrypted_char;

            cout << "Символ " << i + 1 << ": '" << text_char << "'";
            cout << " + Ключ '" << key_char << "'";
            cout << " = '" << encrypted_char << "'";
            cout << " (строка " << row << ", столбец " << col << ")" << endl;
        }
        else {
            encrypted += text_char;
            cout << "Символ " << i + 1 << ": '" << text_char << "' - не найден в алфавите, оставлен без изменений" << endl;
        }
    }

    return encrypted;
}
string encryptEnglishVigenere(const string& text, const string& key, char** table, const string& alphabet) {
    string encrypted = "";
    string clean_text = "";

    for (char c : text) {
        char normalized = normalizeEnglishChar(c);
        if (normalized >= 'A' && normalized <= 'Z') {
            clean_text += normalized;
        }
    }

    string clean_key = "";
    for (char c : key) {
        char normalized = normalizeEnglishChar(c);
        if (normalized >= 'A' && normalized <= 'Z') {
            clean_key += normalized;
        }
    }

    if (clean_key.empty()) {
        cout << "Ошибка: ключ не содержит английских букв!" << endl;
        return "";
    }

    cout << "\nПроцесс шифрования (английский):" << endl;
    cout << "Очищенный текст: " << clean_text << endl;
    cout << "Ключ: " << clean_key << endl;
    cout << "Длина ключа: " << clean_key.length() << endl;
    cout << endl;

    for (int i = 0; i < clean_text.length(); i++) {
        char text_char = clean_text[i];
        char key_char = clean_key[i % clean_key.length()];

        int row = -1, col = -1;
        for (int j = 0; j < alphabet.length(); j++) {
            if (alphabet[j] == key_char) {
                row = j;
            }
            if (alphabet[j] == text_char) {
                col = j;
            }
        }

        if (row != -1 && col != -1) {
            char encrypted_char = table[row][col];
            encrypted += encrypted_char;

            cout << "Символ " << i + 1 << ": '" << text_char << "'";
            cout << " + Ключ '" << key_char << "'";
            cout << " = '" << encrypted_char << "'";
            cout << " (строка " << row << ", столбец " << col << ")" << endl;
        }
        else {
            encrypted += text_char;
            cout << "Символ " << i + 1 << ": '" << text_char << "' - не найден в алфавите, оставлен без изменений" << endl;
        }
    }

    return encrypted;
}

string detectLanguage(const string& text) {
    int russianCount = 0;
    int englishCount = 0;

    for (char c : text) {
        if (isRussianLetter(c)) {
            russianCount++;
        }
        else if (isEnglishLetter(c)) {
            englishCount++;
        }
    }

    if (russianCount > englishCount) return "russian";
    if (englishCount > russianCount) return "english";
    return "unknown";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const string russianAlphabet = "АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЬЫЪЭЮЯ";
    const string englishAlphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    int n_ru = russianAlphabet.length();
    int n_en = englishAlphabet.length();

    char** russianTable = new char* [n_ru];
    for (int i = 0; i < n_ru; i++) {
        russianTable[i] = new char[n_ru];
    }
    createVigenereTable(russianTable, russianAlphabet);

    char** englishTable = new char* [n_en];
    for (int i = 0; i < n_en; i++) {
        englishTable[i] = new char[n_en];
    }
    createVigenereTable(englishTable, englishAlphabet);

    while (true) {
        cout << "=== Шифр Вижинера ===" << endl;
        cout << "1. Зашифровать текст" << endl;
        cout << "2. Показать таблицу Вижинера (русский)" << endl;
        cout << "3. Показать таблицу Вижинера (английский)" << endl;
        cout << "4. Выход" << endl;
        cout << "Выберите действие: ";

        string choice;
        getline(cin, choice);

        if (choice == "1") {
            string text, key;

            cout << "Введите текст для шифрования: ";
            getline(cin, text);

            if (text == "-1") break;

            cout << "Введите ключевое слово: ";
            getline(cin, key);

            if (key.empty()) {
                cout << "Ошибка: ключ не может быть пустым!" << endl;
                continue;
            }

            string language = detectLanguage(text);
            string encrypted;

            cout << "\n" << string(50, '=') << endl;

            if (language == "russian") {
                cout << "Определен язык: РУССКИЙ" << endl;
                encrypted = encryptRussianVigenere(text, key, russianTable, russianAlphabet);
            }
            else if (language == "english") {
                cout << "Определен язык: АНГЛИЙСКИЙ" << endl;
                encrypted = encryptEnglishVigenere(text, key, englishTable, englishAlphabet);
            }
            else {
                cout << "Язык не определен. Пробуем русский..." << endl;
                encrypted = encryptRussianVigenere(text, key, russianTable, russianAlphabet);
                if (encrypted.empty()) {
                    cout << "Пробуем английский..." << endl;
                    encrypted = encryptEnglishVigenere(text, key, englishTable, englishAlphabet);
                }
            }

            if (!encrypted.empty()) {
                cout << "\n" << string(50, '=') << endl;
                cout << "ИТОГ ШИФРОВАНИЯ:" << endl;
                cout << "Исходный текст: " << text << endl;
                cout << "Ключ: " << key << endl;
                cout << "Зашифрованный текст: " << encrypted << endl;
            }
            cout << string(50, '=') << endl << endl;

        }
        else if (choice == "2") {
            printVigenereTable(russianTable, russianAlphabet, "русский");

        }
        else if (choice == "3") {
            printVigenereTable(englishTable, englishAlphabet, "английский");

        }
        else if (choice == "4") {
            break;
        }
        else {
            cout << "Неверный выбор! Попробуйте снова." << endl;
        }
    }
    for (int i = 0; i < n_ru; i++) {
        delete[] russianTable[i];
    }
    delete[] russianTable;

    for (int i = 0; i < n_en; i++) {
        delete[] englishTable[i];
    }
    delete[] englishTable;

    return 0;
}