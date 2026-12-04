#!/bin/bash

ecpg db.pgc
gcc main.c db.c -o sample3 \
    $(pkg-config --cflags --libs gtk4) \
    -I$(pg_config --includedir) \
    -L$(pg_config --libdir) -lecpg
