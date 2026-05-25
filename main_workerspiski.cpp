#define _CRT_SECURE_NO_WARNINGS
#include "workerspiski.h"
#include "MyList.h"
#include <iostream>
#include <cstdio>
#include <windows.h>

using namespace std;

void setupConsoleEncoding() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "russian");
}

void loadWorkersFromFile(const char* filename, MyList<worker>& list) {
    FILE* file = fopen("workerspiski.txt", "r");
    if (!file) {
        cerr << "Ошибка открытия файла " << filename << endl;
        return;
    }
    char name[50], role[50];
    int ics;
    while (fscanf(file, "%s %s %d", name, role, &ics) == 3) {
        list.addEnd(worker(name, role, ics));
    }
    fclose(file);
}

int main() {
    setupConsoleEncoding();
    MyList<worker> workerList;

    cout << "чтение из файла" << endl;
    loadWorkersFromFile("worker.txt", workerList);
    workerList.print();

    cout << "\n1. проверка списка на пустоту" << endl;
    cout << (workerList.isEmpty() ? "пуст" : "не пуст") << endl;

    cout << "\n2. добавление нового элемента в начало" << endl;
    workerList.addBegin(worker("Petrov_A.A", "Manager", 2020));
    workerList.print();

    cout << "\n3. добавление нового элемента в конец" << endl;
    workerList.addEnd(worker("Sidorov_V.V", "Analyst", 2015));
    workerList.print();

    cout << "\n4. поиск в списке элемента заданного своим значением" << endl;
    if (workerList.search(worker("Ivanov_D.I", "", 0)))
        cout << "найден" << endl;
    else
        cout << "не найден" << endl;

    cout << "\n5. удаление элемента заданного своим значением" << endl;
    workerList.deleteNode(worker("Ivanov_D.I", "", 0));
    workerList.print();

    cout << "\n6. добавление нового элемента в упорядоченный по возрастанию список" << endl;
    MyList<worker> orderedList;
    for (auto* cur = workerList.head; cur != nullptr; cur = cur->next) {
        orderedList.addInOrder(cur->info);
    }
    orderedList.addInOrder(worker("New_Emp", "Role", 2000));
    orderedList.print();

    cout << "\n7. печать списка" << endl;
    orderedList.print();

    return 0;
}