PRAGMA foreign_keys = ON;

-- Categorie di spesa
CREATE TABLE Categoria (
    id   INTEGER PRIMARY KEY,
    nome VARCHAR(30) NOT NULL UNIQUE
);

INSERT INTO Categoria (nome) VALUES
    ('Cibo'),
    ('Luce e Gas'),
    ('Auto'),
    ('Figlia'),
    ('Affitto'),
    ('Università'),
    ('Utenze');

CREATE TABLE Spesa (
    id           INTEGER PRIMARY KEY,
    data         DATE NOT NULL,
    importo      DECIMAL(10,2) NOT NULL CHECK (importo > 0),
    categoria_id INTEGER NOT NULL,
    descrizione  VARCHAR(100),
    FOREIGN KEY (categoria_id) REFERENCES Categoria(id)
);
CREATE TABLE Budget (
    id           INTEGER PRIMARY KEY,
    mese         CHAR(7) NOT NULL,
    categoria_id INTEGER NOT NULL,
    importo      DECIMAL(10,2) NOT NULL CHECK (importo > 0),
    UNIQUE (mese, categoria_id),
    FOREIGN KEY (categoria_id) REFERENCES Categoria(id)
);