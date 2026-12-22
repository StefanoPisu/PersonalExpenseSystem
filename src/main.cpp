#include <iostream>
#include <string>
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
void reportBudgetMese();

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
        if (!(cin >> scelta)) {
            cin.clear();
            cin.ignore(1000, '\n');
            scelta = 0;
        }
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
        string nome;
    sqlite3_stmt* st;
    cout << "Nome della nuova categoria: ";
    cin.ignore();
    getline(cin, nome);
    sqlite3_prepare_v2(db, "INSERT INTO Categoria (nome) VALUES (?);", -1, &st, nullptr);
    sqlite3_bind_text(st, 1, nome.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(st) == SQLITE_DONE) {
        cout << "Categoria inserita correttamente." << endl;
    } else {
        cout << "Errore: " << sqlite3_errmsg(db) << endl;
    }
    sqlite3_finalize(st);
}

// Modulo 2: inserimento di una spesa
void inserisciSpesa() {
    cout << "--- Inserisci Spesa ---" << endl;
        string data, descrizione;
    double importo;
    int categoriaId;
    sqlite3_stmt* st;

    sqlite3_prepare_v2(db, "SELECT id, nome FROM Categoria ORDER BY id;", -1, &st, nullptr);
    while (sqlite3_step(st) == SQLITE_ROW) {
        cout << sqlite3_column_int(st, 0) << ". " << sqlite3_column_text(st, 1) << endl;
    }
    sqlite3_finalize(st);

    cout << "Data (AAAA-MM-GG): ";
    cin >> data;
    cout << "Importo: ";
    cin >> importo;
    cout << "Numero della categoria: ";
    cin >> categoriaId;
    cout << "Descrizione (facoltativa): ";
    cin.ignore();
    getline(cin, descrizione);

    sqlite3_prepare_v2(db, "INSERT INTO Spesa (data, importo, categoria_id, descrizione) VALUES (?, ?, ?, ?);", -1, &st, nullptr);
    sqlite3_bind_text(st, 1, data.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(st, 2, importo);
    sqlite3_bind_int(st, 3, categoriaId);
    sqlite3_bind_text(st, 4, descrizione.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(st) == SQLITE_DONE) {
        cout << "Spesa inserita correttamente." << endl;
    } else {
        cout << "Errore: " << sqlite3_errmsg(db) << endl;
    }
    sqlite3_finalize(st);
}

// Modulo 3: budget mensile per categoria
void definisciBudget() {
    cout << "--- Definisci Budget Mensile ---" << endl;
        string mese;
    int categoriaId;
    double importo;
    sqlite3_stmt* st;

    sqlite3_prepare_v2(db, "SELECT id, nome FROM Categoria ORDER BY id;", -1, &st, nullptr);
    while (sqlite3_step(st) == SQLITE_ROW) {
        cout << sqlite3_column_int(st, 0) << ". " << sqlite3_column_text(st, 1) << endl;
    }
    sqlite3_finalize(st);

    cout << "Mese (AAAA-MM): ";
    cin >> mese;
    cout << "Numero della categoria: ";
    cin >> categoriaId;
    cout << "Importo del budget: ";
    cin >> importo;

    sqlite3_prepare_v2(db,
        "INSERT INTO Budget (mese, categoria_id, importo) VALUES (?, ?, ?) "
        "ON CONFLICT (mese, categoria_id) DO UPDATE SET importo = excluded.importo;", -1, &st, nullptr);
    sqlite3_bind_text(st, 1, mese.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(st, 2, categoriaId);
    sqlite3_bind_double(st, 3, importo);
    if (sqlite3_step(st) == SQLITE_DONE) {
        cout << "Budget mensile salvato correttamente." << endl;
    } else {
        cout << "Errore: " << sqlite3_errmsg(db) << endl;
    }
    sqlite3_finalize(st);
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
        case 2: reportBudgetMese(); break;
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
// Report 2: budget e speso di un mese
void reportBudgetMese() {
    string mese;
    cout << "Mese (AAAA-MM): ";
    cin >> mese;
    string filtro = mese + "%";
    sqlite3_stmt* st;
    sqlite3_prepare_v2(db,
        "SELECT C.nome, B.importo, SUM(S.importo) "
        "FROM Budget B, Categoria C "
        "LEFT JOIN Spesa S ON S.categoria_id = B.categoria_id AND S.data LIKE ? "
        "WHERE C.id = B.categoria_id AND B.mese = ? "
        "GROUP BY C.nome;", -1, &st, nullptr);
    sqlite3_bind_text(st, 1, filtro.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(st, 2, mese.c_str(), -1, SQLITE_TRANSIENT);
    cout << "Budget e speso del mese " << mese << endl;
    while (sqlite3_step(st) == SQLITE_ROW) {
        double budget = sqlite3_column_double(st, 1);
        double speso = sqlite3_column_double(st, 2);
        cout << sqlite3_column_text(st, 0) << ": budget " << budget << " euro, speso " << speso << " euro" << endl;
        if (speso > budget) {
            cout << "  Stato: SUPERAMENTO BUDGET" << endl;
        } else {
            cout << "  Stato: entro il budget" << endl;
        }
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