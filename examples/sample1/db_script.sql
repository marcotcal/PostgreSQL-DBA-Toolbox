CREATE DATABASE book;

\c book

CREATE SCHEMA interveners;

CREATE TABLE interveners.intervener (
    id SERIAL PRIMARY KEY,
    intervener_name VARCHAR(100) NOT NULL
);

INSERT INTO interveners.intervener (intervener_name) VALUES 
('Sarah Jenkins'), 
('David Miller'), 
('Emily Carter');

