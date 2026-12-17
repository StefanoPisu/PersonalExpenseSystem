-- Report 1: totale spese per categoria
SELECT C.nome, SUM(S.importo) AS totale
FROM Spesa S, Categoria C
WHERE S.categoria_id = C.id
GROUP BY C.nome
ORDER BY totale DESC;

-- Report 2: budget e speso di un mese (es. dicembre 2026)
SELECT C.nome AS categoria, B.importo AS budget, SUM(S.importo) AS speso
FROM Budget B, Categoria C
LEFT JOIN Spesa S ON S.categoria_id = B.categoria_id AND S.data LIKE '2026-12%'
WHERE C.id = B.categoria_id AND B.mese = '2026-12'
GROUP BY C.nome;
-- Report 3: elenco completo delle spese
SELECT S.data, C.nome AS categoria, S.importo, S.descrizione
FROM Spesa S, Categoria C
WHERE S.categoria_id = C.id
ORDER BY S.data;