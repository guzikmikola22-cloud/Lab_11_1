#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

// Функція для генерації початкового бінарного файлу з випадковими числами
void CreateFile(const char* filename, int n) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cerr << "Помилка створення файлу: " << filename << endl;
        return;
    }
    for (int i = 0; i < n; i++) {
        // Генеруємо випадкові числа від -100.0 до +100.0
        double val = (rand() % 201) - 100.0;
        fout.write((char*)&val, sizeof(val));
    }
    fout.close();
}

// Функція для виведення вмісту бінарного файлу на екран
void PrintFile(const char* filename) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття файлу: " << filename << endl;
        return;
    }
    double val;
    // Зчитуємо покомпонентно, поки не досягнемо кінця файлу
    while (fin.read((char*)&val, sizeof(val))) {
        cout << val << "  ";
    }
    cout << endl;
    fin.close();
}

// Функція обчислює середнє арифметичне. Не виводить дані, а повертає їх через параметри
void CalculateAverages(const char* filename, double& avgNeg, double& avgPos, bool& hasNeg, bool& hasPos) {
    ifstream fin(filename, ios::binary);
    if (!fin) {
        cerr << "Помилка відкриття файлу: " << filename << endl;
        return;
    }

    double val;
    double sumNeg = 0.0, sumPos = 0.0;
    int countNeg = 0, countPos = 0;

    // Скануємо файл без копіювання його в масив
    while (fin.read((char*)&val, sizeof(val))) {
        if (val < 0) {
            sumNeg += val;
            countNeg++;
        }
        else if (val > 0) {
            sumPos += val;
            countPos++;
        }
    }
    fin.close();

    // Обчислюємо середнє для від'ємних
    if (countNeg > 0) {
        avgNeg = sumNeg / countNeg;
        hasNeg = true;
    }
    else {
        hasNeg = false;
    }

    // Обчислюємо середнє для додатних
    if (countPos > 0) {
        avgPos = sumPos / countPos;
        hasPos = true;
    }
    else {
        hasPos = false;
    }
}

// Функція для запису результатів у новий бінарний файл
void WriteResults(const char* filename, double avgNeg, double avgPos, bool hasNeg, bool hasPos) {
    ofstream fout(filename, ios::binary);
    if (!fout) {
        cerr << "Помилка створення файлу: " << filename << endl;
        return;
    }

    // Записуємо середнє арифметичне від'ємних компонент
    if (hasNeg) {
        fout.write((char*)&avgNeg, sizeof(avgNeg));
    }
    // Записуємо середнє арифметичне додатних компонент
    if (hasPos) {
        fout.write((char*)&avgPos, sizeof(avgPos));
    }

    fout.close();
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    // Ініціалізація генератора випадкових чисел
    srand((unsigned)time(0));

    char inFilename[100];
    char outFilename[100];

    // Ім'я файлу має вводитися з клавіатури
    cout << "Введіть ім'я вхідного файлу (наприклад, in.dat): ";
    cin >> inFilename;
    cout << "Введіть ім'я результуючого файлу (наприклад, out.dat): ";
    cin >> outFilename;

    int count;
    cout << "Введіть кількість чисел для генерації у вхідний файл: ";
    cin >> count;

    // 1. Сформувати файл даних
    CreateFile(inFilename, count);

    cout << "\nВміст вхідного файлу:" << endl;
    PrintFile(inFilename);

    double avgNeg = 0.0, avgPos = 0.0;
    bool hasNeg = false, hasPos = false;

    // 2. Обчислити середні арифметичні (результат повертається у змінні)
    CalculateAverages(inFilename, avgNeg, avgPos, hasNeg, hasPos);

    // 3. Записати в інший файл даних результати
    WriteResults(outFilename, avgNeg, avgPos, hasNeg, hasPos);

    cout << "\nВміст результуючого файлу (середнє від'ємних, середнє додатних):" << endl;

    // 4. Вивести на екран вміст результуючого файлу
    PrintFile(outFilename);

    return 0;
}