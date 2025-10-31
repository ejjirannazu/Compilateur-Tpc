#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "table_symbole.h"
#define MAX_VARS 128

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
    "num_mm",        
    "character_mm",   
    "ident_mm",      
    "type_mm",       
    "void_mm",       
    "static_mm",     
    "if_mm",        
    "else_mm",      
    "while_mm",     
    "return_mm",  
    "or_mm",         
    "and_mm",       
    "eq_mm",        
    "order_mm",       
    "divstar_mm",     
    "addsub_mm",       
    "not_mm",
    "egale_mm"
};

void freeVariableList(Table_des_Symboles_variable *list) {
    while (list) {
        Table_des_Symboles_variable *temp = list;
        list = list->next;
        free(temp);
    }
}

void freeFonction(fonc *f) {
    if (!f) return;
    freeVariableList(f->parametres);
    freeVariableList(f->variable_locale);
    if (f->adresse) {
        free(f->adresse);
    }
}

void freeFunctionTable(Table_des_Symboles_fonc *list) {
    while (list) {
        Table_des_Symboles_fonc *temp = list;
        list = list->next;
        freeFonction(&(temp->fonction));
        free(temp);
    }
}

void freeTableDesSymboles(Table_des_Symboles *table) {
    if (!table) return;
    freeVariableList(table->table_glob);
    freeFunctionTable(table->table_fonc);
    free(table);
}

Table_des_Symboles_variable* chercherVariable(Table_des_Symboles *table, fonc *fonction, char *ident) {
    Table_des_Symboles_variable *param = fonction->parametres;
    while (param != NULL) {
        if (strcmp(param->variable.id, ident) == 0)
            return param;
        param = param->next;
    }
    Table_des_Symboles_variable *local = fonction->variable_locale;
    while (local != NULL) {
        if (strcmp(local->variable.id, ident) == 0)
            return local;
        local = local->next;
    }
    Table_des_Symboles_variable *global = table->table_glob;
    while (global != NULL) {
        if (strcmp(global->variable.id, ident) == 0)
            return global;
        global = global->next;
    }
    return NULL;
}

int evaluerTypeExpression(Table_des_Symboles *table, fonc *fonction, Node *expr) {
    if (!expr) return 4;
    if (expr->label == num_mm) {
        return 0;
    }
    if (expr->label == character_mm) {
        return 1;
    }
    if (expr->label == void_mm) {
        return 2;
    }
    if (expr->label == ident_mm) {
        
        Table_des_Symboles_fonc *f = table->table_fonc;
        while (f && strcmp(f->fonction.entete.id, expr->ident) != 0) {
            f = f->next;
        }
        if (f) {
            if (f->fonction.entete.type == Int) return 0;
            if (f->fonction.entete.type == Char) return 1;
            if (f->fonction.entete.type == Void) return 2;
        }
        Table_des_Symboles_variable *var = chercherVariable(table, fonction, expr->ident);
        if (var) {
            if (var->variable.type == Int) return 0;
            if (var->variable.type == Char) return 1;
            if (var->variable.type == Void) return 2;
        }
    }
    if (expr->label == addsub_mm) {
        if (expr->firstChild && expr->firstChild->nextSibling) {
            int gauche = evaluerTypeExpression(table, fonction, expr->firstChild);
            int droite = evaluerTypeExpression(table, fonction, expr->firstChild->nextSibling);
            if (gauche == 0 || droite == 0)
                return 0;
            if (gauche == 1 && droite == 1)
                return 1;
            if (gauche == 2 || droite == 2)
                return 2;
        } else if (expr->firstChild) {
            return evaluerTypeExpression(table, fonction, expr->firstChild);
        }
    }
    
    if (expr->label == divstar_mm) {
        int gauche = evaluerTypeExpression(table, fonction, expr->firstChild);
        int droite = evaluerTypeExpression(table, fonction, expr->firstChild->nextSibling);
        if (gauche == 0 || droite == 0)
            return 0;
        if (gauche == 1 && droite == 1)
            return 1;
        if (gauche == 2 || droite == 2)
            return 2;
    }
    return 3;
}

bool estUneFonction(Table_des_Symboles *table, const char *ident) {
    if (table == NULL || ident == NULL) {
        return false;
    }
    Table_des_Symboles_fonc *current = table->table_fonc;
    while (current != NULL) {
        if (strcmp(current->fonction.entete.id, ident) == 0) {
            return true;
        }
        current = current->next;
    }
    return false;
}

bool fonctionExiste(Table_des_Symboles *table, const char *ident) {
    Table_des_Symboles_fonc *funcTmp = table->table_fonc;
    while (funcTmp != NULL) {
        if (strcmp(funcTmp->fonction.entete.id, ident) == 0) {
            return true;
        }
        funcTmp = funcTmp->next;
    }
    return false;
}

bool variableExiste(Table_des_Symboles *table, fonc *fonction, const char *ident) {
    if (!table || !ident) return false;
    Table_des_Symboles_fonc *func = table->table_fonc;
    while (func) {
        if (strcmp(func->fonction.entete.id, ident) == 0) {
            return true;
        }
        func = func->next;
    }
    if (fonction) {
        Table_des_Symboles_variable *var = fonction->variable_locale;
        while (var) {
            if (strcmp(var->variable.id, ident) == 0) return true;
            var = var->next;
        }
        var = fonction->parametres;
        while (var) {
            if (strcmp(var->variable.id, ident) == 0) return true;
            var = var->next;
        }
    }
    Table_des_Symboles_variable *global_var = table->table_glob;
    while (global_var) {
        if (strcmp(global_var->variable.id, ident) == 0) return false;
        global_var = global_var->next;
    }
    return false;
}

int verifierBooleen(Table_des_Symboles *table, fonc *fonction, Node *node) {
    if (!node) return 0;
    if (strcmp(StringFromLabel[node->label], "if_mm") == 0 || strcmp(StringFromLabel[node->label], "while_mm") == 0 || strcmp(StringFromLabel[node->label], "not_mm") == 0) {
        if (node->firstChild) {
            return verifierBooleen(table, fonction, node->firstChild);
        } else {
            return 0;
        }
    }
    if (strcmp(node->comp, "*") == 0 ||
        strcmp(node->comp, "/") == 0 ||
        strcmp(node->comp, "%") == 0 || 
        strcmp(StringFromLabel[node->label], "or_mm") == 0 ||
        strcmp(StringFromLabel[node->label], "and_mm") == 0 ||
        strcmp(StringFromLabel[node->label], "eq_mm") == 0 ||
        strcmp(StringFromLabel[node->label], "order_mm") == 0) {
        Node *left = node->firstChild;
        Node *right = left ? left->nextSibling : NULL;
        if (!left || !right) return 0;
        int t_left = evaluerTypeExpression(table, fonction, left);
        int t_right = evaluerTypeExpression(table, fonction, right);
        if (t_left == 2 || t_right == 2) {
            return 2;
        }
        return verifierBooleen(table, fonction, left) && verifierBooleen(table, fonction, right);
    }
    if (strcmp(StringFromLabel[node->label], "ident_mm") == 0) {
        if (variableExiste(table, fonction, node->ident)) {
            if (node->num > 0 || node->num < 0) {
                return 1;
            }
            Table_des_Symboles_fonc *foncTmp = table->table_fonc;
            while (foncTmp && strcmp(foncTmp->fonction.entete.id, node->ident) != 0) {
                foncTmp = foncTmp->next;
            }
            if (foncTmp) {
                if (foncTmp->fonction.entete.type == 2) {
                    return 2;
                } else {
                    return 1;
                }
            }
            return 1;
        }
    }
    if (strcmp(StringFromLabel[node->label], "num_mm") == 0 || strcmp(StringFromLabel[node->label], "character_mm") == 0) {
        return 1;
    }
    return 0;
}

int variableUtiliseeCommeFonction(Table_des_Symboles *table, fonc *fonction, Node *node) {
    if (!node) return 0;
    if (node->label == ident_mm && (strcmp(node->comp, "FON") == 0)) {
        if (!fonctionExiste(table, node->ident)) {
            return 1;
        }
    }
    if (variableUtiliseeCommeFonction(table, fonction, node->firstChild)) {
        return 1;
    }
    if (variableUtiliseeCommeFonction(table, fonction, node->nextSibling)) {
        return 1;
    }
    return 0;
}

int verifierUtilisationVariables(Table_des_Symboles *table, fonc *fonction, Node *node) {
    if (!node) return 0;
    static int erreur = 0;
    if (strcmp(StringFromLabel[node->label], "DeclFonct") == 0) {
        Table_des_Symboles_fonc *foncTmp = table->table_fonc;
        if (node->firstChild && node->firstChild->firstChild && node->firstChild->firstChild->firstChild) {
            char *idFonction = node->firstChild->firstChild->firstChild->ident;
            while (foncTmp && strcmp(foncTmp->fonction.entete.id, idFonction) != 0) {
                foncTmp = foncTmp->next;
            }
            if (foncTmp) {
                fonction = &foncTmp->fonction;
            }
        }
    }
    if (strcmp(StringFromLabel[node->label], "SuiteInstr") == 0) {
        if (variableUtiliseeCommeFonction(table, fonction, node)) {
            fprintf(stderr, "Erreur Sémantique : une variable est utilisée comme une fonction à la ligne %d\n", node->lineno);
            erreur = 1;
        }
    }
    if (strcmp(StringFromLabel[node->label], "ident_mm") == 0) {
        static char *varsSimilaire[128];
        static int nbVarsSimilaire = 0;
        int flag = 0;
        for (int i = 0; i < nbVarsSimilaire; i++) {
            if (strcmp(varsSimilaire[i], node->ident) == 0) {
                flag = 1;
                break;
            }
        }
        if (!flag) {
            int trouve = 0;
            Table_des_Symboles_variable *tmp;
            tmp = (fonction ? fonction->variable_locale : NULL);
            while (tmp) {
                if (strcmp(tmp->variable.id, node->ident) == 0) {
                    trouve = 1;
                    break;
                }
                tmp = tmp->next;
            }
            tmp = (fonction ? fonction->parametres : NULL);
            while (!trouve && tmp) {
                if (strcmp(tmp->variable.id, node->ident) == 0) {
                    trouve = 1;
                    break;
                }
                tmp = tmp->next;
            }
            tmp = table->table_glob;
            while (!trouve && tmp) {
                if (strcmp(tmp->variable.id, node->ident) == 0) {
                    trouve = 1;
                    break;
                }
                tmp = tmp->next;
            }
            Table_des_Symboles_fonc *fct = table->table_fonc;
            while (!trouve && fct) {
                if (strcmp(fct->fonction.entete.id, node->ident) == 0) {
                    trouve = 1;
                    break;
                }
                fct = fct->next;
            }
            if (!trouve) {
                fprintf(stderr, "Erreur sémantique : La variable ou fonction '%s' n'est pas définie à la ligne %d\n", node->ident, node->lineno);
                erreur = 1;
                if (nbVarsSimilaire < 128) {
                    varsSimilaire[nbVarsSimilaire] = malloc(strlen(node->ident) + 1);
                    strcpy(varsSimilaire[nbVarsSimilaire], node->ident);
                    nbVarsSimilaire++;
                }
            }
        }
    }
    if (node->firstChild) {
        verifierUtilisationVariables(table, fonction, node->firstChild);
    }
    if (node->nextSibling) {
        verifierUtilisationVariables(table, fonction, node->nextSibling);
    }
    return erreur;
} 


/*
---------------------------------------------------------------
---------------------DEBUT ERREUR SEMANTIQUE--------------------
---------------------------------------------------------------
*/



int verifierMain(Node *node) {
    if (!node) return 0;
    int static mainTrouvee = 0;
    if (strcmp(StringFromLabel[node->label], "DeclFonct") == 0) {
        if (node->firstChild && strcmp(StringFromLabel[node->firstChild->label], "EnTeteFonct") == 0) {
            if (node->firstChild->firstChild  && strcmp(node->firstChild->firstChild->ident, "int") == 0) {
                if (node->firstChild->firstChild->firstChild  && strcmp(node->firstChild->firstChild->firstChild->ident, "main") == 0) mainTrouvee = 1;
            }
        }
    }
    if (node->firstChild) {
        if (verifierMain(node->firstChild)) mainTrouvee = 1;
    }
    if (node->nextSibling) {
        if (verifierMain(node->nextSibling)) mainTrouvee = 1;
    }
    return mainTrouvee;
}

int verifierErreurSemantique(Table_des_Symboles *table, fonc *fonction, Node *node) {
    
    if (!node) return 0;
    if (!fonction) return 0;
    int erreur = 0;
    if (strcmp(StringFromLabel[node->label], "DeclFonct") == 0) {
        Table_des_Symboles_fonc *foncTmp = table->table_fonc;
        char *idFonction = node->firstChild->firstChild->firstChild->ident;
        while (foncTmp && strcmp(foncTmp->fonction.entete.id, idFonction) != 0) {
            foncTmp = foncTmp->next;
        }
        fonction = &(foncTmp->fonction);
    }


    if (node->label == divstar_mm && strcmp(node->comp, "/") == 0) {
        Node *droit = node->firstChild ? node->firstChild->nextSibling : NULL;
        if (droit && droit->label == num_mm && droit->num == 0) {
            fprintf(stderr, "Erreur sémantique : Division par zéro à la ligne %d\n", node->lineno);
            erreur = 1;
        }
    }

    if (strcmp(StringFromLabel[node->label], "DeclFonct") == 0) {
    Table_des_Symboles_fonc *foncTmp = table->table_fonc;
    char *idFonctionCourante = node->firstChild->firstChild->firstChild->ident;
    while (foncTmp && strcmp(foncTmp->fonction.entete.id, idFonctionCourante) != 0) {
        foncTmp = foncTmp->next;
    }
    if (foncTmp) {
        Table_des_Symboles_variable *params = foncTmp->fonction.parametres;
        Table_des_Symboles_variable *vars = foncTmp->fonction.variable_locale;
        while (params) {
            Table_des_Symboles_variable *varCheck = vars;
            while (varCheck) {
                if (strcmp(params->variable.id, varCheck->variable.id) == 0) {
                    fprintf(stderr, "Erreur sémantique : Le paramètre '%s' de la fonction '%s' entre en conflit avec une variable locale à la ligne %d\n",
                            params->variable.id, foncTmp->fonction.entete.id, varCheck->variable.lineNumber);
                    erreur = 1;
                }
                varCheck = varCheck->next;
            }
            params = params->next;
        }
        vars = foncTmp->fonction.variable_locale;
        while (vars) {
            Table_des_Symboles_variable *other = vars->next;
            
            while (other) {
                if (strcmp(vars->variable.id, other->variable.id) == 0) {
                    fprintf(stderr, "Erreur sémantique : Deux variables locales portent le même nom '%s' dans la fonction '%s' (lignes %d et %d)\n",
                            vars->variable.id, foncTmp->fonction.entete.id, vars->variable.lineNumber, other->variable.lineNumber);
                    erreur = 1; 
                }
                other = other->next;
            }
            vars = vars->next;
        }
        Table_des_Symboles_variable *globalVar = table->table_glob;
        while (globalVar) {
            Table_des_Symboles_fonc *fCheck = table->table_fonc;
            while (fCheck) {
                if (strcmp(globalVar->variable.id, fCheck->fonction.entete.id) == 0) {
                    fprintf(stderr, "Erreur sémantique : Le nom global '%s' est utilisé à la fois comme fonction et comme variable (ligne %d)\n",
                            globalVar->variable.id, globalVar->variable.lineNumber);
                    erreur = 1;
                }
                fCheck = fCheck->next;
                }
            globalVar = globalVar->next;
            }
        fonction = &(foncTmp->fonction);
        }
    }
    
    if (node->label == ident_mm && fonctionExiste(table, node->ident)) {
        char *id = node->ident;
        Table_des_Symboles_fonc *f = table->table_fonc;
        while (f && strcmp(f->fonction.entete.id, id) != 0) {
            f = f->next;
        }
        if (f) {
            if (node->parent && (node->parent->label != type_mm && node->parent->label != void_mm)) {
                Table_des_Symboles_variable *paramFonc = f->fonction.parametres;
                Node *args = node->firstChild;
                int index = 1;
                int paramCount = 0;
                int argCount = 0;

                Table_des_Symboles_variable *paramTmp = paramFonc;
                while (paramTmp) {
                    paramCount++;
                    paramTmp = paramTmp->next;
                }

                Node *argTmp = args;
                while (argTmp) {
                    argCount++;
                    argTmp = argTmp->nextSibling;
                }

                if (paramCount != argCount) {
                    fprintf(stderr, "Erreur sémantique : Mauvais nombre de paramètres lors de l'appel à '%s' à la ligne %d\n",
                            f->fonction.entete.id, node->lineno);
                    erreur = 1;
                }
                else {
                    while (paramFonc && args) {
                        int typeExpr = evaluerTypeExpression(table, fonction, args);
                        if (paramFonc->variable.type != typeExpr) {
                            
                            if ((paramFonc->variable.type == Int && typeExpr == 1) || (paramFonc->variable.type == Char && typeExpr == 0)
                            || (paramFonc->variable.type == Int && typeExpr == 3) || (paramFonc->variable.type == Char && typeExpr == 3)) { 
                                fprintf(stderr, "Warning : Type différent pour le paramètre %d lors de l'appel à '%s' à la ligne %d (int vs char)\n",
                                        index, f->fonction.entete.id, node->lineno);
                            } else {
                                fprintf(stderr, "Erreur sémantique : Mauvais type pour le paramètre %d lors de l'appel à '%s' à la ligne %d\n",
                                        index, f->fonction.entete.id, node->lineno);
                                erreur = 1;
                            }
                        }
                        paramFonc = paramFonc->next;
                        args = args->nextSibling;
                        index++;
                    }
                }
            }
        }
    }

    if (strcmp(StringFromLabel[node->label], "return_mm") == 0) {
        int type_retour_expr = -1;
        if (node->firstChild) {
            type_retour_expr = evaluerTypeExpression(table, fonction, node->firstChild);
        }
        if (fonction->entete.type == Void) {
            if (node->firstChild) {
                fprintf(stderr, "Erreur sémantique : La fonction '%s' est de type void mais retourne une valeur à la ligne %d\n",
                        fonction->entete.id, node->lineno);
                erreur = 1;
            }
        } else if (fonction->entete.type == Char && type_retour_expr == 0) {
            fprintf(stderr, "Warning : La fonction '%s' retourne un type qui ne correpond pas (ligne %d)\n",fonction->entete.id, node->lineno);
        }
        else if ((fonction->entete.type == Char && type_retour_expr == 2) || (fonction->entete.type == Char && type_retour_expr == -1)){
            fprintf(stderr, "Erreur sémantique : La fonction '%s' retourne un void %d\n",fonction->entete.id, node->lineno);
            erreur = 1;
        }
        else if ((fonction->entete.type == Int && type_retour_expr == 2) || (fonction->entete.type == Int && type_retour_expr == -1)){
            fprintf(stderr, "Erreur sémantique : La fonction '%s' retourne un void %d\n",fonction->entete.id, node->lineno);
            erreur = 1;
        }
    }
    
    if ((strcmp(StringFromLabel[node->label], "if_mm") == 0) || (strcmp(StringFromLabel[node->label], "while_mm") == 0)){
        if(verifierBooleen(table, fonction, node->firstChild) == 0){
            fprintf(stderr, "Warning : La condition du if ou du while n'est pas un booléen à la ligne %d\n",node->lineno);
        }
        if(verifierBooleen(table, fonction, node->firstChild) == 2){
            fprintf(stderr, "Erreur sémantique : La condition du if ou du while est un void à la ligne %d\n",node->lineno);
            erreur = 1;
        }
    }

    if (node->firstChild) {
        if (verifierErreurSemantique(table, fonction, node->firstChild)) erreur = 1;
    }
    if (node->nextSibling) {
        if (verifierErreurSemantique(table, fonction, node->nextSibling)) erreur = 1;
    }
    return erreur;
} 




void exitErreurSemantique(Table_des_Symboles *table, fonc *fonction, Node *node){
    if (!verifierMain(node)) {
        fprintf(stderr, "Erreur sémantique : La fonction 'main' doit exister et avoir int comme type de retour\n");
        exit(2);
    }
    
    if (verifierErreurSemantique(table, fonction, node)) {
        exit(2);
    }
    
}


/*
---------------------------------------------------------------
----------------------FIN ERREUR SEMANTIQUE--------------------
---------------------------------------------------------------
*/


void remplirTableGLob(Table_des_Symboles *Table, Node *declVarsGlob) {
	if(declVarsGlob == NULL || declVarsGlob->label != DeclVarsGlob) return;
    if(declVarsGlob->firstChild == NULL) return;
    int adresseBase = 0;
    Node *typeNode = declVarsGlob->firstChild;
    while(typeNode != NULL){
        Node *varNode = typeNode->firstChild;
        while(varNode != NULL){
            Table_des_Symboles_variable *newVar = malloc(sizeof(Table_des_Symboles_variable));
            newVar->next = Table->table_glob;
            Table->table_glob = newVar;
            if(strcmp(typeNode->ident, "int") == 0){
                newVar->variable.type = Int;
                newVar->variable.adresse = adresseBase;
                adresseBase += 4; 
            }else{
                newVar->variable.type = Char;
                newVar->variable.adresse = adresseBase; 
                adresseBase += 1; 
            }
            strcpy(newVar->variable.id, varNode->ident);
            newVar->variable.isStatic = false;
            newVar->variable.lineNumber = varNode->lineno;
            varNode = varNode->nextSibling;
        }
        typeNode = typeNode->nextSibling;
    }
}

Table_des_Symboles * createGlobTable(Node * prog){
	Table_des_Symboles * Table = malloc(sizeof(Table_des_Symboles));
	if(Table == NULL) return NULL;
	remplirTableGLob(Table, prog->firstChild);
	remplirTableFonctions(Table, prog);
	return Table;
}

void remplirTableParametres(Table_des_Symboles *table, Table_des_Symboles_variable **paramList, Node *params) {
    if (!table || !paramList || !params || params->label != Parametres || !params->firstChild)
        return;
    Node *paramNode = params->firstChild;
    int offset = 0;
    if (paramNode->label == void_mm && paramNode->nextSibling == NULL) return;
    while (paramNode != NULL) {
        if (!paramNode->firstChild) {
            fprintf(stderr, "Erreur sémantique : paramètre mal formé (ligne inconnue)\n");
            exit(2);
        }
        const char *ident = paramNode->firstChild->ident;
        int lineno = paramNode->firstChild->lineno;
        for (Table_des_Symboles_fonc *f = table->table_fonc; f != NULL; f = f->next) {
            if (strcmp(f->fonction.entete.id, ident) == 0) {
                fprintf(stderr, "Erreur sémantique : le paramètre '%s' redéfinit une fonction à la ligne %d\n", ident, lineno);
                exit(2);
            }
        }
        for (Table_des_Symboles_variable *v = table->table_glob; v != NULL; v = v->next) {
            if (strcmp(v->variable.id, ident) == 0) {
                fprintf(stderr, "Erreur sémantique : le paramètre '%s' redéfinit une variable globale à la ligne %d\n", ident, lineno);
                exit(2);
            }
        }
        Table_des_Symboles_variable *newParam = malloc(sizeof(Table_des_Symboles_variable));
        if (!newParam) {
            fprintf(stderr, "Erreur mémoire : impossible d'allouer un nouveau paramètre\n");
            exit(1);
        }
        newParam->next = *paramList;
        *paramList = newParam;
        if (strcmp(paramNode->ident, "int") == 0) {
            newParam->variable.type = Int;
        } else if (strcmp(paramNode->ident, "char") == 0) {
            newParam->variable.type = Char;
        } else {
            fprintf(stderr, "Erreur sémantique : type inconnu pour le paramètre '%s' à la ligne %d\n", ident, lineno);
            free(newParam);
            exit(2);
        }
        newParam->variable.offset = offset;
        offset++;
        strcpy(newParam->variable.id, ident);
        newParam->variable.isStatic = false;
        newParam->variable.lineNumber = lineno;
        paramNode = paramNode->nextSibling;
    }
}

void remplirTableLocales(Table_des_Symboles *table, fonc *fonction, Node *corps) {
    Node *declVars = corps->firstChild;
    if(declVars == NULL || declVars->label != DeclVars) return;
    Node *varTypeNode = declVars->firstChild;
    Node * staticNode;
    static int cpt = 0;
    while(varTypeNode != NULL){
        bool isStatic = false;
        int tempint = -1;
        if(varTypeNode->label == static_mm){
            isStatic = true;
            staticNode = varTypeNode;
            varTypeNode = varTypeNode->firstChild;
            tempint = cpt;
            cpt ++;
        }
        type varType = (varTypeNode->label == type_mm && strcmp(varTypeNode->ident, "int") == 0) ? Int : Char;
        Node *varNode = varTypeNode->firstChild;
        while(varNode != NULL){
            Table_des_Symboles_variable *newVar = malloc(sizeof(Table_des_Symboles_variable));
            newVar->next = fonction->variable_locale;
            newVar->variable.staticNumber = tempint; 
            fonction->variable_locale = newVar;
            newVar->variable.type = varType;
            newVar->variable.isStatic = isStatic;
            newVar->variable.lineNumber = varNode->lineno;
            strcpy(newVar->variable.id, varNode->ident);
            varNode = varNode->nextSibling;
        }
        varTypeNode = isStatic ? staticNode->nextSibling : varTypeNode->nextSibling;
    }
}

bool verifierExistenceVariable(Table_des_Symboles *table, fonc *fonction, const char *nomVar) {
    Table_des_Symboles_variable *current = fonction->variable_locale;
    while (current != NULL) {
        if (strcmp(current->variable.id, nomVar) == 0) {
            return true;
        }
        current = current->next;
    }
    current = fonction->parametres;
    while (current != NULL) {
        if (strcmp(current->variable.id, nomVar) == 0) {
            return true;
        }
        current = current->next;
    }
    current = table->table_glob;
    while (current != NULL) {
        if (strcmp(current->variable.id, nomVar) == 0) {
            return true;
        }
        current = current->next;
    }
    return false;
}



void verifierCompatibilitéType(Table_des_Symboles *table, fonc *fonction, Node *node) {
    if (!node) return;
    if (!fonction) return;
    if (strcmp(StringFromLabel[node->label], "DeclFonct") == 0) {
        Table_des_Symboles_fonc *foncTmp = table->table_fonc;
        char *idFonction = node->firstChild->firstChild->firstChild->ident;
        while (foncTmp && strcmp(foncTmp->fonction.entete.id, idFonction) != 0) {
            foncTmp = foncTmp->next;
        }
        fonction = &(foncTmp->fonction);
    }
    if (strcmp(StringFromLabel[node->label], "egale_mm") == 0) {
        int typeGauche = evaluerTypeExpression(table, fonction, node->firstChild);
        int typeDroite = evaluerTypeExpression(table, fonction, node->firstChild->nextSibling);
        if (typeGauche != typeDroite && !((typeGauche == 0 && typeDroite == 1))) {
            if ((typeGauche == 1 && typeDroite == 0)) {
                fprintf(stderr, "Warning : Conversion implicite entre int et char à la ligne %d\n", node->lineno);
            }
            
            else if (typeGauche == 2 || typeDroite == 2) {
                fprintf(stderr, "Erreur sémantique : Affectation avec type void interdite à la ligne %d\n", node->lineno);
                exit(2);
            }
            else if (typeGauche == 3) {
                fprintf(stderr, "Erreur sémantique : Type inconnu dans l'affectation à la ligne %d\n", node->lineno);
                exit(2);
            }
        }
    }
    if (node->label == addsub_mm || node->label == divstar_mm) {
        if (node->label == addsub_mm && !node->firstChild->nextSibling) {
            int typeUni = evaluerTypeExpression(table, fonction, node->firstChild);
            if (typeUni == 2 || typeUni == 3 || typeUni == 4) {
                fprintf(stderr, "Erreur sémantique : Opération unaire illégale avec type void à la ligne %d\n", node->lineno);
                exit(2);
            }
        } else {
            int typeGauche = evaluerTypeExpression(table, fonction, node->firstChild);
            int typeDroite = evaluerTypeExpression(table, fonction, node->firstChild->nextSibling);
            if (typeGauche == 2 || typeDroite == 2) {
                fprintf(stderr, "Erreur sémantique : Opération arithmétique illégale avec une expression de type void à la ligne %d\n", node->lineno);
                exit(2);
            }
            if (typeGauche != typeDroite) {
                fprintf(stderr, "Warning : Opération entre types différents à la ligne %d (type %d et type %d)\n", node->lineno, typeGauche, typeDroite);
            }
        }
    }
    if (node->firstChild) {
        verifierCompatibilitéType(table, fonction, node->firstChild);
    }
    if (node->nextSibling) {
        verifierCompatibilitéType(table, fonction, node->nextSibling);
    }
}

void setParents(Node *node, Node *parent) {
    if (node == NULL) {
        return;
    }
    node->parent = parent;
    Node *child = node->firstChild;
    while (child != NULL) {
        setParents(child, node);
        child = child->nextSibling;
    }
}

void ajouterParamEnQueue(Table_des_Symboles_variable **liste, Table_des_Symboles_variable *nouveau) {
    if (*liste == NULL) {
        *liste = nouveau;
    } else {
        Table_des_Symboles_variable *tmp = *liste;
        while (tmp->next != NULL) {
            tmp = tmp->next;
        }
        tmp->next = nouveau;
    }
}

void remplirTableParametres_enQueue(Table_des_Symboles *table, Table_des_Symboles_variable **listeParametres, Node *parametresNode) {
    if (parametresNode == NULL || parametresNode->label != Parametres) {
        return;
    }
    int offset = 0;
    Node *paramNode = parametresNode->firstChild;
    while (paramNode != NULL) {
        if (paramNode->label == type_mm) {
            Node *idNode = paramNode->firstChild;
            if (idNode && idNode->label == ident_mm) {
                Table_des_Symboles_variable *nouveau = malloc(sizeof(Table_des_Symboles_variable));
                nouveau->next = NULL;
                strcpy(nouveau->variable.id, idNode->ident);
                nouveau->variable.lineNumber = idNode->lineno;
                if (strcmp(paramNode->ident, "int") == 0) {
                    nouveau->variable.type = Int;
                } else if (strcmp(paramNode->ident, "char") == 0) {
                    nouveau->variable.type = Char;
                } else {
                    fprintf(stderr, "Erreur : Type inconnu pour le paramètre '%s' à la ligne %d\n",
                            idNode->ident, idNode->lineno);
                    exit(2);
                }
                nouveau->variable.offset = offset;
                offset++;
                ajouterParamEnQueue(listeParametres, nouveau);
            }
        }
        paramNode = paramNode->nextSibling;
    }
}

void ajouterFonctionsPredefinies(Table_des_Symboles *table) {
    const char *noms[] = {"putchar", "putint", "getchar", "getint"};
    int types_retour[] = {Void, Void, Char, Int};
    const int nb_params[] = {1, 1, 0, 0};
    const char *params_noms[] = {"c", "i"};
    const int params_types[] = {Char, Int};
    for (int i = 0; i < 4; i++) {
        Table_des_Symboles_fonc *f = malloc(sizeof(Table_des_Symboles_fonc));
        strcpy(f->fonction.entete.id, noms[i]);
        f->fonction.entete.type = types_retour[i];
        f->fonction.entete.lineNumber = -1;
        f->fonction.adresse = NULL;
        f->fonction.variable_locale = NULL;
        f->fonction.parametres = NULL;
        if (nb_params[i] == 1) {
            Table_des_Symboles_variable *param = malloc(sizeof(Table_des_Symboles_variable));
            strcpy(param->variable.id, params_noms[i]);     
            param->variable.type = params_types[i];
            param->variable.lineNumber = -1;
            param->next = NULL;
            f->fonction.parametres = param;
        }
        f->next = table->table_fonc;
        table->table_fonc = f;
    }
}


void remplirTableFonctions(Table_des_Symboles *table, Node *prog) {
    setParents(prog, NULL);
    ajouterFonctionsPredefinies(table);
    Table_des_Symboles_fonc *fonctionsTemp = NULL;
    Node *declFonctsNode = prog->firstChild;
    while (declFonctsNode != NULL) {
        if (declFonctsNode->label == DeclFoncts) {
            Node *funcNode = declFonctsNode->firstChild;
            while (funcNode != NULL) {
                if (funcNode->label == DeclFonct) {
                    Node *header = funcNode->firstChild;
                    if (header->label == EnTeteFonct) {
                        char *nom_fonction = header->firstChild->firstChild->ident;
                        Table_des_Symboles_fonc *tmp = fonctionsTemp;
                        while (tmp) {
                            if (strcmp(tmp->fonction.entete.id, nom_fonction) == 0) {
                                fprintf(stderr, "Erreur sémantique : Redéfinition de la fonction '%s' à la ligne %d\n",
                                        nom_fonction, header->firstChild->firstChild->lineno);
                                exit(2);
                            }
                            if (strcmp(tmp->fonction.entete.id, "putint") == 0 ||
                                strcmp(tmp->fonction.entete.id, "putchar") == 0 ||
                                strcmp(tmp->fonction.entete.id, "getint") == 0 ||
                                strcmp(tmp->fonction.entete.id, "getchar") == 0) {
                                fprintf(stderr, "Erreur sémantique : Redéfinition de la fonction '%s'\n",
                                        tmp->fonction.entete.id);
                                exit(2);
                            }
                            tmp = tmp->next;
                        }
                        Table_des_Symboles_fonc *newTmp = malloc(sizeof(Table_des_Symboles_fonc));
                        strcpy(newTmp->fonction.entete.id, nom_fonction);
                        newTmp->next = fonctionsTemp;
                        fonctionsTemp = newTmp;
                    }
                }
                funcNode = funcNode->nextSibling;
            }
        }
        declFonctsNode = declFonctsNode->nextSibling;
    }
    declFonctsNode = prog->firstChild;
    while (declFonctsNode != NULL) {
        if (declFonctsNode->label == DeclFoncts) {
            Node *funcNode = declFonctsNode->firstChild;
            while (funcNode != NULL) {
                if (funcNode->label == DeclFonct) {
                    Node *header = funcNode->firstChild;
                    if (header->label == EnTeteFonct) {
                        Table_des_Symboles_fonc *newFunc = malloc(sizeof(Table_des_Symboles_fonc));
                        newFunc->next = table->table_fonc;
                        table->table_fonc = newFunc;
                        Node *typeNode = header->firstChild;
                        Node *idNode = typeNode->firstChild;
                        strcpy(newFunc->fonction.entete.id, idNode->ident);
                        newFunc->fonction.entete.lineNumber = idNode->lineno;
                        if (strcmp(typeNode->ident, "int") == 0) {
                            newFunc->fonction.entete.type = Int;
                        } else if (strcmp(typeNode->ident, "char") == 0) {
                            newFunc->fonction.entete.type = Char;
                        } else {
                            newFunc->fonction.entete.type = Void;
                        }
                        newFunc->fonction.parametres = NULL;
                        newFunc->fonction.variable_locale = NULL;
                        remplirTableParametres_enQueue(table, &(newFunc->fonction.parametres), typeNode->nextSibling);
                        remplirTableLocales(table, &newFunc->fonction, header->nextSibling);
                        verifierCompatibilitéType(table, &newFunc->fonction, funcNode);
                        exitErreurSemantique(table, &newFunc->fonction, funcNode);

                        newFunc->fonction.adresse = (char *)funcNode;
                    }
                }
                funcNode = funcNode->nextSibling;
            }
        }
        declFonctsNode = declFonctsNode->nextSibling;
    }
    Table_des_Symboles_fonc *tmp = table->table_fonc;
    while (tmp != NULL) {
        Node *funcNode = (Node *)(tmp->fonction.adresse);
        if (verifierUtilisationVariables(table, NULL, funcNode)) {
            exit(2);
        }
        tmp = tmp->next;
    }
}

void verifierConflitsGlobaux(Table_des_Symboles *table) {
    Table_des_Symboles_variable *varGlob = table->table_glob;
    Table_des_Symboles_fonc *func = table->table_fonc;
    for (Table_des_Symboles_variable *v1 = varGlob; v1 != NULL; v1 = v1->next) {
        for (Table_des_Symboles_variable *v2 = v1->next; v2 != NULL; v2 = v2->next) {
            if (strcmp(v1->variable.id, v2->variable.id) == 0) {
                fprintf(stderr, "Erreur Sémantique: La variable globale '%s' est déclarée plusieurs fois, ligne %d\n", v1->variable.id, v1->variable.lineNumber);
                exit(2);
            }
        }
    }
    while (func != NULL) {
        varGlob = table->table_glob;
        while (varGlob != NULL) {
            if (strcmp(func->fonction.entete.id, varGlob->variable.id) == 0) {
                fprintf(stderr, "Erreur Sémantique: La fonction '%s' a le même nom qu'une variable globale, ligne %d\n", func->fonction.entete.id, func->fonction.entete.lineNumber);
                exit(2);
            }
            varGlob = varGlob->next;
        }
        func = func->next;
    }
}

void verifierConflitsFonctions(Table_des_Symboles *table) {
    Table_des_Symboles_fonc *func = table->table_fonc;
    while (func != NULL) {
        Table_des_Symboles_variable *params = func->fonction.parametres;
        Table_des_Symboles_variable *locals = func->fonction.variable_locale;

        while (locals != NULL) {
            Table_des_Symboles_variable *p = params;
            while (p != NULL) {
                if (strcmp(locals->variable.id, p->variable.id) == 0) {
                    fprintf(stderr, "Erreur Sémantique: Dans la fonction '%s', le paramètre '%s' (ligne %d) a le même nom qu'une variable locale (ligne %d).\n", func->fonction.entete.id, locals->variable.id, p->variable.lineNumber, locals->variable.lineNumber);
                    exit(2);
                }
                p = p->next;
            }
            locals = locals->next;
        }

        for (Table_des_Symboles_variable *p1 = params; p1 != NULL; p1 = p1->next) {
            for (Table_des_Symboles_variable *p2 = p1->next; p2 != NULL; p2 = p2->next) {
                if (strcmp(p1->variable.id, p2->variable.id) == 0) {
                    fprintf(stderr, "Erreur Sémantique: Dans la fonction '%s', le paramètre '%s' est déclaré plusieurs fois (ligne %d).\n", func->fonction.entete.id, p1->variable.id, p1->variable.lineNumber);
                    exit(2);
                }
            }
        }
        func = func->next;
    }
}

void verifierSemantique(Table_des_Symboles *table) {
    verifierConflitsGlobaux(table);
    verifierConflitsFonctions(table);
}

void printFunctionTable(Table_des_Symboles *table) {
    Table_des_Symboles_fonc *funcTmp = table->table_fonc;
    while (funcTmp != NULL) {
        printf("Nom de la fonction : %s\n", funcTmp->fonction.entete.id);
        printf("Type de retour : %d\n", funcTmp->fonction.entete.type);

        printf("Paramètres :\n");
        Table_des_Symboles_variable *paramTmp = funcTmp->fonction.parametres;
        while (paramTmp != NULL) {
            printf("  - %s (Type: %d, Static: %s)\n", paramTmp->variable.id, paramTmp->variable.type, paramTmp->variable.isStatic ? "Oui" : "Non");
            paramTmp = paramTmp->next;
        }

        printf("Variables locales :\n");
        Table_des_Symboles_variable *varTmp = funcTmp->fonction.variable_locale;
        while (varTmp != NULL) {
            printf("  - %s (Type: %d, Static: %s)\n", varTmp->variable.id, varTmp->variable.type, varTmp->variable.isStatic ? "Oui" : "Non");
            varTmp = varTmp->next;
        }
        printf("\n");
        funcTmp = funcTmp->next;
    }
}

void printGlobalVariablesTable(Table_des_Symboles *table) {
    Table_des_Symboles_variable *varTmp = table->table_glob;
    printf("Table des variables globales :\n");

    while (varTmp != NULL) {
        printf("Variable : %s\n", varTmp->variable.id);
        printf("Type : %d\n", varTmp->variable.type);
        printf("Static : %s\n", varTmp->variable.isStatic ? "Oui" : "Non");
        printf("\n");

        varTmp = varTmp->next;
    }
}


