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
