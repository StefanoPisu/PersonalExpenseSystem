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
void reportTotaliCategoria();
void reportElencoSpese();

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
    int scelta;
    cout << "--- Visualizza Report ---" << endl;
    cout << "1. Totale delle spese per categoria" << endl;
    cout << "2. Spese mensili e budget" << endl;
    cout << "3. Elenco completo delle spese" << endl;
    cout << "Inserisci la tua scelta: ";
    cin >> scelta;
    switch (scelta) {
        case 1: reportTotaliCategoria(); break;
        case 3: reportElencoSpese(); break;
        default: cout << "Scelta non valida. Riprovare." << endl;
    }
}
// Report 1: totale delle spese per categoria
void reportTotaliCategoria() {
    sqlite3_stmt* st;
    sqlite3_prepare_v2(db,
        "SELECT C.nome, SUM(S.importo) AS totale "
        "FROM Spesa S, Categoria C "
        "WHERE S.categoria_id = C.id "
        "GROUP BY C.nome "
        "ORDER BY totale DESC;", -1, &st, nullptr);
    cout << "Totale delle spese per categoria" << endl;
    while (sqlite3_step(st) == SQLITE_ROW) {
        cout << sqlite3_column_text(st, 0) << ": " << sqlite3_column_double(st, 1) << " euro" << endl;
    }
    sqlite3_finalize(st);
}
// Report 3: elenco completo delle spese
void reportElencoSpese() {
    sqlite3_stmt* st;
    sqlite3_prepare_v2(db,
        "SELECT S.data, C.nome, S.importo, S.descrizione "
        "FROM Spesa S, Categoria C "
        "WHERE S.categoria_id = C.id "
        "ORDER BY S.data;", -1, &st, nullptr);
    cout << "Elenco completo delle spese" << endl;
    while (sqlite3_step(st) == SQLITE_ROW) {
        cout << sqlite3_column_text(st, 0) << " | " << sqlite3_column_text(st, 1) << " | "
             << sqlite3_column_double(st, 2) << " euro | " << sqlite3_column_text(st, 3) << endl;
    }
    sqlite3_finalize(st);
}