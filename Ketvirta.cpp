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
