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

struct HashNode {
    Employee* emp;
    HashNode* next;
    HashNode(Employee* e) : emp(e), next(nullptr) {}
};

const int TABLE_SIZE = 101;

int hashFunction(const string& key) {
    long long sum = 0;
    for (char c : key) { sum += (unsigned char)c; }
    return sum % TABLE_SIZE;
}

void insertOpenHash(HashNode** table, Employee* newEmp) {
    int index = hashFunction(newEmp->fullName);
    HashNode* newNode = new HashNode(newEmp);
    
    if (table[index] == nullptr) {
        table[index] = newNode;
    } else {
        newNode->next = table[index];
        table[index] = newNode;
    }
}

Employee* searchOpenHash(HashNode** table, const string& key) {
    int index = hashFunction(key);
    HashNode* curr = table[index];
    while (curr != nullptr) {
        if (curr->emp->fullName == key) return curr->emp;
        curr = curr->next;
    }
    return nullptr;
}

bool removeOpenHash(HashNode** table, const string& key) {
    int index = hashFunction(key);
    HashNode* curr = table[index];
    HashNode* prev = nullptr;

    while (curr != nullptr) {
        if (curr->emp->fullName == key) {
            if (prev == nullptr) {
                table[index] = curr->next; 
            } else {
                prev->next = curr->next; 
            }
            delete curr->emp;
            delete curr;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

void printAllOpenHash(HashNode** table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* curr = table[i];
        while (curr != nullptr) {
            cout << "[" << i << "] Прізвище: " << curr->emp->fullName 
                 << " | Оклад: " << curr->emp->salary << endl;
            curr = curr->next;
        }
    }
}


void saveToFile(HashNode** table, const string& filename) {
    ofstream outFile(filename);
    if (!outFile) return;
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* curr = table[i];
        while (curr != nullptr) {
            outFile << curr->emp->fullName << "\n" << curr->emp->position << "\n"
                    << curr->emp->yearHired << "\n" << curr->emp->salary << "\n";
            curr = curr->next;
        }
    }
    outFile.close();
}

void loadFromFile(HashNode** table, const string& filename) {
    ifstream inFile(filename);
    if (!inFile) return;
    string name, pos; int year; double sal;
    while (getline(inFile, name)) {
        getline(inFile, pos); inFile >> year; inFile >> sal;
        inFile.ignore(numeric_limits<streamsize>::max(), '\n');
        insertOpenHash(table, new Employee{name, pos, year, sal});
    }
    inFile.close();
}

void runMenu(HashNode** table) {
    int choice;
    do {
        cout << "\n--- МЕНЮ (Відкрита Хеш-таблиця) ---\n1. Додати\n2. Знайти\n3. Видалити\n4. Вивести\n5. Зберегти\n6. Завантажити\n0. Вихід\nВибір: ";
        cin >> choice; cin.ignore();

        if (choice == 1) {
            Employee* emp = new Employee();
            cout << "Прізвище: "; getline(cin, emp->fullName);
            cout << "Посада: "; getline(cin, emp->position);
            cout << "Рік: "; cin >> emp->yearHired;
            cout << "Оклад: "; cin >> emp->salary; cin.ignore();
            insertOpenHash(table, emp);
        } else if (choice == 2) {
            string name; cout << "Введіть прізвище: "; getline(cin, name);
            Employee* emp = searchOpenHash(table, name);
            if (emp) cout << "Знайдено: " << emp->position << endl; else cout << "Не знайдено!\n";
        } else if (choice == 3) {
            string name; cout << "Введіть прізвище: "; getline(cin, name);
            removeOpenHash(table, name);
        } else if (choice == 4) { printAllOpenHash(table); }
        else if (choice == 5) {
            string file; cout << "Файл: "; getline(cin, file); saveToFile(table, file);
        } else if (choice == 6) {
            string file; cout << "Файл: "; getline(cin, file); loadFromFile(table, file);
        }
    } while (choice != 0);
}

int main() {
    system("chcp 65001 > nul");

    HashNode** table = new HashNode*[TABLE_SIZE];
    for (int i = 0; i < TABLE_SIZE; i++) table[i] = nullptr;
    
    runMenu(table);

    return 0;
}