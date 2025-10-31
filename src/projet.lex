%{
#include "../src/tree.h"
#include "../obj/tpbison.tab.h"
int lineno=1;
int cptligne = 1;
int cptchar = 0;
extern YYSTYPE yylval;
%}

%option noinput
%option nounput
%x COMM

%%

"/*"        { BEGIN COMM;};
"//".*      

"int"              { cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1); return TYPE; }
"char"             { cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1); return TYPE; }
"void"             { cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1); return VOID; }
"static"           { cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1);  return STATIC; }
"if"               { cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1);  return IF; }
"else"             { cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1);  return ELSE; }
"while"            { cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1);  return WHILE; }
"return"           { cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1); return RETURN; }

[0-9]+             { cptchar+=yyleng; yylval.num = atoi(yytext); return NUM; }

\'(\\.|[^\\'])\' {
    cptchar++;
    if (yytext[1] == '\\') {
        switch (yytext[2]) {
            case 'n': yylval.byte = '\n'; break;
            case 't': yylval.byte = '\t'; break;
            case 'r': yylval.byte = '\r'; break;
            case 'b': yylval.byte = '\b'; break;
            case 'f': yylval.byte = '\f'; break;
            case 'v': yylval.byte = '\v'; break;
            case '\\': yylval.byte = '\\'; break;
            case '\'': yylval.byte = '\''; break;
            case '\"': yylval.byte = '\"'; break;
            case '0': yylval.byte = '\0'; break;
            default:
                // Si c'est une séquence inconnue genre \z -> la stocker telle quelle
                yylval.byte = yytext[2];
                break;
        }
    } else {
        yylval.byte = yytext[1];
    }
    return CHARACTER;
}



[a-zA-Z_][a-zA-Z0-9_]* {cptchar+=yyleng; strncpy(yylval.ident, yytext, sizeof(yylval.ident) - 1);  return IDENT; }

"||"               { cptchar+=yyleng; strncpy(yylval.comp, yytext, sizeof(yylval.comp) - 1);  return OR; }
"&&"               { cptchar+=yyleng; strncpy(yylval.comp, yytext, sizeof(yylval.comp) - 1);  return AND; }
"=="|"!="          { cptchar+=yyleng; strncpy(yylval.comp, yytext, sizeof(yylval.comp)); return EQ; }
"<"|">"            { cptchar++; strncpy(yylval.comp, yytext, sizeof(yylval.comp) - 1); return ORDER; }
"<="|">="          { cptchar+=yyleng; strncpy(yylval.comp, yytext, sizeof(yylval.comp)); return ORDER; }
"+"|"-"            { cptchar++; strncpy(yylval.comp, yytext, sizeof(yylval.comp) - 1); return ADDSUB; }
"*"|"/"|"%"        { cptchar++; strncpy(yylval.comp, yytext, sizeof(yylval.comp) - 1); return DIVSTAR; }
"="                { cptchar++; strncpy(yylval.comp, yytext, sizeof(yylval.comp) - 1);  return EGALE; }
"!"                { cptchar++; strncpy(yylval.comp, yytext, sizeof(yylval.comp) - 1); return NOT; }
"("                { cptchar++; return '('; }
")"                { cptchar++; return ')'; }
"{"                { cptchar++; return '{'; }
"}"                { cptchar++; return '}'; }
","                { cptchar++; return ','; }
";"                { cptchar++; return ';'; }

[\n]              { cptligne++; cptchar = 0; }

<COMM>"*/"  { BEGIN(INITIAL); }  // Fin du commentaire 
<COMM>.     ;                    // Ignore tous dans les commentaires
<COMM>\n    { cptligne++; }     // Compte les nouvelles lignes dans les commentaires 

[ \t\r]+    { cptchar+=yyleng; }



.                  { fprintf(stderr, "Erreur lexicale : caractère inconnu '%s' (code: %d) à la ligne %d\n", yytext, yytext[0], cptligne); return -1; }


%%

