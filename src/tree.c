#include "tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>


static const char *StringFromLabel[] = {
    "Prog",
    "DeclVarsGlob",
    "DeclFoncts",
    "DeclFonct",
    "EnTeteFonct",
    "Corps",
    "SuiteInstr",
    "Instr",
    "Exp",
    "TB",
    "FB",
    "M",
    "E",
    "T",
    "F",
    "Arguments",
    "ListExp",
    "Parametres",
    "ListTypVar",
    "DeclVars",
    "Declarateurs",
    "num_mm",         // pour NUM token
    "character_mm",   // pour CHARACTER token
    "ident_mm",       // pour IDENT token
    "type_mm",        // pour TYPE token
    "void_mm",        // pour VOID token
    "static_mm",      // pour STATIC token
    "if_mm",          // pour IF token
    "else_mm",        // pour ELSE token
    "while_mm",       // pour WHILE token
    "return_mm",      // pour RETURN token
    "or_mm",          // pour opérateur OR
    "and_mm",         // pour opérateur AND
    "eq_mm",          // pour opérateur EQ
    "order_mm",       // pour opérateur ORDER
    "divstar_mm",     // pour opérateurs DIV et STAR
    "addsub_mm",       // pour opérateurs ADD et SUB
    "not_mm",
    "egale_mm"
};


Node *makeNode(label_t label) {
  Node *node = malloc(sizeof(Node));
  if (!node) {
    printf("Run out of memory\n");
    exit(1);
  }
  node->label = label;
  node->byte = '\0';
  node->num = 0;
  node->ident[0] = '\0';
  node->comp[0] = '\0';
  node->firstChild = NULL;
  node->nextSibling = NULL;
  node->lineno= cptligne;
  return node;
}


Node *makeNode2(label_t label, char byte, int num, char * ident, char * comp) {
  Node *node = malloc(sizeof(Node));
  if (!node) {
    printf("Run out of memory\n");
    exit(1);
  }
  node->label = label;
  node->byte = byte;
  node->num = num;
  strcpy(node->ident,ident);
  strcpy(node->comp, comp);
  node-> firstChild = NULL;
  node->nextSibling = NULL;
  node->lineno= cptligne;
  return node;
}

void addSibling(Node *node, Node *sibling) {
  Node *curr = node;
  while (curr->nextSibling != NULL) {
    curr = curr->nextSibling;
  }
  curr->nextSibling = sibling;
}

void addChild(Node *parent, Node *child) {
  if (parent->firstChild == NULL) {
    parent->firstChild = child;
  }
  else {
    addSibling(parent->firstChild, child);
  }
}

void deleteTree(Node *node) {
    if (!node) {
      printf("tetsuuqsjdpkqd\n");
      return;
    }
    deleteTree(node->firstChild);
    deleteTree(node->nextSibling);

    printf("Freeing node: %s\n", node->ident); // ou autre champ pertinent
    free(node);
}



void printTree(Node *node) {
  static bool rightmost[128]; // tells if node is rightmost sibling
  static int depth = 0;       // depth of current node
  for (int i = 1; i < depth; i++) { // 2502 = vertical line
    printf(rightmost[i] ? "    " : "\u2502   ");
  }
  if (depth > 0) { // 2514 = L form; 2500 = horizontal line; 251c = vertical line and right horiz 
    printf(rightmost[depth] ? "\u2514\u2500\u2500 " : "\u251c\u2500\u2500 ");
  }

  if(strcmp(StringFromLabel[node->label], "character_mm") == 0){
    printf("%c", node->byte);
  }else if(strcmp(StringFromLabel[node->label], "num_mm") == 0){
    printf("%d", node->num);
  }else if(strcmp(StringFromLabel[node->label], "type_mm") == 0 || strcmp(StringFromLabel[node->label], "void_mm") == 0 ||strcmp(StringFromLabel[node->label], "static_mm") == 0 ||strcmp(StringFromLabel[node->label], "if_mm") == 0 ||strcmp(StringFromLabel[node->label], "else_mm") == 0 ||strcmp(StringFromLabel[node->label], "while_mm") == 0 ||strcmp(StringFromLabel[node->label], "return_mm") == 0 ||strcmp(StringFromLabel[node->label], "ident_mm") == 0){
     printf("%s", node->ident);
  }else if(strcmp(StringFromLabel[node->label], "or_mm") == 0 || strcmp(StringFromLabel[node->label], "and_mm") == 0 ||strcmp(StringFromLabel[node->label], "eq_mm") == 0 ||strcmp(StringFromLabel[node->label], "order_mm") == 0 ||strcmp(StringFromLabel[node->label], "addsub_mm") == 0 ||strcmp(StringFromLabel[node->label], "divstar_mm") == 0 ||strcmp(StringFromLabel[node->label], "egale_mm") == 0 ||strcmp(StringFromLabel[node->label], "not_mm") == 0){
    printf("%s", node->comp);
  }else{
    printf("%s", StringFromLabel[node->label]);
  }



  printf("\n");
  depth++;
  for (Node *child = node->firstChild; child != NULL; child = child->nextSibling) {
    rightmost[depth] = (child->nextSibling) ? false : true;
    printTree(child);
  }
  depth--;
}

void yyerror(const char *s) {
    fprintf(stderr, "Erreur : %s à la ligne %d au caractère %d\n", s, cptligne, cptchar);
}

