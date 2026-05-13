#include <iostream>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

struct Employee {
    string fullName;
    string position;
    int yearHired;
    double salary;
};

struct TrieNode {
    TrieNode* children[256]; // Для ASCII символів
    Employee* emp;

    TrieNode() {
        emp = nullptr;
        for (int i = 0; i < 256; i++) {
            children[i] = nullptr;
        }
    }
};

// --- Підпрограми для роботи зі структурою ---

void insertTrie(TrieNode* root, Employee* newEmp) {
    TrieNode* curr = root;
    for (char c : newEmp->fullName) {
        unsigned char index = (unsigned char)c;
        if (curr->children[index] == nullptr) {
            curr->children[index] = new TrieNode();
        }
        curr = curr->children[index];
    }
    if (curr->emp != nullptr) {
        delete curr->emp; // Оновлення існуючого
    }
    curr->emp = newEmp;
}

Employee* searchTrie(TrieNode* root, const string& key) {
    TrieNode* curr = root;
    for (char c : key) {
        unsigned char index = (unsigned char)c;
        if (curr->children[index] == nullptr) {
            return nullptr; // Не знайдено
        }
        curr = curr->children[index];
    }
    return curr->emp;
}

bool removeTrie(TrieNode* root, const string& key) {
    TrieNode* curr = root;
    for (char c : key) {
        unsigned char index = (unsigned char)c;
        if (curr->children[index] == nullptr) {
            return false;
        }
        curr = curr->children[index];
    }
    if (curr->emp != nullptr) {
        delete curr->emp;
        curr->emp = nullptr; // Видаляємо дані, але вузол лишаємо для спрощення (lazy delete)
        return true;
    }
    return false;
}

void printAllTrie(TrieNode* root) {
    if (root == nullptr) return;
    if (root->emp != nullptr) {
        cout << "Прізвище: " << root->emp->fullName 
             << " | Посада: " << root->emp->position 
             << " | Рік: " << root->emp->yearHired 
             << " | Оклад: " << root->emp->salary << endl;
    }
    for (int i = 0; i < 256; i++) {
        if (root->children[i] != nullptr) {
            printAllTrie(root->children[i]);
        }
    }
}

// --- Робота з файлами ---

void saveTrieNodeToFile(TrieNode* root, ofstream& outFile) {
    if (root == nullptr) return;
    if (root->emp != nullptr) {
        outFile << root->emp->fullName << "\n"
                << root->emp->position << "\n"
                << root->emp->yearHired << "\n"
                << root->emp->salary << "\n";
    }
    for (int i = 0; i < 256; i++) {
        if (root->children[i] != nullptr) {
            saveTrieNodeToFile(root->children[i], outFile);
        }
    }
}

void saveToFile(TrieNode* root, const string& filename) {
    ofstream outFile(filename);
    if (!outFile.is_open()) {
        cout << "Помилка відкриття файлу для запису!\n";
        return;
    }
    saveTrieNodeToFile(root, outFile);
    outFile.close();
    cout << "Дані успішно збережено.\n";
}

void loadFromFile(TrieNode*& root, const string& filename) {
    ifstream inFile(filename);
    if (!inFile.is_open()) {
        cout << "Файл не знайдено!\n";
        return;
    }
    string name, pos;
    int year;
    double sal;
    while (getline(inFile, name)) {
        getline(inFile, pos);
        inFile >> year;
        inFile >> sal;
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        
        Employee* emp = new Employee{name, pos, year, sal};
        insertTrie(root, emp);
    }
    inFile.close();
    cout << "Дані успішно завантажено.\n";
}


int safeInputInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return value; }
        cout << "Помилка! Введіть число.\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void runMenu(TrieNode*& root) {
    int choice;
    do {
        cout << "\n--- МЕНЮ (Префіксне дерево) ---\n"
             << "1. Додати службовця\n"
             << "2. Знайти службовця\n"
             << "3. Видалити службовця\n"
             << "4. Вивести всіх\n"
             << "5. Зберегти у файл\n"
             << "6. Завантажити з файлу\n"
             << "0. Вихід\n"
             << "Вибір: ";
        choice = safeInputInt("");

        if (choice == 1) {
            Employee* emp = new Employee();
            cout << "Прізвище та ініціали: "; getline(cin, emp->fullName);
            cout << "Посада: "; getline(cin, emp->position);
            emp->yearHired = safeInputInt("Рік прийому: ");
            cout << "Оклад: "; cin >> emp->salary; cin.ignore();
            insertTrie(root, emp);
            cout << "Додано успішно!\n";
        } 
        else if (choice == 2) {
            string name; cout << "Введіть прізвище: "; getline(cin, name);
            Employee* emp = searchTrie(root, name);
            if (emp) cout << "Знайдено: " << emp->fullName << ", " << emp->position << ", " << emp->salary << endl;
            else cout << "Не знайдено!\n";
        }
        else if (choice == 3) {
            string name; cout << "Введіть прізвище: "; getline(cin, name);
            if (removeTrie(root, name)) cout << "Видалено успішно.\n";
            else cout << "Не знайдено.\n";
        }
        else if (choice == 4) { printAllTrie(root); }
        else if (choice == 5) {
            string file; cout << "Ім'я файлу (напр. data.txt): "; getline(cin, file);
            saveToFile(root, file);
        }
        else if (choice == 6) {
            string file; cout << "Ім'я файлу: "; getline(cin, file);
            loadFromFile(root, file);
        }
    } while (choice != 0);
}

int main() {
    system("chcp 65001 > nul");
    TrieNode* root = new TrieNode();
    runMenu(root);
    return 0;
}