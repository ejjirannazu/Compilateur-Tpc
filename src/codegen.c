#include "codegen.h"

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


int testf(Node * prog, Node ** tmp){
    for (Node *child = prog->firstChild; child != NULL; child = child->nextSibling) {
      if(strcmp(StringFromLabel[child->label], "DeclFonct") == 0){
          if(strcmp(child->firstChild->firstChild->firstChild->ident, "main") == 0){
              *tmp = child; 
              return 0;
          }
        }
      if(testf(child, tmp) == 0) return 0;
    }
    return 1;
  }

void push_param(FILE * fichier){
    fprintf(fichier, "push rdi\n");
    fprintf(fichier, "push rsi\n");
    fprintf(fichier, "push rdx\n");
    fprintf(fichier, "push rcx\n");
    fprintf(fichier, "push r8\n");
    fprintf(fichier, "push r9\n");
}

void pop_param(FILE * fichier){
    fprintf(fichier, "pop r9\n");
    fprintf(fichier, "pop r8\n");
    fprintf(fichier, "pop rcx\n");
    fprintf(fichier, "pop rdx\n");
    fprintf(fichier, "pop rsi\n");
    fprintf(fichier, "pop rdi\n");
}

int compter_parametres(Table_des_Symboles_fonc *f) {
    int count = 0;
    Table_des_Symboles_variable * parametres= f->fonction.parametres;
    while (parametres != NULL) {
        count++;
        parametres = parametres->next;
    }
    return count;
}


void genExpr(Node *expr, FILE *fichier, Table_des_Symboles_fonc *fonction) {
    static int label_id = 0;
    if (strcmp(expr->comp, "+") == 0 || strcmp(expr->comp, "-") == 0 ||
        strcmp(expr->comp, "*") == 0 || strcmp(expr->comp, "/") == 0 || strcmp(expr->comp, "%") == 0 ||
        strcmp(expr->comp, "==") == 0 || strcmp(expr->comp, "!=") == 0 ||
        strcmp(expr->comp, "<") == 0 || strcmp(expr->comp, ">") == 0 ||
        strcmp(expr->comp, "<=") == 0 || strcmp(expr->comp, ">=") == 0) {

        Node *gauche = expr->firstChild;
        Node *droite = (gauche != NULL) ? gauche->nextSibling : NULL;


        genExpr(gauche, fichier, fonction);
        if(droite != NULL) genExpr(droite, fichier, fonction);

        fprintf(fichier, "pop rbx\n");
        if(droite == NULL){
            fprintf(fichier, "mov rax, 0\n");
        }else{
            fprintf(fichier, "pop rax\n");
        }
        

        if (strcmp(expr->comp, "+") == 0) {
            fprintf(fichier, "add rax, rbx\n");
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, "-") == 0) {
            fprintf(fichier, "sub rax, rbx\n");
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, "*") == 0) {
            fprintf(fichier, "imul rax, rbx\n");
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, "/") == 0) {
            if(compter_parametres(fonction) >= 4){
                fprintf(fichier, "push rdx\n");
                fprintf(fichier, "xor rdx, rdx\n");
                fprintf(fichier, "idiv rbx\n");
                fprintf(fichier, "pop rdx\n");
                fprintf(fichier, "push rax\n");
            }else{
                fprintf(fichier, "xor rdx, rdx\n");
                fprintf(fichier, "idiv rbx\n");
                fprintf(fichier, "push rax\n");
            }
        } else if (strcmp(expr->comp, "%") == 0) {
            if(compter_parametres(fonction) >= 4){
                fprintf(fichier, "push rdx\n");
                fprintf(fichier, "xor rdx, rdx\n");
                fprintf(fichier, "idiv rbx\n");        
                fprintf(fichier, "mov rax, rdx\n");
                fprintf(fichier, "pop rdx\n");   
                fprintf(fichier, "push rax\n");  
            }else{
                fprintf(fichier, "xor rdx, rdx\n");
                fprintf(fichier, "idiv rbx\n");        
                fprintf(fichier, "mov rax, rdx\n"); 
                fprintf(fichier, "push rax\n");  
            }      
        }        
         else if (strcmp(expr->comp, "==") == 0) {
            int current_id = label_id++;
            fprintf(fichier, "cmp rax, rbx\n");
            fprintf(fichier, "je .cmp_true_%d\n", current_id);
            fprintf(fichier, "mov rax, 0\n");
            fprintf(fichier, "jmp .cmp_end_%d\n", current_id);
            fprintf(fichier, ".cmp_true_%d:\n", current_id);
            fprintf(fichier, "mov rax, 1\n");
            fprintf(fichier, ".cmp_end_%d:\n", current_id);
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, "!=") == 0) {
            int current_id = label_id++;
            fprintf(fichier, "cmp rax, rbx\n");
            fprintf(fichier, "jne .cmp_true_%d\n", current_id);
            fprintf(fichier, "mov rax, 0\n");
            fprintf(fichier, "jmp .cmp_end_%d\n", current_id);
            fprintf(fichier, ".cmp_true_%d:\n", current_id);
            fprintf(fichier, "mov rax, 1\n");
            fprintf(fichier, ".cmp_end_%d:\n", current_id);
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, "<") == 0) {
            int current_id = label_id++;
            fprintf(fichier, "cmp rax, rbx\n");
            fprintf(fichier, "jl .cmp_true_%d\n", current_id);
            fprintf(fichier, "mov rax, 0\n");
            fprintf(fichier, "jmp .cmp_end_%d\n", current_id);
            fprintf(fichier, ".cmp_true_%d:\n", current_id);
            fprintf(fichier, "mov rax, 1\n");
            fprintf(fichier, ".cmp_end_%d:\n", current_id);
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, ">") == 0) {
            int current_id = label_id++;
            fprintf(fichier, "cmp rax, rbx\n");
            fprintf(fichier, "jg .cmp_true_%d\n", current_id);
            fprintf(fichier, "mov rax, 0\n");
            fprintf(fichier, "jmp .cmp_end_%d\n", current_id);
            fprintf(fichier, ".cmp_true_%d:\n", current_id);
            fprintf(fichier, "mov rax, 1\n");
            fprintf(fichier, ".cmp_end_%d:\n", current_id);
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, "<=") == 0) {
            int current_id = label_id++;
            fprintf(fichier, "cmp rax, rbx\n");
            fprintf(fichier, "jle .cmp_true_%d\n", current_id);
            fprintf(fichier, "mov rax, 0\n");
            fprintf(fichier, "jmp .cmp_end_%d\n", current_id);
            fprintf(fichier, ".cmp_true_%d:\n", current_id);
            fprintf(fichier, "mov rax, 1\n");
            fprintf(fichier, ".cmp_end_%d:\n", current_id);
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, ">=") == 0) {
            int current_id = label_id++;
            fprintf(fichier, "cmp rax, rbx\n");
            fprintf(fichier, "jge .cmp_true_%d\n", current_id);
            fprintf(fichier, "mov rax, 0\n");
            fprintf(fichier, "jmp .cmp_end_%d\n", current_id);
            fprintf(fichier, ".cmp_true_%d:\n", current_id);
            fprintf(fichier, "mov rax, 1\n");
            fprintf(fichier, ".cmp_end_%d:\n", current_id);
            fprintf(fichier, "push rax\n");
        }
    }
    else if (strcmp(expr->comp, "&&") == 0) {
        int current_id = label_id++;
        Node *gauche = expr->firstChild;
        Node *droite = (gauche != NULL) ? gauche->nextSibling : NULL;
    
        genExpr(gauche, fichier, fonction);
        fprintf(fichier, "pop rax\n");
        fprintf(fichier, "cmp rax, 0\n");
        fprintf(fichier, "je .and_false_%d\n", current_id);
    
        genExpr(droite, fichier, fonction);
        fprintf(fichier, "pop rax\n");
        fprintf(fichier, "cmp rax, 0\n");
        fprintf(fichier, "je .and_false_%d\n", current_id);
    
        fprintf(fichier, "mov rax, 1\n");
        fprintf(fichier, "jmp .and_end_%d\n", current_id);
    
        fprintf(fichier, ".and_false_%d:\n", current_id);
        fprintf(fichier, "mov rax, 0\n");
    
        fprintf(fichier, ".and_end_%d:\n", current_id);
        fprintf(fichier, "push rax\n");
    } 
    else if (strcmp(expr->comp, "||") == 0) {
        int current_id = label_id++;
        Node *gauche = expr->firstChild;
        Node *droite = (gauche != NULL) ? gauche->nextSibling : NULL;
    
        genExpr(gauche, fichier, fonction);
        fprintf(fichier, "pop rax\n");
        fprintf(fichier, "cmp rax, 0\n");
        fprintf(fichier, "jne .or_true_%d\n", current_id);
    
        genExpr(droite, fichier, fonction);
        fprintf(fichier, "pop rax\n");
        fprintf(fichier, "cmp rax, 0\n");
        fprintf(fichier, "jne .or_true_%d\n", current_id);
    
        fprintf(fichier, "mov rax, 0\n");
        fprintf(fichier, "jmp .or_end_%d\n", current_id);
    
        fprintf(fichier, ".or_true_%d:\n", current_id);
        fprintf(fichier, "mov rax, 1\n");
    
        fprintf(fichier, ".or_end_%d:\n", current_id);
        fprintf(fichier, "push rax\n");
    }
    else if (strcmp(expr->comp, "!") == 0) {
        int current_id = label_id++;
        Node *gauche = expr->firstChild;
        genExpr(gauche, fichier, fonction);
        fprintf(fichier, "pop rax\n");
        fprintf(fichier, "cmp rax, 0\n");
        fprintf(fichier, "je .not_true_%d\n", current_id);
        fprintf(fichier, "mov rax, 0\n");
        fprintf(fichier, "jmp .not_end_%d\n", current_id);
        fprintf(fichier, ".not_true_%d:\n", current_id);
        fprintf(fichier, "mov rax, 1\n");
        fprintf(fichier, ".not_end_%d:\n", current_id);
        fprintf(fichier, "push rax\n");
    }
    
    else if (strcmp(expr->ident, "getint") == 0) {
        push_param(fichier);
        fprintf(fichier, "call my_getint\n");
        pop_param(fichier);
        fprintf(fichier, "push rax\n");
    }
    else if (strcmp(expr->ident, "putchar") == 0) {
        Node *gauche = expr->firstChild;
        push_param(fichier);
        genExpr(gauche, fichier, fonction);
        fprintf(fichier, "pop rdi\n");
        fprintf(fichier, "call my_putchar\n");
        pop_param(fichier);
    }
    else if (strcmp(expr->ident, "getchar") == 0) {
        push_param(fichier);
        fprintf(fichier, "call my_getchar\n");
        pop_param(fichier);
        fprintf(fichier, "push rax\n");
    }
    else if (strcmp(expr->ident, "putint") == 0) {
        Node *gauche = expr->firstChild;
        push_param(fichier);
        genExpr(gauche, fichier, fonction);
        fprintf(fichier, "pop rdi\n");
        fprintf(fichier, "call my_putint\n");
        pop_param(fichier);
    }
    
    else {
        if (expr->label == num_mm) {
            fprintf(fichier, "mov rax, %d\n", expr->num);
            fprintf(fichier, "push rax\n");
        } else if (expr->label == character_mm) {
            fprintf(fichier, "mov rax, %d\n", expr->byte);
            fprintf(fichier, "push rax\n");
        } else if (strcmp(expr->comp, "FON") == 0) {
            char *fonction_name = expr->ident;
            Node *param = expr->firstChild;
            Node *params[64];
            int total_params = 0;
            for (Node *p = param; p != NULL; p = p->nextSibling) {
                params[total_params++] = p;
            }

            push_param(fichier);

            for (int i = total_params - 1; i >= 6; i--) {
                genExpr(params[i], fichier, fonction);  
            }

            int stack_params = (total_params > 6) ? (total_params - 6) : 0;
            int stack_bytes = stack_params * 8;
            int alignement = (stack_bytes % 16 == 0) ? 0 : 8;

            for (int i = (total_params > 6 ? 5 : total_params - 1); i >= 0; i--) {
                genExpr(params[i], fichier, fonction);
            }

            for (int i = 0; i < total_params && i < 6; i++) {
                switch (i) {
                    case 0: fprintf(fichier, "pop rdi\n"); break;
                    case 1: fprintf(fichier, "pop rsi\n"); break;
                    case 2: fprintf(fichier, "pop rdx\n"); break;
                    case 3: fprintf(fichier, "pop rcx\n"); break;
                    case 4: fprintf(fichier, "pop r8\n");  break;
                    case 5: fprintf(fichier, "pop r9\n");  break;
                }
            }

            if (alignement > 0) {
                fprintf(fichier, "sub rsp, %d\n", alignement);
                stack_bytes += alignement;
            }

            fprintf(fichier, "call %s\n", fonction_name);

            if (stack_bytes > 0) {
                fprintf(fichier, "add rsp, %d\n", stack_bytes);
            }

            pop_param(fichier);
            fprintf(fichier, "push rax\n");
        }

        
        else if (expr->label == ident_mm) {
            Table_des_Symboles_variable *var = fonction->fonction.variable_locale;
            
            while (var != NULL) {
                if (strcmp(var->variable.id, expr->ident) == 0 && var->variable.isStatic == false) {
                    fprintf(fichier, "mov rax, [rbp - %d]\n", var->variable.offset);
                    fprintf(fichier, "push rax\n");
                    return;
                }else if(strcmp(var->variable.id, expr->ident) == 0 && var->variable.isStatic == true) {
                    fprintf(fichier, "mov rax, [%s_%d]\n", var->variable.id, var->variable.staticNumber);
                    fprintf(fichier, "push rax\n");
                    return;
                }
                var = var->next;
            }
        
            int param_found = 0;
            Table_des_Symboles_variable *param = fonction->fonction.parametres;
            
            while (param != NULL) {
                if (strcmp(param->variable.id, expr->ident) == 0) { 
                    if (param->variable.offset < 6) {
                        switch (param->variable.offset) {
                            case 0: fprintf(fichier, "mov rax, rdi\n"); break;
                            case 1: fprintf(fichier, "mov rax, rsi\n"); break;
                            case 2: fprintf(fichier, "mov rax, rdx\n"); break;
                            case 3: fprintf(fichier, "mov rax, rcx\n"); break;
                            case 4: fprintf(fichier, "mov rax, r8\n"); break;
                            case 5: fprintf(fichier, "mov rax, r9\n"); break;
                        }
                    } else {
                        int stack_offset = 16 + 8 * (param->variable.offset - 6);
                        fprintf(fichier, "mov rax, [rbp + %d]\n", stack_offset);
                    }
                    fprintf(fichier, "push rax\n");
                    param_found = 1;
                    return;
                }
                param = param->next;
            }
        
            if (!param_found) {
                fprintf(fichier, "mov rax, [%s]\n", expr->ident);
                fprintf(fichier, "push rax\n");
            }
        }
    }
}


void genCmpExprJump(Node *expr, FILE *fichier, Table_des_Symboles_fonc *fonction, const char *label_true, const char *label_false, int *label_id) {
    if (expr == NULL) return;

    if (strcmp(expr->comp, "!") == 0) {
        Node *sousExpr = expr->firstChild;
        genCmpExprJump(sousExpr, fichier, fonction, label_false, label_true, label_id);
        return;
    }
    if (strcmp(expr->comp, "&&") == 0) {
        Node *gauche = expr->firstChild;
        Node *droite = (gauche != NULL) ? gauche->nextSibling : NULL;

        char label_mid[64];
        sprintf(label_mid, ".and_continue_%d", (*label_id)++);

        genCmpExprJump(gauche, fichier, fonction, label_mid, label_false, label_id);
        fprintf(fichier, "%s:\n", label_mid);
        genCmpExprJump(droite, fichier, fonction, label_true, label_false, label_id);
        return;
    }
    if (strcmp(expr->comp, "||") == 0) {
        Node *gauche = expr->firstChild;
        Node *droite = gauche->nextSibling;

        char label_mid[64];
        sprintf(label_mid, ".or_continue_%d", (*label_id)++);

        genCmpExprJump(gauche, fichier, fonction, label_true, label_mid, label_id);
        fprintf(fichier, "%s:\n", label_mid);
        genCmpExprJump(droite, fichier, fonction, label_true, label_false, label_id);
        return;
    }
    Node *gauche = expr->firstChild;
    Node *droite = (gauche != NULL) ? gauche->nextSibling : NULL;

    if (expr->comp != NULL && (
        strcmp(expr->comp, "==") == 0 || strcmp(expr->comp, "!=") == 0 ||
        strcmp(expr->comp, "<") == 0 || strcmp(expr->comp, "<=") == 0 ||
        strcmp(expr->comp, ">") == 0 || strcmp(expr->comp, ">=") == 0)) {

        genExpr(gauche, fichier, fonction);
        genExpr(droite, fichier, fonction);

        fprintf(fichier, "pop rbx\n");
        fprintf(fichier, "pop rax\n");
        fprintf(fichier, "cmp rax, rbx\n");

        if (strcmp(expr->comp, "==") == 0)
            fprintf(fichier, "je %s\n", label_true);
        else if (strcmp(expr->comp, "!=") == 0)
            fprintf(fichier, "jne %s\n", label_true);
        else if (strcmp(expr->comp, "<") == 0)
            fprintf(fichier, "jl %s\n", label_true);
        else if (strcmp(expr->comp, "<=") == 0)
            fprintf(fichier, "jle %s\n", label_true);
        else if (strcmp(expr->comp, ">") == 0)
            fprintf(fichier, "jg %s\n", label_true);
        else if (strcmp(expr->comp, ">=") == 0)
            fprintf(fichier, "jge %s\n", label_true);

        fprintf(fichier, "jmp %s\n", label_false);
        return;
    }

    genExpr(expr, fichier, fonction);
    fprintf(fichier, "pop rax\n");
    fprintf(fichier, "cmp rax, 0\n");
    fprintf(fichier, "jne %s\n", label_true);
    fprintf(fichier, "jmp %s\n", label_false);
}








int testOperation(Node *tmp, FILE *fichier, Table_des_Symboles_fonc *fonction, int size_locals) {

    if (strcmp(StringFromLabel[tmp->label], "return_mm") == 0) {
        if (tmp->firstChild) {
            genExpr(tmp->firstChild, fichier, fonction);
            fprintf(fichier, "pop rax\n");
        }
    
        if (strcmp(fonction->fonction.entete.id, "main") == 0) {
            fprintf(fichier, "pop rbp\n"); 
            if (!tmp->firstChild) {
                fprintf(fichier, "mov rdi, 0\n");
            } else {
                fprintf(fichier, "mov rdi, rax\n");
            }
            fprintf(fichier, "add rsp, %d\n", size_locals);
            fprintf(fichier, "mov rax, 60\n");
            fprintf(fichier, "syscall\n");
        }else{
            fprintf(fichier, "add rsp, %d\npop rbp\nret\n", size_locals);
        }
        return 5;
    }
    
    else if (strcmp(tmp->comp, "=") == 0) {
        Node *left = tmp->firstChild;
        Node *right = tmp->firstChild->nextSibling;
        genExpr(right, fichier, fonction);
        fprintf(fichier, "pop rax\n");
        Table_des_Symboles_variable *var = fonction->fonction.variable_locale;
        while (var != NULL) {
            if (strcmp(var->variable.id, left->ident) == 0) {
                if (var->variable.isStatic == false) {
                    fprintf(fichier, "mov [rbp - %d], rax\n", var->variable.offset);
                } else {
                    fprintf(fichier, "mov qword [%s_%d], rax\n", var->variable.id, var->variable.staticNumber);
                }
                return 0;
            }
            var = var->next;
        }
        Table_des_Symboles_variable *param = fonction->fonction.parametres;
        while (param != NULL) {
            if (strcmp(param->variable.id, left->ident) == 0) {
                if (param->variable.isStatic == false) {
                    if (param->variable.offset < 6) {
                        switch (param->variable.offset) {
                            case 0: fprintf(fichier, "mov rdi, rax\n"); break;
                            case 1: fprintf(fichier, "mov rsi, rax\n"); break;
                            case 2: fprintf(fichier, "mov rdx, rax\n"); break;
                            case 3: fprintf(fichier, "mov rcx, rax\n"); break;
                            case 4: fprintf(fichier, "mov r8, rax\n"); break;
                            case 5: fprintf(fichier, "mov r9, rax\n"); break;
                        }
                    } else {
                        fprintf(fichier, "mov [rbp + %d], rax\n", 16 + 8 * (param->variable.offset - 6));
                    }
                } else {
                    fprintf(fichier, "mov qword [%s_%d], rax\n", param->variable.id, param->variable.staticNumber);
                }
                return 0;
            }
            param = param->next;
        }
        fprintf(fichier, "mov qword [%s], rax\n", left->ident);
        return 0;
    }


    if (strcmp(tmp->ident, "putchar") == 0) {
        Node *gauche = tmp->firstChild;
        push_param(fichier);
        genExpr(gauche, fichier, fonction);
        fprintf(fichier, "pop rdi\n");
        fprintf(fichier, "call my_putchar\n");
        pop_param(fichier);
        return 0;
    }
    else if (strcmp(tmp->ident, "getint") == 0) {
        push_param(fichier);
        fprintf(fichier, "call my_getint\n");
        pop_param(fichier);
        fprintf(fichier, "push rax\n");
        return 0;
    }
    else if (strcmp(tmp->ident, "getchar") == 0) {
        push_param(fichier);
        fprintf(fichier, "call my_getchar\n");
        pop_param(fichier);
        fprintf(fichier, "push rax\n");
        return 0;
    }
    else if (strcmp(tmp->ident, "putint") == 0) {
        Node *gauche = tmp->firstChild;
        push_param(fichier);
        genExpr(gauche, fichier, fonction);
        fprintf(fichier, "pop rdi\n");
        fprintf(fichier, "call my_putint\n");
        pop_param(fichier);
        return 0;
    }

    else if (strcmp(tmp->ident, "if") == 0) {
        static int if_id = 0;
        int current_if_id = if_id++;
    
        Node *condition = tmp->firstChild;
        Node *suiteIf = condition->nextSibling;
        Node *elsePart = tmp->nextSibling;
    
        char label_true[64], label_false[64], label_end[64];
        sprintf(label_true, ".if_true_%d", current_if_id);
        sprintf(label_false, ".if_false_%d", current_if_id);
        sprintf(label_end, ".end_if_%d", current_if_id);
    
        genCmpExprJump(condition, fichier, fonction, label_true, label_false, &if_id);
    
        fprintf(fichier, "%s:\n", label_true);
        if (suiteIf != NULL) {
            Node *instr;
            if (strcmp(StringFromLabel[suiteIf->label], "SuiteInstr") == 0) {
                instr = suiteIf->firstChild;
            } else {
                instr = suiteIf;
            }
    
            while (instr != NULL) {
                testOperation(instr, fichier, fonction, size_locals);
                instr = instr->nextSibling;
            }
        }
    
        fprintf(fichier, "jmp %s\n", label_end);
    
        fprintf(fichier, "%s:\n", label_false);
        if (elsePart != NULL && strcmp(StringFromLabel[elsePart->label], "else_mm") == 0) {
            Node *maybeIf = elsePart->firstChild;
    
            if (maybeIf && strcmp(StringFromLabel[maybeIf->label], "if") == 0) {

                testOperation(maybeIf, fichier, fonction, size_locals);
            } else {

                Node *instr = elsePart->firstChild;
                if (instr && strcmp(StringFromLabel[instr->label], "SuiteInstr") == 0) {
                    instr = instr->firstChild;
                }
    
                while (instr != NULL) {
                    testOperation(instr, fichier, fonction, size_locals);
                    instr = instr->nextSibling;
                }
            }
        }
    
        fprintf(fichier, "%s:\n", label_end);
        return 0;
    }

    else if (strcmp(tmp->ident, "while") == 0) {
        static int while_id = 0;
        int current_while_id = while_id++;

        Node *condition = tmp->firstChild;
        Node *suite = condition->nextSibling;

        char label_start[64], label_body[64], label_end[64];
        sprintf(label_start, ".while_start_%d", current_while_id);
        sprintf(label_body, ".while_body_%d", current_while_id);
        sprintf(label_end, ".while_end_%d", current_while_id);

        fprintf(fichier, "%s:\n", label_start);
        genCmpExprJump(condition, fichier, fonction, label_body, label_end, &while_id);

        fprintf(fichier, "%s:\n", label_body);
        Node *instr;
        if (strcmp(StringFromLabel[suite->label], "SuiteInstr") == 0) {
            instr = suite->firstChild;
        } else {
            instr = suite;
        }

        while (instr != NULL) {
            testOperation(instr, fichier, fonction, size_locals);
            instr = instr->nextSibling;
        }

        fprintf(fichier, "jmp %s\n", label_start);
        fprintf(fichier, "%s:\n", label_end);
        return 0;
    }else if (strcmp(StringFromLabel[tmp->label], "SuiteInstr") == 0) {
        Node* tmp2 = tmp->firstChild;
        int ifreturn = 0;
        while(tmp2 != NULL){
            if (testOperation(tmp2, fichier, fonction, size_locals) == 5) ifreturn = 5;
            tmp2 = tmp2->nextSibling;
        }
        
        return ifreturn;
    }

    else {
        if(strcmp(StringFromLabel[tmp->label], "else_mm") != 0){
            genExpr(tmp, fichier, fonction);
            fprintf(fichier, "pop rax\n");
        }
        return 0;
    }
}




 



void writeSectionBss(Node * prog, FILE * fichier, Table_des_Symboles * table) {
    fprintf(fichier, "section .data\n");
    fprintf(fichier, "section .bss\n");
    for (Table_des_Symboles_variable *table_globale = table->table_glob; table_globale != NULL; table_globale = table_globale->next) {
        if (table_globale->variable.type == Int) {
            fprintf(fichier, "    %s: resq 1\n", table_globale->variable.id);
        } else {
            fprintf(fichier, "    %s: resq 1\n", table_globale->variable.id);
        }
    }
    for (Table_des_Symboles_fonc *table_fonc = table->table_fonc; table_fonc != NULL; table_fonc = table_fonc->next) {
        fonc current_fonc = table_fonc->fonction;
        for (Table_des_Symboles_variable *var_local = current_fonc.variable_locale; var_local != NULL; var_local = var_local->next) {
            if (var_local->variable.isStatic) {
                fprintf(fichier, "    %s_%d: resq 1\n", var_local->variable.id, var_local->variable.staticNumber);
            }
        }
    }

    fprintf(fichier, "section .text\n");
}


int writeFunction(Node *funcNode, FILE *fichier, Table_des_Symboles *table) {
    fprintf(fichier, "push rbp\n");
    fprintf(fichier, "mov rbp, rsp\n");
    int size_locals = 0;
    Table_des_Symboles_fonc *fonc = table->table_fonc;
    while (fonc != NULL && strcmp(fonc->fonction.entete.id, funcNode->firstChild->firstChild->firstChild->ident) != 0) {
        fonc = fonc->next;
    }
    for (Table_des_Symboles_variable *tmp_var = fonc->fonction.variable_locale; tmp_var != NULL; tmp_var = tmp_var->next) {
        if (tmp_var->variable.isStatic == false) {
            if (tmp_var->variable.type == Int) {
                size_locals += 8;
            } else if (tmp_var->variable.type == Char) {
                size_locals += 8;
            }
        }
    }

    if (size_locals > 0) {
        fprintf(fichier, "sub rsp, %d\n", size_locals);
    }
    int offset = 0;
    for (Table_des_Symboles_variable *tmp_var = fonc->fonction.variable_locale; tmp_var != NULL; tmp_var = tmp_var->next) {
        if (tmp_var->variable.isStatic == false) {
            if (tmp_var->variable.type == Int) {
                offset += 8;
                fprintf(fichier, "mov rax, 0\n");
                fprintf(fichier, "mov [rbp - %d], rax\n", offset);
                tmp_var->variable.offset = offset;
            } else if (tmp_var->variable.type == Char) {
                offset += 8;
                fprintf(fichier, "mov byte [rbp - %d], 0\n", offset);
                tmp_var->variable.offset = offset;
            }
        }
    }
    return size_locals;
}


int containsReturn(Node *node) {
    if (node == NULL) return 0;

    if (strcmp(StringFromLabel[node->label], "return_mm") == 0) {
        return 1;
    }

    Node *child = node->firstChild;
    while (child != NULL) {
        if (containsReturn(child)) return 1;
        child = child->nextSibling;
    }

    return 0;
}

void fprintf_my_getchar(FILE * fichier){
    fprintf(fichier, "\n");
    fprintf(fichier, "my_getchar:\n");
    fprintf(fichier, "push rbp\n");
    fprintf(fichier, "mov rbp, rsp\n");
    fprintf(fichier, "sub rsp, 8\n");
    fprintf(fichier, "mov rax, 0\n");
    fprintf(fichier, "mov rdi, 0\n");
    fprintf(fichier, "lea rsi, [rsp]\n");
    fprintf(fichier, "mov rdx, 1\n");
    fprintf(fichier, "syscall\n");
    fprintf(fichier, "movzx eax, byte [rsp]\n");
    fprintf(fichier, "add rsp, 8\n");
    fprintf(fichier, "mov rsp, rbp\n");
    fprintf(fichier, "pop rbp\n");
    fprintf(fichier, "ret\n\n");
}

void fprintf_my_putchar(FILE *fichier) {
    fprintf(fichier, "\n");
    fprintf(fichier, "my_putchar:\n");
    fprintf(fichier, "push rbp\n");
    fprintf(fichier, "mov rbp, rsp\n");
    fprintf(fichier, "sub rsp, 8\n");

    fprintf(fichier, "mov al, dil\n"); 
    fprintf(fichier, "mov [rsp], al\n");

    fprintf(fichier, "mov rax, 1\n");
    fprintf(fichier, "mov rdi, 1\n");  
    fprintf(fichier, "lea rsi, [rsp]\n");
    fprintf(fichier, "mov rdx, 1\n");
    fprintf(fichier, "syscall\n");

    fprintf(fichier, "cmp al, 10\n"); 
    fprintf(fichier, "je .end_putchar1\n"); 

    fprintf(fichier, "mov al, 10\n"); 
    fprintf(fichier, "mov [rsp], al\n");
    fprintf(fichier, "mov rax, 1\n");
    fprintf(fichier, "lea rsi, [rsp]\n");
    fprintf(fichier, "mov rdx, 1\n");
    fprintf(fichier, "syscall\n");

    fprintf(fichier, ".end_putchar1:\n");

    fprintf(fichier, "add rsp, 8\n");
    fprintf(fichier, "mov rsp, rbp\n");
    fprintf(fichier, "pop rbp\n");
    fprintf(fichier, "ret\n");
}




void fprintf_my_getint(FILE * fichier){
    fprintf(fichier, "\n");
        fprintf(fichier, "my_getint:\n");
        fprintf(fichier, "push rbp\n");
        fprintf(fichier, "mov rbp, rsp\n");
        fprintf(fichier, "sub rsp, 24\n");
        fprintf(fichier, "xor eax, eax\n");
        fprintf(fichier, "mov dword [rbp-4], eax\n");
        fprintf(fichier, "mov dword [rbp-8], eax\n");
        fprintf(fichier, "mov dword [rbp-16], eax\n\n");

        fprintf(fichier, ".read_loop:\n");
        fprintf(fichier, "mov rax, 0\n");
        fprintf(fichier, "mov rdi, 0\n");
        fprintf(fichier, "lea rsi, [rbp-24]\n");
        fprintf(fichier, "mov rdx, 1\n");
        fprintf(fichier, "syscall\n");
        fprintf(fichier, "test rax, rax\n");
        fprintf(fichier, "jz .end_number\n");
        fprintf(fichier, "mov al, byte [rbp-24]\n");
        fprintf(fichier, "cmp al, '0'\n");
        fprintf(fichier, "jb .check_sign\n");
        fprintf(fichier, "cmp al, '9'\n");
        fprintf(fichier, "jbe .process_digit\n\n");

        fprintf(fichier, ".check_sign:\n");
        fprintf(fichier, "cmp dword [rbp-8], 0\n");
        fprintf(fichier, "jne .end_number\n");
        fprintf(fichier, "cmp al, '-'\n");
        fprintf(fichier, "je .set_negative\n");
        fprintf(fichier, "cmp al, '+'\n");
        fprintf(fichier, "je .set_positive\n");
        fprintf(fichier, "jmp .invalid_input\n\n");

        fprintf(fichier, ".set_negative:\n");
        fprintf(fichier, "mov dword [rbp-16], 1\n");
        fprintf(fichier, "inc dword [rbp-8]\n");
        fprintf(fichier, "jmp .read_loop\n\n");

        fprintf(fichier, ".set_positive:\n");
        fprintf(fichier, "inc dword [rbp-8]\n");
        fprintf(fichier, "jmp .read_loop\n\n");

        fprintf(fichier, ".process_digit:\n");
        fprintf(fichier, "sub al, '0'\n");
        fprintf(fichier, "movzx eax, al\n");
        fprintf(fichier, "mov ebx, [rbp-4]\n");
        fprintf(fichier, "imul ebx, ebx, 10\n");
        fprintf(fichier, "add ebx, eax\n");
        fprintf(fichier, "mov [rbp-4], ebx\n");
        fprintf(fichier, "inc dword [rbp-8]\n");
        fprintf(fichier, "jmp .read_loop\n\n");

        fprintf(fichier, ".end_number:\n");
        fprintf(fichier, "cmp dword [rbp-16], 0\n");
        fprintf(fichier, "je .return\n");
        fprintf(fichier, "neg dword [rbp-4]\n\n");

        fprintf(fichier, ".return:\n");
        fprintf(fichier, "mov eax, [rbp-4]\n");
        fprintf(fichier, "mov rsp, rbp\n");
        fprintf(fichier, "pop rbp\n");
        fprintf(fichier, "ret\n\n");

        fprintf(fichier, ".invalid_input:\n");
        fprintf(fichier, "mov rax, 60\n");
        fprintf(fichier, "mov rdi, 5\n");
        fprintf(fichier, "syscall\n\n");
}

void fprintf_my_putint(FILE * fichier) {
    fprintf(fichier, "\n");
    fprintf(fichier, "my_putint:\n");
    fprintf(fichier, "push rbp\n");
    fprintf(fichier, "mov rbp, rsp\n");
    fprintf(fichier, "sub rsp, 32\n");
    fprintf(fichier, "mov rax, rdi\n");
    fprintf(fichier, "mov rcx, 10\n");
    fprintf(fichier, "lea rsi, [rsp + 32]\n");
    fprintf(fichier, "xor rbx, rbx\n");
    fprintf(fichier, "test rax, rax\n");
    fprintf(fichier, "jns .convert_loop\n");
    fprintf(fichier, "neg rax\n");
    fprintf(fichier, "mov bl, 1\n");

    fprintf(fichier, ".convert_loop:\n");
    fprintf(fichier, "xor rdx, rdx\n");
    fprintf(fichier, "div rcx\n");
    fprintf(fichier, "add dl, '0'\n");
    fprintf(fichier, "dec rsi\n");
    fprintf(fichier, "mov [rsi], dl\n");
    fprintf(fichier, "test rax, rax\n");
    fprintf(fichier, "jnz .convert_loop\n");
    fprintf(fichier, "cmp bl, 1\n");
    fprintf(fichier, "jne .add_newline\n");
    fprintf(fichier, "dec rsi\n");
    fprintf(fichier, "mov byte [rsi], '-'\n");

    fprintf(fichier, ".add_newline:\n");
    fprintf(fichier, "mov rdx, rsp\n");
    fprintf(fichier, "add rdx, 32\n");
    fprintf(fichier, "sub rdx, rsi\n");
    fprintf(fichier, "mov rax, 1\n");
    fprintf(fichier, "mov rdi, 1\n");
    fprintf(fichier, "mov rsi, rsi\n");
    fprintf(fichier, "syscall\n");

    fprintf(fichier, "mov rax, 1\n");
    fprintf(fichier, "mov rdi, 1\n");
    fprintf(fichier, "mov rsi, rsp\n");
    fprintf(fichier, "mov byte [rsi], 10\n");
    fprintf(fichier, "mov rdx, 1\n");
    fprintf(fichier, "syscall\n");

    fprintf(fichier, "mov rsp, rbp\n");
    fprintf(fichier, "pop rbp\n");
    fprintf(fichier, "ret\n");
}


void writeOnAnonymous(Node * prog, FILE * fichier, Table_des_Symboles * table){
    Node * tmp;
    int fin_main = 0;
    int hasReturn = 0;
    int size_locals;
    if(testf(prog, &tmp) == 0){
        while(fin_main == 0){
            fprintf(fichier, "global _start\n");
            writeSectionBss(prog, fichier, table);
            fprintf(fichier, "_start:\n");
            size_locals = writeFunction(tmp, fichier, table);
            Table_des_Symboles_fonc *fonction = table->table_fonc;
            while (fonction && strcmp(fonction->fonction.entete.id, tmp->firstChild->firstChild->firstChild->ident) != 0) {
                fonction = fonction->next;
            }
            tmp = tmp->firstChild->nextSibling;
            if(tmp->firstChild == NULL) {
                fprintf(fichier, "pop rbp\n");
                fprintf(fichier, "mov rdi, 0\nmov rax, 60\nsyscall\n");
                fin_main = 1;
                continue;
            }
            if(strcmp(StringFromLabel[tmp->firstChild->label], "DeclVars") == 0){
                if(!tmp->firstChild->nextSibling){
                    fprintf(fichier, "pop rbp\n");
                    fprintf(fichier, "mov rdi, 0\nmov rax, 60\nsyscall\n");
                    fin_main = 1;
                    continue;
                }
                tmp = tmp->firstChild->nextSibling->firstChild;
            }else{
                if(!tmp->firstChild->firstChild){
                    fprintf(fichier, "pop rbp\n");
                    fprintf(fichier, "mov rdi, 0\nmov rax, 60\nsyscall\n");
                    fin_main = 1;
                    continue;
                }
                tmp = tmp->firstChild->firstChild;
            }
            Node *tmp_cpy = tmp;
            while(tmp_cpy != NULL){
                if (strcmp(StringFromLabel[tmp_cpy->label], "return_mm") == 0) hasReturn = 1;
                if(testOperation(tmp_cpy, fichier, fonction, size_locals) == 5) hasReturn = 1;
                tmp_cpy = tmp_cpy->nextSibling; 
            }

            if (!hasReturn) {
                fprintf(fichier, "pop rbp\n");
                fprintf(fichier, "mov rdi, 0\nmov rax, 60\nsyscall\n");
            }
            fin_main = 1;
        }
        hasReturn = 0;
        Node * fonc = NULL;
        if(strcmp(StringFromLabel[prog->firstChild->label], "DeclVarsGlob") == 0){
            fonc = prog->firstChild->nextSibling->firstChild;
        }else{
            fonc = prog->firstChild->firstChild;
        }
        while (fonc != NULL) {
            if (strcmp(StringFromLabel[fonc->label], "DeclFonct") == 0) {
                Node *idNode = fonc->firstChild->firstChild->firstChild;  
                if ((idNode != NULL && strcmp(idNode->ident, "main") != 0) &&
                    (idNode != NULL && strcmp(idNode->ident, "putchar") != 0) &&
                    (idNode != NULL && strcmp(idNode->ident, "putint") != 0) &&
                    (idNode != NULL && strcmp(idNode->ident, "getchar") != 0) &&
                    (idNode != NULL && strcmp(idNode->ident, "getint") != 0)) {
                    hasReturn = 0;
                    Table_des_Symboles_fonc *fonction = table->table_fonc;
                    while (fonction && strcmp(fonction->fonction.entete.id, idNode->ident) != 0) {
                        fonction = fonction->next;
                    }

                    fprintf(fichier, "\n%s:\n", idNode->ident);  
                    size_locals = writeFunction(fonc, fichier, table);
                    Node *corps = fonc->firstChild->nextSibling;

                    if(corps->firstChild == NULL) {
                        fprintf(fichier, "mov rax, 0\nadd rsp, %d\npop rbp\nret\n", size_locals);
                        fonc = fonc->nextSibling;
                        continue;
                    }
                    if(strcmp(StringFromLabel[corps->firstChild->label], "DeclVars") == 0){
                        if(!corps->firstChild->nextSibling){
                            fprintf(fichier, "mov rax, 0\nadd rsp, %d\npop rbp\nret\n", size_locals);
                            fonc = fonc->nextSibling;
                            continue;
                        }
                        corps = corps->firstChild->nextSibling->firstChild;
                    }else{
                        if(!corps->firstChild->firstChild){
                            fprintf(fichier, "mov rax, 0\nadd rsp, %d\npop rbp\nret\n", size_locals);
                            fonc = fonc->nextSibling;
                            continue;
                        }
                        corps = corps->firstChild->firstChild;
                    }

                    Node *instrList = corps;

                    while (instrList != NULL) {
                        if (strcmp(idNode->ident, "k") == 0) printf("while_example : %s\n", instrList->ident);
                        if (strcmp(StringFromLabel[instrList->label], "return_mm") == 0) hasReturn = 1;
                        if(testOperation(instrList, fichier, fonction, size_locals) == 5) hasReturn = 1;
                        instrList = instrList->nextSibling;
                    }
                    if (hasReturn == 0) {
                        fprintf(fichier, "mov rax, 0\nadd rsp, %d\npop rbp\nret\n", size_locals);
                    }
                }
            }
            fonc = fonc->nextSibling;
        }
        fprintf_my_getchar(fichier);
        fprintf_my_getint(fichier);
        fprintf_my_putchar(fichier);
        fprintf_my_putint(fichier);



    }
}