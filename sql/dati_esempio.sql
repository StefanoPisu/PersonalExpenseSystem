INSERT INTO Spesa (data, importo, categoria_id, descrizione) VALUES
    ('2026-11-05',  85.40, 1, 'Spesa settimanale'),
    ('2026-11-12',  60.00, 3, 'Benzina'),
    ('2026-11-15', 550.00, 5, 'Affitto novembre'),
    ('2026-11-28', 120.30, 1, 'Supermercato'),
    ('2026-12-01', 550.00, 5, 'Affitto dicembre'),
    ('2026-12-03',  12.50, 1, 'Pane e latte'),
    ('2026-12-07',  95.00, 2, 'Bolletta luce'),
    ('2026-12-10', 230.00, 1, 'Spesa per le feste'),
    ('2026-12-14',  45.00, 4, 'Scarpe'),
    ('2026-12-16', 180.00, 1, 'Cena di Natale');

INSERT INTO Budget (mese, categoria_id, importo) VALUES
    ('2026-11', 1, 300.00),
    ('2026-12', 1, 400.00),
    ('2026-12', 3, 100.00);