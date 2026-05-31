#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>

using namespace std;

/**
 * @brief Структура для хранения данных налогоплательщика.
 *
 * В структуре хранятся ФИО, ИНН, адрес регистрации
 * и сумма уплаченного налога за текущий год.
 */
struct TaxPayer {
    string fullName;
    string inn;
    string address;
    double taxAmount;
};

/**
 * @brief Преобразует целое число в строку.
 *
 * Функция используется вместо to_string, чтобы код запускался
 * даже при старых настройках компилятора.
 *
 * @param value Целое число.
 * @return Строковое представление числа.
 */
string intToString(int value) {
    stringstream ss;
    ss << value;
    return ss.str();
}

/**
 * @brief Сравнивает двух налогоплательщиков по возрастанию.
 *
 * Сначала сравниваются ФИО. Если ФИО совпадают,
 * сравнение выполняется по ИНН.
 *
 * @param a Первый налогоплательщик.
 * @param b Второй налогоплательщик.
 * @return true, если a должен стоять раньше b.
 */
bool operator<(const TaxPayer& a, const TaxPayer& b) {
    if (a.fullName < b.fullName) {
        return true;
    }

    if (a.fullName > b.fullName) {
        return false;
    }

    return a.inn < b.inn;
}

/**
 * @brief Сравнивает двух налогоплательщиков по убыванию.
 *
 * @param a Первый налогоплательщик.
 * @param b Второй налогоплательщик.
 * @return true, если a должен стоять позже b.
 */
bool operator>(const TaxPayer& a, const TaxPayer& b) {
    return b < a;
}

/**
 * @brief Проверяет, что первый налогоплательщик не больше второго.
 *
 * @param a Первый налогоплательщик.
 * @param b Второй налогоплательщик.
 * @return true, если a меньше или равен b.
 */
bool operator<=(const TaxPayer& a, const TaxPayer& b) {
    return !(a > b);
}

/**
 * @brief Проверяет, что первый налогоплательщик не меньше второго.
 *
 * @param a Первый налогоплательщик.
 * @param b Второй налогоплательщик.
 * @return true, если a больше или равен b.
 */
bool operator>=(const TaxPayer& a, const TaxPayer& b) {
    return !(a < b);
}

/**
 * @brief Считывает массив налогоплательщиков из файла.
 *
 * Каждая запись в файле занимает 4 строки:
 * ФИО, ИНН, адрес регистрации, сумма налога.
 *
 * @param filename Имя входного файла.
 * @param size Количество записей в файле.
 * @return Динамический массив налогоплательщиков.
 */
TaxPayer* readFromFile(string filename, int size) {
    ifstream fin(filename.c_str());

    if (!fin.is_open()) {
        cout << "File opening error: " << filename << endl;
        return NULL;
    }

    TaxPayer* data = new TaxPayer[size];

    for (int i = 0; i < size; i++) {
        getline(fin, data[i].fullName);
        getline(fin, data[i].inn);
        getline(fin, data[i].address);
        fin >> data[i].taxAmount;
        fin.ignore();
    }

    fin.close();

    return data;
}

/**
 * @brief Записывает массив налогоплательщиков в файл.
 *
 * Каждая запись записывается в том же формате:
 * ФИО, ИНН, адрес регистрации, сумма налога.
 *
 * @param filename Имя выходного файла.
 * @param data Массив налогоплательщиков.
 * @param size Размер массива.
 */
void writeToFile(string filename, TaxPayer* data, int size) {
    ofstream fout(filename.c_str());

    if (!fout.is_open()) {
        cout << "File opening error: " << filename << endl;
        return;
    }

    for (int i = 0; i < size; i++) {
        fout << data[i].fullName << endl;
        fout << data[i].inn << endl;
        fout << data[i].address << endl;
        fout << fixed << setprecision(2) << data[i].taxAmount << endl;
    }

    fout.close();
}

/**
 * @brief Копирует один массив в другой.
 *
 * Это нужно, чтобы каждая сортировка работала
 * с одинаковыми исходными данными.
 *
 * @param source Исходный массив.
 * @param destination Массив, в который выполняется копирование.
 * @param size Размер массивов.
 */
void copyArray(TaxPayer* source, TaxPayer* destination, int size) {
    for (int i = 0; i < size; i++) {
        destination[i] = source[i];
    }
}

/**
 * @brief Выполняет сортировку выбором.
 *
 * На каждом шаге находится минимальный элемент
 * в неотсортированной части массива и меняется местами
 * с текущим элементом.
 *
 * @param data Массив налогоплательщиков.
 * @param size Размер массива.
 */
void selectionSort(TaxPayer* data, int size) {
    int i, j, minIndex;
    TaxPayer temp;

    for (i = 0; i < size - 1; i++) {
        minIndex = i;

        for (j = i + 1; j < size; j++) {
            if (data[j] < data[minIndex]) {
                minIndex = j;
            }
        }

        temp = data[i];
        data[i] = data[minIndex];
        data[minIndex] = temp;
    }
}

/**
 * @brief Выполняет сортировку пузырьком.
 *
 * На каждом проходе соседние элементы сравниваются.
 * Если они стоят в неправильном порядке, они меняются местами.
 *
 * @param data Массив налогоплательщиков.
 * @param size Размер массива.
 */
void bubbleSort(TaxPayer* data, int size) {
    int i, j;
    TaxPayer temp;

    for (i = 0; i < size; i++) {
        for (j = size - 1; j > i; j--) {
            if (data[j - 1] > data[j]) {
                temp = data[j - 1];
                data[j - 1] = data[j];
                data[j] = temp;
            }
        }
    }
}

/**
 * @brief Выполняет сортировку простыми вставками.
 *
 * Очередной элемент вставляется в правильное место
 * уже отсортированной части массива.
 *
 * @param data Массив налогоплательщиков.
 * @param size Размер массива.
 */
void insertionSort(TaxPayer* data, int size) {
    int i, j;
    TaxPayer x;

    for (i = 1; i < size; i++) {
        x = data[i];

        for (j = i - 1; j >= 0 && data[j] > x; j--) {
            data[j + 1] = data[j];
        }

        data[j + 1] = x;
    }
}

/**
 * @brief Сортирует копию массива и измеряет время сортировки.
 *
 * @param originalData Исходный массив.
 * @param size Размер массива.
 * @param sortType Номер сортировки: 1 — выбором, 2 — пузырьком, 3 — вставками.
 * @param outputFilename Имя файла для записи отсортированного массива.
 * @return Время сортировки в секундах.
 */
double sortAndMeasureTime(TaxPayer* originalData, int size, int sortType, string outputFilename) {
    TaxPayer* data = new TaxPayer[size];

    copyArray(originalData, data, size);

    clock_t start = clock();

    if (sortType == 1) {
        selectionSort(data, size);
    }

    if (sortType == 2) {
        bubbleSort(data, size);
    }

    if (sortType == 3) {
        insertionSort(data, size);
    }

    clock_t finish = clock();

    writeToFile(outputFilename, data, size);

    delete[] data;

    return (double)(finish - start) / CLOCKS_PER_SEC;
}

/**
 * @brief Главная функция программы.
 *
 * Программа считывает наборы данных из файлов,
 * сортирует их тремя алгоритмами и записывает время работы
 * в файл results.csv.
 *
 * @return Код завершения программы.
 */
int main() {
    int sizes[12] = {
        100, 500, 1000, 2000, 5000, 10000,
        20000, 30000, 50000, 70000, 90000, 100000
    };

    ofstream results("results.csv");

    if (!results.is_open()) {
        cout << "File opening error: results.csv" << endl;
        return 1;
    }

    results << "size;selection_sort;bubble_sort;insertion_sort" << endl;

    for (int i = 0; i < 12; i++) {
        int size = sizes[i];
        string inputFilename = intToString(size) + ".txt";

        TaxPayer* originalData = readFromFile(inputFilename, size);

        if (originalData == NULL) {
            results.close();
            return 1;
        }

        cout << "Input file: " << inputFilename << endl;
        cout << "Number of records: " << size << endl;

        double selectionTime = sortAndMeasureTime(
            originalData,
            size,
            1,
            "selection_" + intToString(size) + ".txt"
        );

        double bubbleTime = sortAndMeasureTime(
            originalData,
            size,
            2,
            "bubble_" + intToString(size) + ".txt"
        );

        double insertionTime = sortAndMeasureTime(
            originalData,
            size,
            3,
            "insertion_" + intToString(size) + ".txt"
        );

        results << size << ";"
                << fixed << setprecision(6) << selectionTime << ";"
                << fixed << setprecision(6) << bubbleTime << ";"
                << fixed << setprecision(6) << insertionTime << endl;

        cout << "Selection sort time: " << fixed << setprecision(6) << selectionTime << " seconds" << endl;
        cout << "Bubble sort time: " << fixed << setprecision(6) << bubbleTime << " seconds" << endl;
        cout << "Insertion sort time: " << fixed << setprecision(6) << insertionTime << " seconds" << endl;
        cout << endl;

        delete[] originalData;
    }

    results.close();

    cout << "Done. Results are saved to results.csv" << endl;

    return 0;
}