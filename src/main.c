#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <libgen.h> 
#include "../src/table_symbole.h"

extern Node *prog;
int yyparse();

void displayHelp() {
    printf("Usage: ./tpcc [OPTIONS] [FILE.tpc]\n");
    printf("Options:\n");
    printf("  -t, --tree      Affiche l'arbre abstrait sur la sortie standard\n");
    printf("  -h, --help      Affiche cette aide et termine l'exécution\n");
    printf("  -s, --symtabs   Affiche toutes les tables des symboles sur la sortie standard\n");
}

int main(int argc, char *argv[]) {
    int showTree = 0;
    int showSymtabs = 0;
    char *inputFile = NULL;
    char *outputFile = "_anonymous.asm";
    int opt;
    while ((opt = getopt(argc, argv, "ths")) != -1) {
        switch (opt) {
            case 't': showTree = 1; break;
            case 's': showSymtabs = 1; break;
            case 'h': displayHelp(); return 0;
            default:
                fprintf(stderr, "Usage: %s [OPTIONS] [FILE.tpc]\n", argv[0]);
                return 3;
        }
    }
    if (optind < argc) {
        inputFile = argv[optind];
        char *dot = strrchr(inputFile, '.');
        if (!dot || strcmp(dot, ".tpc") != 0) {
            fprintf(stderr, "Le fichier d'entrée doit avoir l'extension .tpc\n");
            return 3;
        }
        char *base = basename(inputFile);
        size_t nameLen = dot - base;
        char filenameOnly[256] = {0};
        strncpy(filenameOnly, base, nameLen);
        outputFile = malloc(nameLen + 5);
        sprintf(outputFile, "%s.asm", filenameOnly);
        FILE *input = fopen(inputFile, "r");
        if (!input) {
            perror("Erreur d'ouverture du fichier d'entrée");
            return 3;
        }
        if (freopen(inputFile, "r", stdin) == NULL) {
            perror("Erreur de redirection du fichier d'entrée");
            fclose(input);
            return 3;
        }
        fclose(input);
    }
    FILE *fichier = fopen(outputFile, "w");
    if (!fichier) {
        perror("Erreur d'ouverture du fichier de sortie");
        return 3;
    }
    if (!yyparse()) {
        if (showTree) printTree(prog);
        Table_des_Symboles *table = createGlobTable(prog);
        if (showSymtabs) {
            printGlobalVariablesTable(table);
            printFunctionTable(table);
        }
        verifierSemantique(table);
        writeOnAnonymous(prog, fichier, table);
        fclose(fichier);
        freeTableDesSymboles(table);
        return 0;
    } else {
        fclose(fichier);
        return 1;
    }
}
