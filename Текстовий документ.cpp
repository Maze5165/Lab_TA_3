#include <iostream>
#include <string>
#include <vector>
#include <list>

using namespace std;

// Клас для представлення студента
class Student {
public:
    string name;
    string id;
    
    Student(string n, string i) : name(n), id(i) {}
};

// Клас хеш-таблиці
class HashTable {
private:
    static const int TABLE_SIZE = 10;
    vector<list<Student>> table; 

    // Хеш-функція 
    int hashFunction(string name) {
        int hash = 0;
        for (char c : name) {
            hash += c;
        }
        return hash % TABLE_SIZE;
    }

public:
    HashTable() {
        table.resize(TABLE_SIZE);
    }

    // Додавання студента
    void addStudent(string name, string id) {
        int index = hashFunction(name);
        for (auto& student : table[index]) {
            if (student.name == name) {
                cout << "Студент вже існує!\n";
                return;
            }
        }
        table[index].push_back(Student(name, id));
        cout << "Студента додано.\n";
    }

    // Видалення студента
    void removeStudent(string name) {
        int index = hashFunction(name);
        auto& chain = table[index];
        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (it->name == name) {
                chain.erase(it);
                cout << "Студента видалено.\n";
                return;
            }
        }
        cout << "Студента не знайдено!\n";
    }

    // Пошук студента
    void findStudent(string name) {
        int index = hashFunction(name);
        for (auto& student : table[index]) {
            if (student.name == name) {
                cout << "Знайдено: " << student.name << " (ID: " << student.id << ")\n";
                return;
            }
        }
        cout << "Студента не знайдено!\n";
    }

    // Вивід всієї таблиці
    void printTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << "Індекс " << i << ":";
            for (auto& student : table[i]) {
                cout << " [" << student.name << "-" << student.id << "]";
            }
            cout << "\n";
        }
    }
};

// Головне меню
int main() {
    HashTable ht;
    int choice;
    string name, id;

    do {
        cout << "\nМеню:\n";
        cout << "1. Додати студента\n";
        cout << "2. Видалити студента\n";
        cout << "3. Знайти студента\n";
        cout << "4. Вивести таблицю\n";
        cout << "5. Вийти\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Ім'я: ";
            cin >> name;
            cout << "ID: ";
            cin >> id;
            ht.addStudent(name, id);
            break;
        case 2:
            cout << "Ім'я для видалення: ";
            cin >> name;
            ht.removeStudent(name);
            break;
        case 3:
            cout << "Ім'я для пошуку: ";
            cin >> name;
            ht.findStudent(name);
            break;
        case 4:
            ht.printTable();
            break;
        case 5:
            break;
        default:
            cout << "Невірний вибір!\n";
        }
    } while (choice != 5);

    return 0;
}