# PersonalExpenseSystem

Elaborato di Informatica: sistema di gestione delle spese personali e del budget.
Il programma è scritto in C++. I dati sono salvati in un database SQLite.

## Cosa fa il programma

Dal menu principale si può scegliere:

1. Gestione Categorie (aggiungere una nuova categoria)
2. Inserisci Spesa (data, importo, categoria, descrizione)
3. Definisci Budget Mensile (se il budget di quel mese e categoria c'è già, viene aggiornato)
4. Visualizza Report
5. Esci

Nel menu dei report ci sono tre scelte:
- totale delle spese per categoria
- spese del mese confrontate con il budget (dice se il budget è stato superato)
- elenco di tutte le spese in ordine di data

## File del progetto

- src/main.cpp: il programma
- sql/database.sql: crea le tabelle Categoria, Spesa e Budget e inserisce le categorie iniziali
- sql/dati_esempio.sql: alcune spese e budget di prova
- sql/report.sql: le query dei tre report

Nel database ho messo questi vincoli: chiavi primarie ed esterne, importo maggiore di 0 (CHECK), nome della categoria unico, e un solo budget per ogni mese e categoria (UNIQUE).
Le date vanno scritte nel formato AAAA-MM-GG e il mese nel formato AAAA-MM.

## Come si usa

Serve SQLite 3 e un compilatore C++.

Per creare il database:

    sqlite3 spese.db < sql/database.sql
    sqlite3 spese.db < sql/dati_esempio.sql

Per compilare e avviare (su Mac con clang++):

    clang++ -std=c++17 src/main.cpp -o spese -lsqlite3
    ./spese

## Video

[Video dimostrativo](demo.mov)

Stefano Pisu