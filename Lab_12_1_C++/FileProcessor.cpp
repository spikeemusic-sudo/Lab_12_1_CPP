// ==================== МОДУЛЬ: FileProcessor.cpp ====================
#include "FileProcessor.h"
#include <iostream>
#include <fstream>

using namespace std;

// Створення бінарного файлу та запис у нього введених користувачем дійсних чисел
void CreateBIN(const char* fname)
{
    ofstream fout(fname, ios::binary); // відкриваємо бінарний файл для запису
    if (!fout.is_open())
    {
        cerr << "Pomylka: ne vdalosya stvoryty fayl \"" << fname << "\"!" << endl;
        return;
    }

    int n; // кількість дійсних чисел для запису у файл
    cout << "Vvedit kilkist diysnykh chysel: ";
    while (!(cin >> n) || n <= 0)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cerr << "Pomylka vvodu! Vvedit dodatne tsile chyslo: ";
    }

    double x; // поточне дійсне число
    for (int i = 0; i < n; i++)
    {
        cout << "x[" << i + 1 << "] = ";
        while (!(cin >> x))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cerr << "Pomylka vvodu! Vvedit diysne chyslo: ";
        }
        fout.write((char*)&x, sizeof(x)); // покомпонентний запис у бінарний файл
    }

    fout.close(); // закриваємо файл та скидаємо буфер на диск
    cout << endl;
}

// Переписування у файл gname компонент файлу fname, які не можуть бути значеннями sqrt(x)
int ProcessBIN(const char* fname, const char* gname)
{
    ifstream fin(fname, ios::binary); // відкриваємо вхідний бінарний файл для зчитування
    if (!fin.is_open())
    {
        return -1; // помилка відкриття вхідного файлу
    }

    ofstream gout(gname, ios::binary); // відкриваємо результуючий бінарний файл для запису
    if (!gout.is_open())
    {
        fin.close();
        return -1; // помилка створення результуючого файлу
    }

    double x;      // поточна зчитана компонента бінарного файлу
    int count = 0; // лічильник переписаних компонент

    // Послідовне покомпонентне зчитування дійсних чисел до досягнення кінця файлу
    while (fin.read((char*)&x, sizeof(x)))
    {
        // Область значень функції y = sqrt(x) є проміжок [0; +inf),
        // отже, її значеннями не можуть бути від'ємні дійсні числа (x < 0)
        if (x < 0.0)
        {
            gout.write((char*)&x, sizeof(x)); // запис компоненти у результуючий файл
            count++;
        }
    }

    fin.close();  // закриваємо вхідний файл
    gout.close(); // закриваємо результуючий файл
    return count;
}

// Послідовне зчитування та виведення вмісту бінарного файлу дійсних чисел на екран
void PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary); // відкриваємо бінарний файл для зчитування
    if (!fin.is_open())
    {
        cerr << "Pomylka: ne vdalosya vidkryty fayl \"" << fname << "\"!" << endl;
        return;
    }

    cout << "Vmist binarnoho faylu \"" << fname << "\":" << endl;
    cout << "----------------------------------------" << endl;

    double x;      // поточне зчитане дійсне число
    int index = 0; // порядковий номер компоненти у файлі
    while (fin.read((char*)&x, sizeof(x)))
    {
        index++;
        cout << index << ") " << x << endl;
    }

    if (index == 0)
    {
        cout << "(fayl porozhniy)" << endl;
    }

    cout << "----------------------------------------\n" << endl;
    fin.close(); // закриваємо файл
}

