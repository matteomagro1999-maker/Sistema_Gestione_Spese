-- ======================================================================
-- Sistema di Gestione delle Spese Personali e del Budget
-- Script SQL per SQLite 3: creazione tabelle, dati di esempio, report
--
-- Le tabelle sono le stesse create dal programma C++ (src/main.cpp).
-- Uso consigliato, su un database vuoto:
--     sqlite3 prova.db < sql/database.sql
-- ======================================================================

-- ======================================================================
-- 1. CREAZIONE DELLE TABELLE
-- ======================================================================
-- Le chiavi esterne in SQLite vanno attivate a ogni connessione
PRAGMA foreign_keys = ON;

-- Tabella Budget: una riga per ogni categoria di spesa, con il budget
-- (mese e anno di riferimento) e il totale speso.
CREATE TABLE IF NOT EXISTS Budget (
    id           INTEGER PRIMARY KEY,
    categorie    CHAR(20) UNIQUE NOT NULL,
    budget       FLOAT,
    Anno_budget  INTEGER,
    Mese_budget  INTEGER,
    Spese_tot    FLOAT
);

-- Tabella Spese_Totali: tutte le spese di tutte le categorie.
CREATE TABLE IF NOT EXISTS Spese_Totali (
    id_Spesa      INTEGER PRIMARY KEY,
    Anno          INTEGER CHECK ((Anno >= 1900) AND (Anno <= 2100)),
    Mese          INTEGER CHECK ((Mese > 0) AND (Mese < 13)),
    Giorno        INTEGER CHECK ((Giorno > 0) AND (Giorno < 32)),
    spesa         FLOAT,
    id_Categoria  INTEGER,
    FOREIGN KEY (id_Categoria) REFERENCES Budget(id)
);

-- Una tabella per ogni categoria: il programma la crea con il nome della
-- categoria alla prima spesa inserita. Qui tre categorie di esempio.
CREATE TABLE IF NOT EXISTS Alimentari (
    id_Spesa      INTEGER PRIMARY KEY,
    Anno          INTEGER CHECK ((Anno >= 1900) AND (Anno <= 2100)),
    Mese          INTEGER CHECK ((Mese > 0) AND (Mese < 13)),
    Giorno        INTEGER CHECK ((Giorno > 0) AND (Giorno < 32)),
    spesa         FLOAT,
    Descrizione   CHAR(50),
    id_Categoria  INTEGER,
    FOREIGN KEY (id_Categoria) REFERENCES Budget(id)
);

CREATE TABLE IF NOT EXISTS Trasporti (
    id_Spesa      INTEGER PRIMARY KEY,
    Anno          INTEGER CHECK ((Anno >= 1900) AND (Anno <= 2100)),
    Mese          INTEGER CHECK ((Mese > 0) AND (Mese < 13)),
    Giorno        INTEGER CHECK ((Giorno > 0) AND (Giorno < 32)),
    spesa         FLOAT,
    Descrizione   CHAR(50),
    id_Categoria  INTEGER,
    FOREIGN KEY (id_Categoria) REFERENCES Budget(id)
);

CREATE TABLE IF NOT EXISTS Svago (
    id_Spesa      INTEGER PRIMARY KEY,
    Anno          INTEGER CHECK ((Anno >= 1900) AND (Anno <= 2100)),
    Mese          INTEGER CHECK ((Mese > 0) AND (Mese < 13)),
    Giorno        INTEGER CHECK ((Giorno > 0) AND (Giorno < 32)),
    spesa         FLOAT,
    Descrizione   CHAR(50),
    id_Categoria  INTEGER,
    FOREIGN KEY (id_Categoria) REFERENCES Budget(id)
);

-- ======================================================================
-- 2. DATI DI ESEMPIO
-- ======================================================================
-- Categorie
INSERT INTO Budget (categorie) VALUES ('Alimentari');
INSERT INTO Budget (categorie) VALUES ('Trasporti');
INSERT INTO Budget (categorie) VALUES ('Svago');

-- Budget di dicembre 2026 (Svago resta senza budget)
UPDATE Budget SET budget = 300, Anno_budget = 2026, Mese_budget = 12
    WHERE categorie = 'Alimentari';
UPDATE Budget SET budget = 150, Anno_budget = 2026, Mese_budget = 12
    WHERE categorie = 'Trasporti';

-- Spese: Alimentari
INSERT INTO Alimentari (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 11, 28, 60.00, 'Spesa settimanale',
            (SELECT id FROM Budget WHERE categorie = 'Alimentari'));
INSERT INTO Alimentari (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 12, 2, 45.50, 'Supermercato',
            (SELECT id FROM Budget WHERE categorie = 'Alimentari'));
INSERT INTO Alimentari (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 12, 9, 82.30, 'Spesa settimanale',
            (SELECT id FROM Budget WHERE categorie = 'Alimentari'));
INSERT INTO Alimentari (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 12, 15, 120.00, 'Cena di gruppo',
            (SELECT id FROM Budget WHERE categorie = 'Alimentari'));
INSERT INTO Alimentari (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 12, 16, 75.20, 'Supermercato',
            (SELECT id FROM Budget WHERE categorie = 'Alimentari'));

-- Spese: Trasporti
INSERT INTO Trasporti (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 12, 1, 39.00, 'Abbonamento mensile',
            (SELECT id FROM Budget WHERE categorie = 'Trasporti'));
INSERT INTO Trasporti (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 12, 10, 25.00, 'Benzina',
            (SELECT id FROM Budget WHERE categorie = 'Trasporti'));
INSERT INTO Trasporti (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 12, 12, 30.50, 'Biglietti treno',
            (SELECT id FROM Budget WHERE categorie = 'Trasporti'));

-- Spese: Svago
INSERT INTO Svago (Anno, Mese, Giorno, spesa, Descrizione, id_Categoria)
    VALUES (2026, 12, 5, 18.00, 'Cinema',
            (SELECT id FROM Budget WHERE categorie = 'Svago'));

-- Il programma registra ogni spesa anche in Spese_Totali: qui si copiano
-- le righe dalle tabelle di categoria.
INSERT INTO Spese_Totali (Anno, Mese, Giorno, spesa, id_Categoria)
    SELECT Anno, Mese, Giorno, spesa, id_Categoria FROM Alimentari;
INSERT INTO Spese_Totali (Anno, Mese, Giorno, spesa, id_Categoria)
    SELECT Anno, Mese, Giorno, spesa, id_Categoria FROM Trasporti;
INSERT INTO Spese_Totali (Anno, Mese, Giorno, spesa, id_Categoria)
    SELECT Anno, Mese, Giorno, spesa, id_Categoria FROM Svago;

-- Totale speso per categoria (campo Spese_tot di Budget)
UPDATE Budget SET Spese_tot = (SELECT SUM(spesa) FROM Alimentari)
    WHERE categorie = 'Alimentari';
UPDATE Budget SET Spese_tot = (SELECT SUM(spesa) FROM Trasporti)
    WHERE categorie = 'Trasporti';
UPDATE Budget SET Spese_tot = (SELECT SUM(spesa) FROM Svago)
    WHERE categorie = 'Svago';

-- ======================================================================
-- 3. QUERY DEI REPORT
-- ======================================================================
-- Report 1: totale delle spese per categoria
SELECT categorie AS Categoria, Spese_tot AS Totale_Speso
FROM Budget;

-- Report 2: spese del mese di riferimento a confronto con il budget
SELECT b.categorie AS Categoria,
       b.Anno_budget || '-' || printf('%02d', b.Mese_budget) AS Mese,
       b.budget AS Budget,
       COALESCE(SUM(s.spesa), 0) AS Speso,
       CASE WHEN COALESCE(SUM(s.spesa), 0) > b.budget
            THEN 'SUPERAMENTO BUDGET'
            ELSE 'ENTRO IL BUDGET' END AS Stato
FROM Budget b
LEFT JOIN Spese_Totali s
       ON s.id_Categoria = b.id
      AND s.Anno = b.Anno_budget
      AND s.Mese = b.Mese_budget
WHERE b.budget IS NOT NULL
GROUP BY b.id;

-- Report 3: elenco completo delle spese ordinate per data
SELECT s.Anno, s.Mese, s.Giorno, s.spesa AS Spesa, b.categorie AS Categoria
FROM Spese_Totali s
JOIN Budget b ON b.id = s.id_Categoria
ORDER BY s.Anno, s.Mese, s.Giorno;

-- ======================================================================
-- 4. VERIFICA DEI VINCOLI
-- ======================================================================
-- ----------------------------------------------------------------------
-- Prova dei vincoli di integrita' (lasciate commentate: ciascuna
-- istruzione, se eseguita, viene rifiutata da SQLite).
-- ----------------------------------------------------------------------
-- PRIMARY KEY (Budget.id)
-- INSERT INTO Budget (id, categorie) VALUES (1, 'Salute');
-- Errore atteso: UNIQUE constraint failed: Budget.id

-- UNIQUE (Budget.categorie)
-- INSERT INTO Budget (categorie) VALUES ('Alimentari');
-- Errore atteso: UNIQUE constraint failed: Budget.categorie

-- NOT NULL (Budget.categorie)
-- INSERT INTO Budget (categorie) VALUES (NULL);
-- Errore atteso: NOT NULL constraint failed: Budget.categorie

-- CHECK (Mese tra 1 e 12)
-- INSERT INTO Spese_Totali (Anno, Mese, Giorno, spesa, id_Categoria)
--     VALUES (2026, 13, 5, 10.0, 1);
-- Errore atteso: CHECK constraint failed: (Mese > 0) AND (Mese < 13)

-- CHECK (Anno tra 1900 e 2100)
-- INSERT INTO Spese_Totali (Anno, Mese, Giorno, spesa, id_Categoria)
--     VALUES (1850, 5, 5, 10.0, 1);
-- Errore atteso: CHECK constraint failed: (Anno >= 1900) AND (Anno <= 2100)

-- FOREIGN KEY (id_Categoria -> Budget(id))
-- INSERT INTO Spese_Totali (Anno, Mese, Giorno, spesa, id_Categoria)
--     VALUES (2026, 12, 5, 10.0, 99);
-- Errore atteso: FOREIGN KEY constraint failed

