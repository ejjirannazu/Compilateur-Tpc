/* tree.h */
#ifndef TREE_H
#define TREE_H

#include <stdbool.h>

extern int cptchar;
extern int cptligne;
void yyerror(const char *s);
int yylex();
extern int lineno;
extern int cptligne;

typedef enum {
    Prog,
    DeclVarsGlob,
    DeclFoncts,
    DeclFonct,
    EnTeteFonct,
    Corps,
    SuiteInstr,
    Instr,
    Exp,
    TB,
    FB,
    M,
    E,
    T,
    F,
    Arguments,
    ListExp,
    Parametres,
    ListTypVar,
    DeclVars,
    Declarateurs,
    num_mm,
    character_mm,
    ident_mm,
    type_mm,
    void_mm,
    static_mm,
    if_mm,
    else_mm,
    while_mm,
    return_mm,
    or_mm,
    and_mm,
    eq_mm,
    order_mm,
    divstar_mm,
    addsub_mm,
    not_mm,
    egale_mm
} label_t;


typedef struct Node {
  label_t label;
  struct Node *firstChild, *nextSibling, *parent;
  int lineno;
  char byte;
  int num;
  char ident[64];
  char comp[3];
} Node;

Node *makeNode(label_t label);
Node *makeNode2(label_t label, char byte, int num, char * ident, char * comp);
void addSibling(Node *node, Node *sibling);
void addChild(Node *parent, Node *child);
void deleteTree(Node*node);
void printTree(Node *node);



#define FIRSTCHILD(node) node->firstChild
#define SECONDCHILD(node) node->firstChild->nextSibling
#define THIRDCHILD(node) node->firstChild->nextSibling->nextSibling

#endif