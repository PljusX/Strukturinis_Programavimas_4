#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include <windows.h> // KAD MATYTUMĖM LT SIMBOLIUS - AČIŪ AINARAI
using namespace std;

struct menuItemType {
    string menuItem;     // patiekalo pavadinimas
    double menuPrice;    // patiekalo kaina
};

vector<menuItemType> menuList;   // VISAS meniu
int kiekiai[100] = {0};          // kioekis porciju kiekvieno patiekalio

void getData();
void showMenu();
int ivestiSkaiciu(string tekstas, int nuo, int iki);
void printCheck();

int main()
{
  SetConsoleOutputCP(CP_UTF8); // cia irgi lt simboliai
  SetConsoleCP(CP_UTF8); /// lt simboliai 2
    getData();
    showMenu();

    int n = menuList.size();
    while (true) {
        int nr = ivestiSkaiciu("Patiekalo numeris (0 - baigti): ", 0, n);
        if (nr == 0) break;
        kiekiai[nr - 1] += ivestiSkaiciu("Porcijų skaičius: ", 1, 100);
    }

    printCheck();
    return 0;
}

void getData()
{
    ifstream in("menu.txt");
    string eil;
    getline(in, eil);   // pirma eilute - antraste, ja praleidziam

    while (getline(in, eil)) {
        int poz = eil.rfind(',');   // kaina eina po paskutinio kablelio
        if (poz < 0) continue;      // tuscia eilute

        menuItemType p;
        p.menuItem = eil.substr(0, poz);
        p.menuPrice = stod(eil.substr(poz + 1));
        menuList.push_back(p);
    }
    in.close();
}

void showMenu()
{
    cout << "PUSRYČIŲ MENIU" << endl;
    cout << fixed << setprecision(2);
    for (int i = 0; i < menuList.size(); i++)
        cout << setw(2) << i + 1 << ". " << left << setw(38) << menuList[i].menuItem << right
             << menuList[i].menuPrice << "€" << endl;

    cout << "Įveskite patiekalo numerį, tada porcijų skaičių." << endl;
    cout << "Norėdami baigti užsakymą, įveskite 0." << endl;
}

int ivestiSkaiciu(string tekstas, int nuo, int iki)
{
    int x;
    while (true) {
        cout << tekstas;
        if (cin >> x && x >= nuo && x <= iki)
            return x;

        cin.clear();         // jeigu raides - isvalom klaida, turi butu skaiciaia
        cin.ignore(1000, '\n');
        cout << "Klaida! Galima įvesti nuo " << nuo << " iki " << iki << "." << endl;
    }
}
void printCheck()
{
    ofstream out("receipt.txt");
    out << fixed << setprecision(2);
    out << "Sveiki atvykę į restoraną „Rytas ne komanda“" << endl << endl;

    double tarpine = 0;
    for (int i = 0; i < menuList.size(); i++) {
        if (kiekiai[i] == 0) continue;

        double suma = kiekiai[i] * menuList[i].menuPrice;
        tarpine += suma;
        out << left << setw(3) << kiekiai[i] << setw(38) << menuList[i].menuItem
            << right << setw(6) << suma << "€" << endl;
    }

    double mokesciai = round(tarpine * 0.21 * 100) / 100;   // Cia 21Į pvm'as ir suaplavinti iki centuku
    double galutine = tarpine + mokesciai;

    out << endl;
    out << left << setw(41) << "Tarpinė suma" << right << setw(6) << tarpine << "€" << endl;
    out << left << setw(41) << "Mokesčiai (21%)" << right << setw(6) << mokesciai << "€" << endl;
    out << left << setw(41) << "Galutinė suma" << right << setw(6) << galutine << "€" << endl;
    out.close();
    ifstream in("receipt.txt");
    string eil;
    cout << endl;
    while (getline(in, eil))
        cout << eil << endl;
    in.close();
}
