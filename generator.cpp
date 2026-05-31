#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <sstream>

using namespace std;

struct TaxPayer {
    string fullName;
    string inn;
    string address;
    double taxAmount;
};

int randomInt(int left, int right) {
    return left + rand() % (right - left + 1);
}

string intToString(int value) {
    stringstream ss;
    ss << value;
    return ss.str();
}

string generateFullName() {
    string surnames[10] = {
        "Ivanov", "Petrov", "Sidorov", "Smirnov", "Kuznetsov",
        "Popov", "Vasiliev", "Novikov", "Fedorov", "Morozov"
    };

    string names[10] = {
        "Ivan", "Petr", "Alexey", "Dmitry", "Sergey",
        "Andrey", "Mikhail", "Nikita", "Oleg", "Viktor"
    };

    string patronymics[10] = {
        "Ivanovich", "Petrovich", "Alexeevich", "Dmitrievich", "Sergeevich",
        "Andreevich", "Mikhailovich", "Nikitich", "Olegovich", "Viktorovich"
    };

    return surnames[randomInt(0, 9)] + " " + names[randomInt(0, 9)] + " " + patronymics[randomInt(0, 9)];
}

string generateInn() {
    string inn = "";

    for (int i = 0; i < 12; i++) {
        inn += char('0' + randomInt(0, 9));
    }

    return inn;
}

string generateAddress() {
    string cities[10] = {
        "Moscow", "Saint Petersburg", "Kazan", "Nizhny Novgorod", "Ekaterinburg",
        "Novosibirsk", "Samara", "Rostov-on-Don", "Voronezh", "Perm"
    };

    string streets[10] = {
        "Lenina street", "Pushkina street", "Gagarina street", "Sovetskaya street", "Mira street",
        "Centralnaya street", "Molodezhnaya street", "Shkolnaya street", "Sadovaya street", "Lesnaya street"
    };

    return cities[randomInt(0, 9)] + ", " + streets[randomInt(0, 9)] + ", house " + intToString(randomInt(1, 200));
}

double generateTaxAmount() {
    double randomPart = (double)rand() / RAND_MAX;
    return 1000.0 + randomPart * (500000.0 - 1000.0);
}

void generateFile(int size) {
    string filename = intToString(size) + ".txt";

    ofstream fout(filename.c_str());

    if (!fout.is_open()) {
        cout << "File opening error: " << filename << endl;
        return;
    }

    for (int i = 0; i < size; i++) {
        TaxPayer person;

        person.fullName = generateFullName();
        person.inn = generateInn();
        person.address = generateAddress();
        person.taxAmount = generateTaxAmount();

        fout << person.fullName << endl;
        fout << person.inn << endl;
        fout << person.address << endl;
        fout << fixed << setprecision(2) << person.taxAmount << endl;
    }

    fout.close();

    cout << "Created file: " << filename << endl;
}

int main() {
    srand(time(NULL));

    int sizes[12] = {
        100, 500, 1000, 2000, 5000, 10000,
        20000, 30000, 50000, 70000, 90000, 100000
    };

    for (int i = 0; i < 12; i++) {
        generateFile(sizes[i]);
    }

    cout << "All datasets have been created." << endl;

    return 0;
}