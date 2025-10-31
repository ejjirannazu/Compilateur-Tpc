%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../src/tree.h"

Node * prog;
%}

%start Prog

%union {
    Node* node;
    char byte;
    int num;
    char ident[64];
    char comp[3];
}

%token <ident> TYPE VOID STATIC IF ELSE WHILE RETURN IDENT
%token <byte> CHARACTER
%token <num> NUM
%token <comp> OR AND EQ ORDER ADDSUB DIVSTAR NOT EGALE
%precedence NOELSE 
%precedence ELSE 
%type <node> Prog DeclFoncts DeclFonct EnTeteFonct Corps SuiteInstr Instr Exp TB FB M E T F Arguments ListExp Parametres ListTypVar DeclVars Declarateurs DeclVarsGlob

%%

Prog: DeclVarsGlob DeclFoncts { $$ = $1; Node * declfoncts = $2; prog = makeNode(Prog); addChild(prog, $$); addChild(prog, declfoncts);  }

DeclVarsGlob:
        DeclVarsGlob TYPE Declarateurs ';'                              { if($1) {$$ = $1; Node * type = makeNode2(type_mm,'\0', 0, $2, "NUL"); addChild($$, type); addChild(type, $3);} else {$$ = makeNode(DeclVarsGlob); Node * type = makeNode2(type_mm,'\0', 0, $2, "NUL"); addChild($$, type); addChild(type, $3);} }
    |                                                                   { $$ = NULL; }
    ;


DeclVars:
        DeclVars TYPE Declarateurs ';'                                  { if($1) { $$ = $1; Node * type = makeNode2(type_mm,'\0', 0, $2, "NUL"); addChild($$, type); addChild(type, $3);} else{$$ = makeNode(DeclVars); Node * type = makeNode2(type_mm,'\0', 0, $2, "NUL");; addChild($$, type); addChild(type, $3);} }
    |   DeclVars STATIC TYPE Declarateurs ';'                           { if($1) { $$ = $1; Node * staticc = makeNode2(static_mm,'\0', 0, $2, "NUL"); Node * type = makeNode2(type_mm,'\0', 0, $3, "NUL"); addChild(staticc, type); addChild(type, $4); addChild($$, staticc);} else {$$ = makeNode(DeclVars); Node * staticc = makeNode2(static_mm,'\0', 0, $2, "NUL"); Node * type = makeNode2(type_mm,'\0', 0, $3, "NUL"); addChild(staticc, type); addChild(type, $4); addChild($$, staticc);} }
    |                                                                   { $$ = NULL; }
    ;


Declarateurs:
       Declarateurs ',' IDENT   { $$ = $1; addSibling($$, makeNode2(ident_mm,'\0', 0, $3, "NUL")); }
    |  IDENT                    { $$ = makeNode2(ident_mm,'\0', 0, $1, "NUL"); }
    ;

DeclFoncts:
       DeclFoncts DeclFonct   { $$ = $1; addChild($$, $2); }
    |  DeclFonct            { $$ = makeNode(DeclFoncts); addChild($$, $1); }
    ;

DeclFonct:
       EnTeteFonct Corps    { $$ = makeNode(DeclFonct); addChild($$, $1); addChild($$, $2); }
    ;

EnTeteFonct:
       TYPE IDENT '(' Parametres ')'  { $$ = makeNode(EnTeteFonct); Node * type = makeNode2(type_mm, '\0', 0, $1, "NUL"); addChild($$, type); addChild(type, makeNode2(ident_mm,'\0', 0, $2, "NUL")); addChild($$, $4); }
    |  VOID IDENT '(' Parametres ')'  { $$ = makeNode(EnTeteFonct); Node * type = makeNode2(void_mm, '\0', 0, $1, "NUL"); addChild($$, type); addChild(type, makeNode2(ident_mm,'\0', 0, $2, "NUL")); addChild($$, $4); }
    ;

Parametres:
       VOID                   { $$ = makeNode(Parametres); addChild($$, makeNode2(void_mm, '\0', 0, $1, "NUL"));}
    |  ListTypVar             { $$ = makeNode(Parametres); addChild($$, $1); }
    ;

ListTypVar:
       ListTypVar ',' TYPE IDENT  { $$ = $1; Node * type = makeNode2(type_mm, '\0', 0, $3, "NUL"); addSibling($$, type); addChild(type, makeNode2(ident_mm,'\0', 0, $4, "NUL")); }
    |  TYPE IDENT                 { $$ = makeNode2(type_mm, '\0', 0, $1, "NUL"); addChild($$, makeNode2(ident_mm,'\0', 0, $2, "NUL")); }
    ;

Corps: 
      '{' DeclVars SuiteInstr '}' { $$ = makeNode(Corps); addChild($$, $2); addChild($$, $3); }
    ;

SuiteInstr:
        SuiteInstr Instr       { if($1){ $$ = $1;  addChild($$, $2);} else {$$ = makeNode(SuiteInstr); addChild($$, $2);}   }
    |                          { $$ = NULL; }
    ;

Instr:
       IDENT EGALE Exp ';'        { $$ = makeNode2(egale_mm, '\0', 0, "NUL", $2); Node * node = makeNode2(ident_mm,'\0', 0, $1, "NUL"); addChild($$, node); addSibling(node, $3); }
    |  IF '(' Exp ')' Instr %prec NOELSE { $$ = makeNode2(if_mm, '\0', 0, $1, "NUL"); addChild($$, $3); addChild($$, $5); }
    |  IF '(' Exp ')' Instr ELSE Instr %prec ELSE { $$ = makeNode2(if_mm, '\0', 0, $1, "NUL"); addChild($$, $3); addChild($$, $5); Node* else_node = makeNode2(else_mm, '\0', 0, $6, "NUL") ;addSibling($$, else_node);  addChild(else_node, $7); }
    |  WHILE '(' Exp ')' Instr  { $$ = makeNode2(while_mm, '\0', 0, $1, "NUL");; addChild($$, $3); addChild($$, $5); }
    |  IDENT '(' Arguments  ')' ';'  { $$ = makeNode2(ident_mm,'\0', 0, $1, "FON"); addChild($$, $3); }
    |  RETURN Exp ';'           { $$ = makeNode2(return_mm,'\0', 0, $1, "NUL"); addChild($$, $2); }
    |  RETURN ';'                { $$ = makeNode2(return_mm,'\0', 0, $1, "NUL"); }
    |  '{' SuiteInstr '}'       { $$ = $2; }
    |  ';'                         { $$ = NULL; }
    ;

Exp :  Exp OR TB               { $$ = makeNode2(or_mm, '\0', 0, "NUL", $2); Node * node = $1; addChild($$, $1); addSibling(node, $3); }
    |  TB                         { $$ = $1; }
    ;

TB  :  TB AND FB               { $$ = makeNode2(and_mm, '\0', 0, "NUL", $2); Node * node = $1; addChild($$, $1); addSibling(node, $3); }
    |  FB                         { $$ = $1; }
    ;

FB  :  FB EQ M                 { $$ = makeNode2(eq_mm, '\0', 0, "NUL", $2); Node * node = $1; addChild($$, $1); addSibling(node, $3); }
    |  M                          { $$ = $1; }
    ;

M   :  M ORDER E               { $$ = makeNode2(order_mm, '\0', 0, "NUL", $2); Node * node = $1; addChild($$, $1); addSibling(node, $3); }
    |  E                          { $$ = $1; }
    ;

E   :  E ADDSUB T              { $$ = makeNode2(addsub_mm, '\0', 0, "NUL", $2); Node * node = $1; addChild($$, $1); addSibling(node, $3); }
    |  T                          { $$ = $1; }
    ;

T   :  T DIVSTAR F             { $$ =  makeNode2(divstar_mm, '\0', 0, "NUL", $2); Node * node = $1; addChild($$, $1); addSibling(node, $3); }
    |  F                       { $$ = $1; }
    ;

F   :  ADDSUB F                { $$ = makeNode2(addsub_mm, '\0', 0, "NUL", $1); addChild($$, $2); }
    |  NOT F                   { $$ = makeNode2(not_mm, '\0', 0, "NUL", $1); addChild($$, $2); }
    |  '(' Exp ')'             { $$ = $2; }
    |  NUM                     { $$ = makeNode2(num_mm, '\0', $1, "NUL", "NUL"); }
    |  CHARACTER               { $$ = makeNode2(character_mm, $1, 0, "NUL", "NUL"); }
    |  IDENT                   { $$ = makeNode2(ident_mm,'\0', 0, $1, "NUL"); }
    |  IDENT '(' Arguments ')' { $$ = makeNode2(ident_mm,'\0', 0, $1, "FON"); addChild($$, $3); }
    ;

Arguments:
       ListExp                 { $$ = $1; }
       |                        { $$ = NULL; }
    ;

ListExp:
       ListExp ',' Exp         { $$ = $1; addSibling($$, $3);}
    |  Exp                     { $$ = $1; }
    ;

%%