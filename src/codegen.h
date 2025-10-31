#ifndef CODEGEN_H
#define CODEGEN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tree.h"
#include "table_symbole.h"

void writeOnAnonymous(Node *prog, FILE *fichier, Table_des_Symboles *table);

#endif
