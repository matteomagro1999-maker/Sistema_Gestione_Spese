# Sistema di Gestione delle Spese Personali e del Budget

Applicazione **C++ da console** per registrare le spese, organizzarle per categoria, definire un budget mensile e consultare report riepilogativi.
I dati sono salvati in un database relazionale **SQLite** (`spese.db`), che il programma crea automaticamente al primo avvio: non è necessario preparare nulla a mano.

## Contenuto del repository

```
PersonalExpenseSystem/
├── src/main.cpp          # codice sorgente (C++)
├── sql/database.sql      # script SQL: creazione tabelle e dati di esempio
├── demo/demo_video.mp4   # video dimostrativo
└── README.md
```

## Requisiti

- Compilatore **g++** con supporto C++17 (o successivo)
- Libreria **SQLite3** con gli header di sviluppo (`sqlite3.h`)
- Nessun'altra libreria esterna: oltre a SQLite si usa solo la libreria standard C++ (`iostream`, `string`)

### Installazione dei requisiti

**Ubuntu / Debian / WSL (Windows):**

```
sudo apt update
sudo apt install build-essential libsqlite3-dev
```

**macOS:**

```
xcode-select --install
```

SQLite è già incluso nel sistema.

**Windows:** si consiglia di usare WSL (Ubuntu) e di seguire le istruzioni per Ubuntu.
In alternativa, con Visual Studio: scaricare da [sqlite.org/download.html](https://sqlite.org/download.html) il pacchetto *amalgamation* (`sqlite3.c` e `sqlite3.h`), aggiungere i due file al progetto insieme a `main.cpp` e compilare.

## Compilazione ed esecuzione

Dalla cartella principale del repository:

```
g++ -std=c++17 src/main.cpp -lsqlite3 -o spese
./spese
```

- Il file `spese.db` viene creato nella cartella da cui si lancia il programma.
- Per ripartire da zero basta chiudere il programma e cancellare il file: `rm spese.db`.

## Come si usa

All'avvio compare il menu principale. Si sceglie un'opzione digitando il numero e premendo Invio; dopo ogni operazione si torna al menu fino alla scelta **5**.

```
Sistema spese personali:
1. Gestione categorie
2. Inserisci spesa
3. Definisci budget mensile
4. Visualizza report
5. Esci
```

### 1. Gestione categorie
Si inserisce il nome di una nuova categoria (ad es. `Alimentari`, `Trasporti`). Il programma verifica che il nome non sia vuoto e che la categoria non esista già (query `SELECT`), poi la salva (`INSERT`). Digitando `0` si torna al menu.

### 2. Inserisci spesa
Si indica la categoria (deve esistere già), poi:
- **data**, chiesta in tre passaggi: anno, mese, giorno (anno 1900–2100, mese 1–12, giorno 1–31)
- **importo**, che deve essere maggiore di zero
- **descrizione**, facoltativa: si digita `y` per inserirla, qualsiasi altro tasto per saltarla

La spesa viene registrata sia nella tabella della categoria sia nella tabella `Spese_Totali`, e il totale speso della categoria viene aggiornato. Digitando `0` si torna al menu.

### 3. Definisci budget mensile
Si indica la categoria (deve esistere già), l'importo del budget (maggiore di zero) e il periodo di riferimento (anno e mese). Per ogni categoria viene memorizzato un solo budget: impostarne uno nuovo sostituisce il precedente.

### 4. Visualizza report
Sottomenu con tre report:

| Voce | Report | Contenuto |
|------|--------|-----------|
| 1 | Totale spese per categoria | Elenco delle categorie con il totale speso |
| 2 | Spese mensili vs budget | Per la categoria scelta: periodo del budget, importo del budget, totale speso in quel periodo e stato (*entro il budget* oppure *superamento*) |
| 3 | Elenco spese ordinate per data | Tutte le spese in ordine cronologico, con importo e categoria |
| 4 | Torna al menu principale | |

### 5. Esci
Termina il programma.

### Esempio di utilizzo

1. Menu `1` → inserire la categoria `Alimentari`
2. Menu `3` → categoria `Alimentari`, budget `300`, anno `2026`, mese `12`
3. Menu `2` → categoria `Alimentari`, data `2026` / `12` / `15`, importo `25.50`, descrizione `Pranzo`
4. Menu `4` → report `2` → categoria `Alimentari`: vengono mostrati budget, totale speso e stato

## Struttura del database

| Tabella | Contenuto | Colonne principali |
|---------|-----------|--------------------|
| `Budget` | Una riga per categoria, con il suo budget | `id` (PRIMARY KEY), `categorie` (UNIQUE, NOT NULL), `budget`, `Anno_budget`, `Mese_budget`, `Spese_tot` |
| `Spese_Totali` | Tutte le spese di tutte le categorie | `id_Spesa` (PRIMARY KEY), `Anno`, `Mese`, `Giorno`, `spesa`, `id_Categoria` (FOREIGN KEY → `Budget(id)`) |
| `<nome categoria>` | Una tabella per ogni categoria, creata alla prima spesa | come `Spese_Totali`, più `Descrizione` |

Vincoli presenti nello schema: `PRIMARY KEY`, `FOREIGN KEY`, `UNIQUE`, `NOT NULL` e `CHECK` (anno tra 1900 e 2100, mese tra 1 e 12, giorno tra 1 e 31).
Lo script completo è in `sql/database.sql`.

## Note d'uso

- Il nome di una categoria viene usato anche come nome della sua tabella: conviene usare **una sola parola**, senza spazi né apostrofi (ad es. `Alimentari`, `Tempo_libero`). Il nome non deve iniziare con un numero, non deve essere una parola riservata di SQL (ad es. `Order`) e non deve coincidere con `Budget` o `Spese_Totali`.
- I controlli sull'input numerico rifiutano lettere e valori fuori intervallo, chiedendo di riprovare.

## Demo

Il video `demo/demo_video.mp4` mostra l'avvio del programma, l'uso dei menu, l'inserimento di dati e la generazione dei report.
