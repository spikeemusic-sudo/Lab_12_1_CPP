// ==================== ГОЛОВНИЙ МОДУЛЬ: main.cpp ====================
#include <iostream>
#include "FileProcessor.h"

using namespace std;

int main()
{
    char fname[100]; // ім'я початкового бінарного файлу
    char gname[100]; // ім'я результуючого бінарного файлу

    cout << "Vvedit imya vkhidnoho binarnoho faylu (napryklad, f.dat): ";
    cin.getline(fname, sizeof(fname));

    cout << "Vvedit imya rezultuyuchoho binarnoho faylu (napryklad, g.dat): ";
    cin.getline(gname, sizeof(gname));

    // 1. Формуємо початковий бінарний файл дійсних чисел
    CreateBIN(fname);

    // 2. Виводимо вміст сформованого файлу на екран
    PrintBIN(fname);

    // 3. Переписуємо у результуючий файл компоненти, які не можуть бути значеннями sqrt(x)
    int count = ProcessBIN(fname, gname);
    if (count < 0)
    {
        cerr << "Pomylka pid chas opratsyuvannya binarnoho faylu!" << endl;
        return 1;
    }

    cout << "Kilkist perepysanykh komponent (x < 0): " << count << endl << endl;

    // 4. Виводимо на екран вміст результуючого файлу
    PrintBIN(gname);

    return 0;
}
