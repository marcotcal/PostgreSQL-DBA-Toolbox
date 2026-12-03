#ifndef DB_H
#define DB_H

typedef struct {
    int id;
    char intervener_name[101];
} IntervenerRecord;

int carregar_interveners(IntervenerRecord **lista_out);

#endif

