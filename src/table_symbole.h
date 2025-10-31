#include <stdbool.h>
#include "tree.h"
#define MAX_VARS_SCOPE 100 

typedef enum {
  Int,
  Char,
  Void
}type;

typedef struct {
  type type;
  char id[64];
  bool isStatic;
  int staticNumber;
  int adresse;
  int offset;
  int lineNumber;
}Variable;

typedef struct Table_des_Symboles_variable_{
  Variable variable;
  struct Table_des_Symboles_variable_ * next;
}Table_des_Symboles_variable;

typedef struct {
  Variable entete;
  Table_des_Symboles_variable * parametres;
  Table_des_Symboles_variable * variable_locale;
  Variable retour;
  char * adresse;
}fonc;


typedef struct Table_des_Symboles_fonc_{
  fonc fonction;
  struct Table_des_Symboles_fonc_ * next;
}Table_des_Symboles_fonc;

typedef struct {
  Table_des_Symboles_variable * table_glob;
  Table_des_Symboles_fonc * table_fonc;
} Table_des_Symboles;



int testf(Node * prog, Node ** tmp);
Table_des_Symboles * createGlobTable(Node * prog);
void remplirTableFonctions(Table_des_Symboles *table, Node *prog);
void verifierSemantique(Table_des_Symboles *table);
void printFunctionTable(Table_des_Symboles *table);
void printGlobalVariablesTable(Table_des_Symboles *table);
void writeOnAnonymous(Node * prog, FILE * fichier, Table_des_Symboles * table);
void freeTableDesSymboles(Table_des_Symboles *table);