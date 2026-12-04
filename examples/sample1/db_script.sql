CREATE DATABASE book;

\c book

CREATE SCHEMA interveners;

CREATE TABLE interveners.employee (
    id SERIAL PRIMARY KEY,
    employee_name VARCHAR(100) NOT NULL
);

INSERT INTO interveners.employee (employee_name) VALUES 
('Sarah Jenkins'), 
('David Miller'), 
('Emily Carter');

CREATE USER myuser PASSWORD 'mypaswd';

