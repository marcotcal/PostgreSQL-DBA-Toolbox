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
  ('Emily Carter'),
  ('John Doe'),
  ('Jane Smith'),
  ('Michael Johnson'),
  ('Emily Davis'),
  ('David Brown'),
  ('Sarah Miller'),
  ('James Wilson'),
  ('Jessica Taylor'),
  ('Robert Anderson'),
  ('Laura Thomas');

CREATE USER myuser PASSWORD 'mypasswd';

GRANT USAGE ON SCHEMA interveners TO myuser;

GRANT SELECT,INSERT,UPDATE ON TABLE interveners.employee TO myuser;
