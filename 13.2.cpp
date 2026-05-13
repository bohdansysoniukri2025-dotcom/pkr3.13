#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <vector>

using namespace std;

struct Employee {
    string fullName;
    string position;
    int yearHired;
    double salary;
};

enum Status { EMPTY, OCCUPIED, DELETED };

struct HashNode {
    Employee* emp;
    Status status;
    HashNode() : emp(nullptr), status(EMPTY) {}
};

const int TABLE_SIZE = 101; 


int hashFunction(const string& key) {
    long long sum = 0;
    for (char c : key) {
        sum += (unsigned char)c;
    }
    return sum % TABLE_SIZE;
}

bool insertClosedHash(HashNode* table, Employee* newEmp) {
    int index = hashFunction(newEmp->fullName);
    int startIndex = index;

    while (table[index].status == OCCUPIED && table[index].emp->fullName != newEmp->fullName) {
        index = (index + 1) % TABLE_SIZE;
        if (index == startIndex) return false; 
    }

    if (table[index].status == OCCUPIED) {
        delete table[index].emp; 
    }
    table[index].emp = newEmp;
    table[index].status = OCCUPIED;
    return true;
}

Employee* searchClosedHash(HashNode* table, const string& key) {
    int index = hashFunction(key);
    int startIndex = index;

    while (table[index].status != EMPTY) {
        if (table[index].status == OCCUPIED && table[index].emp->fullName == key) {
            return table[index].emp;
        }
        index = (index + 1) % TABLE_SIZE;
        if (index == startIndex) break;
    }
    return nullptr;
}

bool removeClosedHash(HashNode* table, const string& key) {
    int index = hashFunction(key);
    int startIndex = index;

    while (table[index].status != EMPTY) {
        if (table[index].status == OCCUPIED && table[index].emp->fullName == key) {
            delete table[index].emp;
            table[index].emp = nullptr;
            table[index].status = DELETED; 
            return true;
        }
        index = (index + 1) % TABLE_SIZE;
        if (index == startIndex) break;
    }
    return false;
}

void printAllClosedHash(HashNode* table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].status == OCCUPIED) {
            cout << "[" << i << "] Прізвище: " << table[i].emp->fullName 
                 << " | Оклад: " << table[i].emp->salary << endl;
        }
    }
}

void saveToFile(HashNode* table, const string& filename) {
    ofstream outFile(filename);
    if (!outFile) return;
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].status == OCCUPIED) {
            outFile << table[i].emp->fullName << "\n" << table[i].emp->position << "\n"
                    << table[i].emp->yearHired << "\n" << table[i].emp->salary << "\n";
        }
    }
    outFile.close();
}

void loadFromFile(HashNode* table, const string& filename) {
    ifstream inFile(filename);
    if (!inFile) return;
    string name, pos; int year; double sal;
    while (getline(inFile, name)) {
        getline(inFile, pos); inFile >> year; inFile >> sal;
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        insertClosedHash(table, new Employee{name, pos, year, sal});
    }
    inFile.close();
}

void runMenu(HashNode* table) {
    int choice;
    do {
        cout << "\n--- МЕНЮ (Закрита Хеш-таблиця) ---\n1. Додати\n2. Знайти\n3. Видалити\n4. Вивести\n5. Зберегти\n6. Завантажити\n0. Вихід\nВибір: ";
        cin >> choice; cin.ignore();

        if (choice == 1) {
            Employee* emp = new Employee();
            cout << "Прізвище: "; getline(cin, emp->fullName);
            cout << "Посада: "; getline(cin, emp->position);
            cout << "Рік: "; cin >> emp->yearHired;
            cout << "Оклад: "; cin >> emp->salary; cin.ignore();
            insertClosedHash(table, emp);
        } else if (choice == 2) {
            string name; cout << "Введіть прізвище: "; getline(cin, name);
            Employee* emp = searchClosedHash(table, name);
            if (emp) cout << "Знайдено: " << emp->position << endl; else cout << "Не знайдено!\n";
        } else if (choice == 3) {
            string name; cout << "Введіть прізвище: "; getline(cin, name);
            removeClosedHash(table, name);
        } else if (choice == 4) { printAllClosedHash(table); }
        else if (choice == 5) {
            string file; cout << "Файл: "; getline(cin, file); saveToFile(table, file);
        } else if (choice == 6) {
            string file; cout << "Файл: "; getline(cin, file); loadFromFile(table, file);
        }
    } while (choice != 0);
}

int main() {
    system("chcp 65001 > nul");
    HashNode* table = new HashNode[TABLE_SIZE]; 
    runMenu(table);
    delete[] table;
    return 0;
}