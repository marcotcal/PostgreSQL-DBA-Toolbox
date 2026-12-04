#!/bin/bash

ecpg db.pgc

gcc main.c db.c -o app_interveners \
    $(pkg-config --cflags --libs gtk4) \
    -I$(pg_config --includedir) \
    -L$(pg_config --libdir) -lecpg
