#include <iostream>
#include <sqlite3.h>
#include <string>
using namespace std;

int main() {
    sqlite3* db=nullptr;
    sqlite3_open("spese.db", &db);
    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    for (int c=0; c==0;) { 
        int s;
        string categoria;
        const char* sql = ("CREATE TABLE IF NOT EXISTS Budget (id INTEGER PRIMARY KEY, categorie CHAR(20) UNIQUE NOT NULL, budget FLOAT, Anno_budget INTEGER, Mese_budget INTEGER, Spese_tot FLOAT)");
        char* errore = nullptr;
        int risultato = sqlite3_exec(db, sql, nullptr, nullptr, &errore);
        if (risultato != SQLITE_OK) {
                 cout << "Errore SQL: " << errore << endl;
                 sqlite3_free(errore);
                 c=1;
        } 
        cout <<"Sistema spese personali:" << endl;
        cout <<"1. Gestione categorie" << endl;
        cout <<"2. Inserisci spesa" << endl;
        cout <<"3. Definisci budget mensile" << endl;
        cout <<"4. Visualizza report" << endl;
        cout <<"5. Esci" << endl;
        cout <<"Benvenuto nel menù. Inserisci la tua scelta:" << endl;
        cin >> s;
        if (cin.fail()){
                cout << "Errore, devi inserire un numero" << endl;
                cin.clear();
                cin.ignore(10000, '\n');
        }
        switch (s) {
            case 1: 
                for (int r=0; r==0;){ 
                        cout << "Inserire la categoria di spesa o premere 0 per tornare indietro:" << endl; 
                                getline(cin >> ws, categoria);
                                if (categoria != "" && categoria != "0") {

                                                const char* sql = "SELECT categorie FROM Budget WHERE categorie = ?";
                                                sqlite3_stmt* stmt;
                                                sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
                                                sqlite3_bind_text(stmt, 1, categoria.c_str(), -1, SQLITE_STATIC);
                                                int risultato = sqlite3_step(stmt);
                                                if (risultato == SQLITE_ROW) {
                                                        cout << "Categoria già esistente. Riprova." << endl;
                                                        sqlite3_finalize(stmt);
                                                }       
                                                else {
                                                        sqlite3_finalize(stmt);
                                                        const char* sql = "INSERT INTO Budget (categorie) VALUES (?)";
                                                        sqlite3_stmt* stmt;
                                                        sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
                                                        sqlite3_bind_text(stmt, 1, categoria.c_str(), -1, SQLITE_STATIC);
                                                        sqlite3_step(stmt);
                                                        sqlite3_finalize(stmt);
                                                        cout << "Categoria inserita correttamente: " << categoria << endl;
                                                }
                                }       
                                else if (categoria == "0") {
                                r=1;        
                                }
                                else {
                                        cout << "Categoria non valida. Riprova." << endl;
                                }     
                }       
                    break;
            case 2: 
                for (int b=0; b==0;) { 
                        cout << "Seleziona la categoria della spesa da inserire o premere 0 per tornare al menù:" << endl;
                        cin >> categoria;
                        if (categoria != "" && categoria != "0") {
                                const char* sql = "SELECT id FROM Budget WHERE categorie = ?";
                                sqlite3_stmt* stmt;
                                sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
                                sqlite3_bind_text(stmt, 1, categoria.c_str(), -1, SQLITE_STATIC);
                                int risultato = sqlite3_step(stmt);
                                if (risultato == SQLITE_ROW) {
                                        int idCategoria = sqlite3_column_int(stmt, 0);
                                        cout << "Categoria selezionata: " << categoria << endl;
                                        sqlite3_finalize(stmt); 
                                        string sql = ("CREATE TABLE IF NOT EXISTS " + categoria + " (id_Spesa INTEGER PRIMARY KEY, Anno INTEGER CHECK ((Anno >= 1900) AND (Anno <= 2100)), Mese INTEGER CHECK ((Mese > 0) AND (Mese < 13)), Giorno INTEGER CHECK ((Giorno > 0) AND (Giorno < 32)), spesa FLOAT, Descrizione CHAR(50), id_Categoria INTEGER, FOREIGN KEY(id_Categoria) REFERENCES Budget(id))");
                                        char* errore = nullptr;
                                        int risultato = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errore);
                                        if (risultato != SQLITE_OK) {
                                                cout << "Errore SQL: " << errore << endl;
                                                sqlite3_free(errore);
                                        } 
                                        string sql4 = ("CREATE TABLE IF NOT EXISTS Spese_Totali (id_Spesa INTEGER PRIMARY KEY, Anno INTEGER CHECK ((Anno >= 1900) AND (Anno <= 2100)), Mese INTEGER CHECK ((Mese > 0) AND (Mese < 13)), Giorno INTEGER CHECK ((Giorno > 0) AND (Giorno < 32)), spesa FLOAT, id_Categoria INTEGER, FOREIGN KEY(id_Categoria) REFERENCES Budget(id))");
                                        char* errore4 = nullptr;
                                        int risultato4 = sqlite3_exec(db, sql4.c_str(), nullptr, nullptr, &errore);
                                        if (risultato4 != SQLITE_OK) {
                                                cout << "Errore SQL: " << errore << endl;
                                                sqlite3_free(errore);
                                        } 
                                        cout << "Inserisci la data della spesa effettuata (formato: YYYY-MM-DD):" << endl;
                                        int anno, mese, giorno;
                                        for (int y=0; y==0;) { 
                                                cout << "Anno: " << endl;
                                                cin >> anno;
                                                if (cin.fail()){
                                                        cout << "Errore, devi inserire un numero" << endl;
                                                        cin.clear();
                                                        cin.ignore(10000, '\n');
                                                }
                                                else if (anno < 1900 || anno > 2100) {
                                                        cout << "Anno non valido. Riprova." << endl;
                                                }
                                                else {
                                                        y=1;
                                                }
                                        }
                                        for (int m=0; m==0;) { 
                                                cout << "Mese: ";
                                                cin >> mese; 
                                                if (cin.fail()){
                                                        cout << "Errore, devi inserire un numero" << endl;
                                                        cin.clear();
                                                        cin.ignore(10000, '\n');
                                                }
                                                else if (mese < 1 || mese > 12) {
                                                        cout << "Mese non valido. Riprova." << endl;
                                                }
                                                else {
                                                        m=1;
                                                }
                                        }       
                                        for (int g=0; g==0;) {
                                                cout << "Giorno: ";
                                                cin >> giorno;
                                                if (cin.fail()){
                                                        cout << "Errore, devi inserire un numero" << endl;
                                                        cin.clear();
                                                        cin.ignore(10000, '\n');
                                                }
                                                else if (giorno < 1 || giorno > 31) {
                                                        cout << "Giorno non valido. Riprova." << endl;
                                                }
                                                else {
                                                        g=1;
                                                }
                                        } 
                                        float spesa;
                                        for (int s=0; s==0;) { 
                                                cout << "Inserisci l'importo della spesa effettuata:" << endl;
                                                cin >> spesa;
                                                if (cin.fail()){
                                                        cout << "Errore, devi inserire un numero" << endl;
                                                        cin.clear();
                                                        cin.ignore(10000, '\n');
                                                }
                                                else if (spesa <= 0) {
                                                        cout << "Importo non valido. Riprova." << endl;
                                                }
                                                else {
                                                        s=1;
                                                }
                                        }
                                        cout << "Vuoi inserire una descrizione della spesa? Premi y per confermare" << endl;
                                        string descrizione;
                                        string decisione;
                                        getline(cin >> ws, decisione);
                                        if (decisione == "y" || decisione == "Y") {
                                                cout << "Inserisci descrizione spesa" << endl; 
                                                getline(cin >> ws, descrizione);
                                        }
                                        else {
                                                decisione = "";
                                        }
                                        string dat = "INSERT INTO " + categoria + " (id_Spesa, Anno, Mese, Giorno, spesa, Descrizione, id_Categoria) VALUES (?, ?, ?, ?, ?, ?, ?)";
                                        sqlite3_stmt* stmt;
                                        sqlite3_prepare_v2(db, dat.c_str(), -1, &stmt, nullptr);
                                        sqlite3_bind_int(stmt, 2, anno);
                                        sqlite3_bind_int(stmt, 3, mese);
                                        sqlite3_bind_int(stmt, 4, giorno);
                                        sqlite3_bind_double(stmt, 5, spesa);
                                         sqlite3_bind_text(stmt, 6, descrizione.c_str(), -1, SQLITE_STATIC);
                                        sqlite3_bind_int(stmt, 7, idCategoria);
                                        sqlite3_step(stmt);
                                        sqlite3_finalize(stmt);
                                        string dat2 = "INSERT INTO Spese_Totali (id_Spesa, Anno, Mese, Giorno, spesa, id_Categoria) VALUES (?, ?, ?, ?, ?, ?)";
                                        sqlite3_stmt* stmtdat2;
                                        sqlite3_prepare_v2(db, dat2.c_str(), -1, &stmt, nullptr);
                                        sqlite3_bind_int(stmt, 2, anno);
                                        sqlite3_bind_int(stmt, 3, mese);
                                        sqlite3_bind_int(stmt, 4, giorno);
                                        sqlite3_bind_double(stmt, 5, spesa);
                                        sqlite3_bind_int(stmt, 6, idCategoria);
                                        sqlite3_step(stmt);
                                        sqlite3_finalize(stmt);
                                        cout << "Spesa inserita correttamente: " << spesa << " nella categoria " << categoria << " in data " << anno << "-" << mese << "-" << giorno <<  endl;
                                        string sql2 = "SELECT SUM (spesa) FROM " + categoria;
                                        sqlite3_stmt* stmt2;
                                        sqlite3_prepare_v2(db, sql2.c_str(), -1, &stmt2, nullptr);
                                        int somma = sqlite3_step(stmt2);
                                        double totaleSpese = sqlite3_column_double(stmt2, 0);
                                        sqlite3_finalize(stmt2);
                                        string sql3 = "UPDATE Budget SET Spese_tot = ? WHERE categorie = ?";
                                        sqlite3_stmt* stmt3;
                                        sqlite3_prepare_v2(db, sql3.c_str(), -1, &stmt3, nullptr);
                                        sqlite3_bind_double(stmt3, 1, totaleSpese);
                                        sqlite3_bind_text(stmt3, 2, categoria.c_str(), -1, SQLITE_STATIC);
                                        sqlite3_step(stmt3);
                                        sqlite3_finalize(stmt3);                
                                }  
                        
                                else {
                                        sqlite3_finalize(stmt);
                                        cout << "Categoria non esistente. Riprova." << endl;
                                }
                        }
                        else {
                                b=1;
                        }
                }
                                break;
            case 3: cout << "Definisci il budget mensile." << endl;
                for (int c=0; c==0;) {  
                        cout << "Inserisci la categoria per la quale vuoi definire il budget:" << endl;
                        getline(cin >> ws, categoria);
                        if (categoria != "" && categoria != "0") {
                                const char* sql = "SELECT id FROM Budget WHERE categorie = ?";
                                sqlite3_stmt* stmt;
                                sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
                                sqlite3_bind_text(stmt, 1, categoria.c_str(), -1, SQLITE_STATIC);
                                int risultato = sqlite3_step(stmt);
                                if (risultato == SQLITE_ROW) {
                                        cout << "Categoria selezionata: " << categoria << endl;
                                        sqlite3_finalize(stmt);
                                        float budget;
                                        for (int bg=0; bg==0;) { 
                                                cout << "Inserisci il budget per la categoria " << categoria << ":" << endl;
                                                cin >> budget;
                                                if (cin.fail()){
                                                        cout << "Errore, devi inserire un numero" << endl;
                                                        cin.clear();
                                                        cin.ignore(10000, '\n');
                                                }
                                                else if (budget <= 0) {
                                                        cout << "Budget non valido. Riprova." << endl;
                                                }
                                                else {
                                                        bg=1;
                                                }
                                        }
                                        cout << "Inserisci il mese a cui il budget si riferisce (formato: YYYY-MM):" << endl;
                                        int anno, mese;
                                        for (int y=0; y==0;) { 
                                                cout << "Anno: " << endl;
                                                cin >> anno;
                                                if (cin.fail()){
                                                        cout << "Errore, devi inserire un numero" << endl;
                                                        cin.clear();
                                                        cin.ignore(10000, '\n');
                                                }
                                                else if (anno < 1900 || anno > 2100) {
                                                        cout << "Anno non valido. Riprova." << endl;
                                                }
                                                else {
                                                        string sql= "UPDATE Budget SET Anno_budget = ? WHERE categorie = ?";
                                                        sqlite3_stmt* stmt;
                                                        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
                                                        sqlite3_bind_int(stmt, 1, anno);
                                                        sqlite3_bind_text(stmt, 2, categoria.c_str(), -1, SQLITE_STATIC);
                                                        sqlite3_step(stmt);
                                                        sqlite3_finalize(stmt);
                                                        y=1;
                                                }
                                        }
                                        for (int m=0; m==0;) { 
                                                cout << "Mese: ";
                                                cin >> mese;
                                                if (cin.fail()){
                                                        cout << "Errore, devi inserire un numero" << endl;
                                                        cin.clear();
                                                        cin.ignore(10000, '\n');
                                                }
                                                else if (mese < 1 || mese > 12) {
                                                        cout << "Mese non valido. Riprova." << endl;
                                                }
                                                else {
                                                        string sql= "UPDATE Budget SET Mese_budget = ? WHERE categorie = ?";
                                                        sqlite3_stmt* stmt;
                                                        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
                                                        sqlite3_bind_int(stmt, 1, mese);
                                                        sqlite3_bind_text(stmt, 2, categoria.c_str(), -1, SQLITE_STATIC);
                                                        sqlite3_step(stmt);
                                                        sqlite3_finalize(stmt);
                                                        m=1;
                                                }
                                        }       
                                        string sql = "UPDATE Budget SET budget = ? WHERE categorie = ?";
                                        sqlite3_stmt* stmt;
                                        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
                                        sqlite3_bind_double(stmt, 1, budget);
                                        sqlite3_bind_text(stmt, 2, categoria.c_str(), -1, SQLITE_STATIC);
                                        sqlite3_step(stmt);
                                        sqlite3_finalize(stmt);
                                        string bud = "UPDATE Spese SET mese = ? WHERE categorie = ?";
                                        sqlite3_stmt* stmt2;
                                        sqlite3_prepare_v2(db, bud.c_str(), -1, &stmt2, nullptr);
                                        sqlite3_bind_text(stmt2, 2, categoria.c_str(), -1, SQLITE_STATIC);
                                        sqlite3_step(stmt2);
                                        sqlite3_finalize(stmt2);
                                        cout << "Budget aggiornato correttamente per la categoria " << categoria << ": "<< budget << endl;
                                }
                                else {
                                        sqlite3_finalize(stmt);
                                        cout << "Categoria non esistente. Riprova." << endl;
                                }
                        }
                        else {
                                c=1;
                        }
                }
                    break;
            
            case 4: {
                for (int d = 0; d == 0;) {
                    cout << "Seleziona report da visualizzare." << endl;
                    cout << "1. Totale spese per categoria" << endl;
                    cout << "2. Spese mensili vs budget" << endl;
                    cout << "3. Elenco spese ordinate per data" << endl;
                    cout << "4. Torna al menu principale" << endl;
                    cout << "Inserisci la tua scelta:" << endl;
                    int scelta;
                    cin >> scelta;
                    if (cin.fail()){
                        cout << "Errore, devi inserire un numero" << endl;
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                    switch (scelta) {
                        case 1: {
                                cout << "Totale spese per categoria:" << endl;
                                const char* sql = "SELECT categorie, Spese_tot FROM Budget";
                                sqlite3_stmt* stmt;
                                sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
                                while (sqlite3_step(stmt) == SQLITE_ROW) { //Quando non ci sono più righe restituisce SQLITE_DONE e il ciclo termina.
                                    string categoria = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
                                    double totaleSpese = sqlite3_column_double(stmt, 1);
                                    cout << "Categoria: " << categoria << ", Totale spese: " << totaleSpese << endl;
                                }
                                sqlite3_finalize(stmt); 
                            break;
                        }
                        case 2: {
                            float totaleSpese = 0.0;
                            cout << "Inserisci la categoria per visualizzare il totale spese:" << endl;
                            getline(cin >> ws, categoria);
                            const char* sql= "SELECT budget, Anno_budget, Mese_budget FROM Budget WHERE categorie = ?";
                            sqlite3_stmt* stmtBudget;
                            sqlite3_prepare_v2(db, sql, -1, &stmtBudget, nullptr);
                            sqlite3_bind_text(stmtBudget, 1, categoria.c_str(), -1, SQLITE_STATIC);
                            int risultatoBudget = sqlite3_step(stmtBudget);
                            if (risultatoBudget == SQLITE_ROW) {
                                int annoBudget = sqlite3_column_int(stmtBudget, 1);
                                int meseBudget = sqlite3_column_int(stmtBudget, 2);
                                double budget = sqlite3_column_double(stmtBudget, 0);
                                if (annoBudget !=0 && meseBudget !=0) {
                                        string sql = "SELECT Anno, Mese, spesa FROM " + categoria;
                                        sqlite3_stmt* stmt;
                                        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr);
                                        while (sqlite3_step(stmt) == SQLITE_ROW) {
                                                int anno = sqlite3_column_int(stmt, 0);
                                                int mese = sqlite3_column_int(stmt, 1);
                                                double spesa = sqlite3_column_double(stmt, 2);
                                                if (anno == annoBudget && mese == meseBudget) { //calcolo le spese fatte nel mese-anno per cui è stato fissato il budget
                                                        totaleSpese += spesa;
                                                }
                                        }
                                        cout << "Periodo di riferimento: " << annoBudget << "-" << meseBudget << " Budget: " << budget << endl;
                                        cout << "Totale spesa della categoria per il periodo di riferimento: " << totaleSpese << endl;
                                        if (totaleSpese > budget) {
                                                cout << "Stato: le spese hanno superato il budget!" << endl;
                                        }
                                        else {
                                                cout << "Stato: le spese sono entro il budget." << endl;
                                        } 
                                        sqlite3_finalize(stmtBudget);
                                }
                                else {
                                        cout << "Non è stato fissato un budget per questa categoria" << endl;
                                }
                            }
                            else {
                                cout << "La categoria selezionata non esiste" << endl;
                            }
                            break;
                        }
                        case 3: {
                            const char* sql= "SELECT Anno, Mese, Giorno, spesa, id_Categoria FROM Spese_Totali ORDER BY Anno, Mese, Giorno";
                            sqlite3_stmt* stmt;
                            sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
                            cout << "Anno- Mese - Giorno Spesa Categoria" << endl;
                            while (sqlite3_step(stmt) == SQLITE_ROW) {
                                int anno = sqlite3_column_int(stmt, 0);
                                int mese = sqlite3_column_int(stmt, 1);
                                int giorno = sqlite3_column_int(stmt, 2);
                                float spesa = sqlite3_column_double(stmt,3);
                                int id_Categoria= sqlite3_column_int(stmt, 4);
                                const char* sql= "SELECT id, categorie FROM Budget";
                                sqlite3_stmt* stmt;
                                sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
                                while (sqlite3_step(stmt) == SQLITE_ROW) {
                                        int id = sqlite3_column_int(stmt, 0);
                                        string categoria = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                                        if (id_Categoria==id){
                                                cout << anno << " - " << mese << " - " << giorno << "         " << spesa << "     " << categoria << endl;
                                        }
                                }
                                
                                }
                            break;
                        }
                        case 4: {
                            d = 1; 
                            break;
                        }
                        default:
                            cout << "Scelta non valida. Riprova." << endl;
                    }
                    
                break;
            }
                                break;
                        }

            case 5: {
                cout << "Uscita dal programma. Arrivederci!" << endl;
                c=1;
                break;
          }
            default: cout << "Scelta non valida. Riprova." << endl;
        }
    }
    sqlite3_close(db);
}      
