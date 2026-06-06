#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include <fstream>
#include <string>
#include <format>
#include "MilitaryManagement.h"
#include "ContractService.h"
#include "Awarded.h"

using namespace std;

using DB = vector<shared_ptr<Soldier>>;

void printSeparator() {
    cout << "----------------------------------------\n";
}

void printAll(const DB& db) {
    if (db.empty()) { cout << "No records found.\n"; return; }
    for (int i = 0; i < (int)db.size(); i++) {
        printSeparator();
        cout << format("[{}] Type: {}\n", i + 1, db[i]->getType());
        db[i]->print();
    }
    printSeparator();
    cout << format("Total records: {} | Total objects alive: {}\n", db.size(), Soldier::getTotalCount());
}

void addRecord(DB& db) {
    cout << "Select type:\n1. Management\n2. Contract Service\n3. Awarded\n> ";
    int choice; cin >> choice; cin.ignore();
    try {
        if (choice == 1) {
            auto obj = make_shared<MilitaryManagement>();
            obj->inputData();
            db.push_back(obj);
        }
        else if (choice == 2) {
            auto obj = make_shared<ContractService>();
            obj->inputData();
            db.push_back(obj);
        }
        else if (choice == 3) {
            auto obj = make_shared<Awarded>();
            obj->inputData();
            db.push_back(obj);
        }
        else {
            cout << "Invalid choice.\n";
            return;
        }
        cout << "Record added successfully.\n";
    }
    catch (const exception& e) {
        cout << format("Error: {}\n", e.what());
    }
}

void deleteRecord(DB& db) {
    if (db.empty()) { cout << "No records.\n"; return; }
    printAll(db);
    cout << "Enter record number to delete: ";
    int idx; cin >> idx; cin.ignore();
    if (idx < 1 || idx >(int)db.size()) { cout << "Invalid index.\n"; return; }
    db.erase(db.begin() + idx - 1);
    cout << "Record deleted.\n";
}

void editRecord(DB& db) {
    if (db.empty()) { cout << "No records.\n"; return; }
    printAll(db);
    cout << "Enter record number to edit: ";
    int idx; cin >> idx; cin.ignore();
    if (idx < 1 || idx >(int)db.size()) { cout << "Invalid index.\n"; return; }
    try {
        db[idx - 1]->inputData();
        cout << "Record updated.\n";
    }
    catch (const exception& e) {
        cout << format("Error: {}\n", e.what());
    }
}

void searchRecords(const DB& db) {
    if (db.empty()) { cout << "No records.\n"; return; }
    cout << "Search by:\n1. Last name\n2. Rank\n3. Unit\n4. Type\n> ";
    int choice; cin >> choice; cin.ignore();
    string query;
    cout << "Enter search query: "; getline(cin, query);

    bool found = false;
    for (int i = 0; i < (int)db.size(); i++) {
        bool match = false;
        if (choice == 1) match = db[i]->getLastName() == query;
        else if (choice == 2) match = db[i]->getRank() == query;
        else if (choice == 3) match = db[i]->getUnit() == query;
        else if (choice == 4) match = db[i]->getType() == query;
        if (match) {
            printSeparator();
            cout << format("[{}] Type: {}\n", i + 1, db[i]->getType());
            db[i]->print();
            found = true;
        }
    }
    if (!found) cout << "No matching records found.\n";
}

void sortRecords(DB& db) {
    cout << "Sort by:\n1. Last name\n2. Service date\n3. Type\n> ";
    int choice; cin >> choice; cin.ignore();
    if (choice == 1) {
        sort(db.begin(), db.end(), [](const shared_ptr<Soldier>& a, const shared_ptr<Soldier>& b) {
            return a->getLastName() < b->getLastName();
            });
    }
    else if (choice == 2) {
        sort(db.begin(), db.end(), [](const shared_ptr<Soldier>& a, const shared_ptr<Soldier>& b) {
            return a->getServiceDate() < b->getServiceDate();
            });
    }
    else if (choice == 3) {
        sort(db.begin(), db.end(), [](const shared_ptr<Soldier>& a, const shared_ptr<Soldier>& b) {
            return a->getType() < b->getType();
            });
    }
    else {
        cout << "Invalid choice.\n"; return;
    }
    cout << "Sorted.\n";
}

void saveToFile(const DB& db) {
    string filename;
    cout << "Enter filename: "; 
    getline(cin, filename);
    ofstream file(filename);
    if (!file.is_open()) { cout << "Cannot open file.\n"; return; }
    for (const auto& s : db)
        file << s->toFileLine() << "\n";
    file.close();
    cout << format("Saved {} records to {}\n", db.size(), filename);
}

void loadFromFile(DB& db) {
    string filename;
    cout << "Enter filename: "; 
    getline(cin, filename);
    ifstream file(filename);
    if (!file.is_open()) { cout << "Cannot open file.\n"; return; }
    int count = 0;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        try {
            string type = line.substr(0, line.find('|'));
            string data = line.substr(line.find('|') + 1);
            if (type == "Management") {
                db.push_back(make_shared<MilitaryManagement>(MilitaryManagement::fromFileLine(data)));
            }
            else if (type == "Contract") {
                db.push_back(make_shared<ContractService>(ContractService::fromFileLine(data)));
            }
            else if (type == "Awarded") {
                db.push_back(make_shared<Awarded>(Awarded::fromFileLine(data)));
            }
            count++;
        }
        catch (const exception& e) {
            cout << format("Skipped invalid line: {}\n", e.what());
        }
    }
    file.close();
    cout << format("Loaded {} records from {}\n", count, filename);
}

void printMenu() {
    cout << "\n========= MILITARY DATABASE =========\n";
    cout << "1. Show all records\n";
    cout << "2. Add record\n";
    cout << "3. Delete record\n";
    cout << "4. Edit record\n";
    cout << "5. Search\n";
    cout << "6. Sort\n";
    cout << "7. Save to file\n";
    cout << "8. Load from file\n";
    cout << "0. Exit\n";
    cout << "=====================================\n> ";
}

int main() {
    DB db;
    int choice;
    do {
        printMenu();
        cin >> choice; cin.ignore();
        switch (choice) {
        case 1: printAll(db);   break;
        case 2: addRecord(db);    break;
        case 3: deleteRecord(db); break;
        case 4: editRecord(db); break;
        case 5: searchRecords(db); break;
        case 6: sortRecords(db); break;
        case 7: saveToFile(db); break;
        case 8: loadFromFile(db); break;
        case 0: cout << "Goodbye!\n"; break;
        default: cout << "Invalid option.\n";
        }
    } while (choice != 0);
    return 0;
}