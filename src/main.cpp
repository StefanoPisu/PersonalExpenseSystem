#include <iostream>
#include <sqlite3.h>
using namespace std;
sqlite3* db;   // connetto al database 
// Prototipi delle funzioni definite dopo main
void mostraMenu();
void gestisciCategorie();
void inserisciSpesa();
void definisciBudget();
void menuReport();

int main() {
    int scelta;
    if (sqlite3_open("spese.db", &db) != SQLITE_OK) {
        cout << "Database non disponibile" << endl;
        return 1;
    }
    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    cout << "Benvenuto nel sistema spese personali!" << endl;

    do {
        mostraMenu();
        cin >> scelta;

        switch (scelta) {
            case 1: gestisciCategorie(); break;
            case 2: inserisciSpesa(); break;
            case 3: definisciBudget(); break;
            case 4: menuReport(); break;
            case 5: cout << "Arrivederci!" << endl; break;
            default: cout << "Scelta non valida. Riprovare." << endl;
        }
    } while (scelta != 5);
    sqlite3_close(db);
    return 0;
}

// Stampa il menu principale
void mostraMenu() {
    cout << "-------------------------" << endl;
    cout << " SISTEMA SPESE PERSONALI" << endl;
    cout << "-------------------------" << endl;
    cout << "1. Gestione Categorie" << endl;
    cout << "2. Inserisci Spesa" << endl;
    cout << "3. Definisci Budget Mensile" << endl;
    cout << "4. Visualizza Report" << endl;
    cout << "5. Esci" << endl;
    cout << "-------------------------" << endl;
    cout << "Inserisci la tua scelta: ";
}

// Modulo 1: inserimento di una nuova categoria
void gestisciCategorie() {
    cout << "--- Gestione Categorie ---" << endl;
}

// Modulo 2: inserimento di una spesa
void inserisciSpesa() {
    cout << "--- Inserisci Spesa ---" << endl;
}

// Modulo 3: budget mensile per categoria
void definisciBudget() {
    cout << "--- Definisci Budget Mensile ---" << endl;
}

// Modulo 4: sottomenu dei report
void menuReport() {
    cout << "--- Visualizza Report ---" << endl;
}