EXEC = bin/tpcc
OBJECTS = obj/lexer.o obj/parser.o obj/tree.o obj/table_symbole.o obj/codegen.o obj/main.o
CFLAGS = -Wall
LDLIBS = -ll

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

LEX_FILE = $(SRC_DIR)/projet.lex
YACC_FILE = $(SRC_DIR)/projet.y

BISON_HEADER = $(OBJ_DIR)/tpbison.tab.h
BISON_SOURCE = $(OBJ_DIR)/tpbison.tab.c
LEX_SOURCE = $(OBJ_DIR)/lexer.c

all: $(EXEC)

$(EXEC): $(OBJECTS)
	gcc -o $@ $(OBJECTS) $(LDLIBS)

$(LEX_SOURCE): $(LEX_FILE) $(BISON_HEADER)
	flex -o $@ $<

$(BISON_HEADER) $(BISON_SOURCE): $(YACC_FILE)
	bison -d -o $(BISON_SOURCE) $<

$(OBJ_DIR)/lexer.o: $(LEX_SOURCE) $(SRC_DIR)/tree.h $(SRC_DIR)/table_symbole.h
	gcc -c $(CFLAGS) -o $@ $< 

$(OBJ_DIR)/parser.o: $(BISON_SOURCE) $(SRC_DIR)/tree.h $(SRC_DIR)/table_symbole.h
	gcc -c $(CFLAGS) -o $@ $<

$(OBJ_DIR)/tree.o: $(SRC_DIR)/tree.c $(SRC_DIR)/tree.h $(SRC_DIR)/table_symbole.h
	gcc -c $(CFLAGS) -o $@ $<

$(OBJ_DIR)/table_symbole.o: $(SRC_DIR)/table_symbole.c $(SRC_DIR)/table_symbole.h
	gcc -c $(CFLAGS) -o $@ $<

$(OBJ_DIR)/codegen.o: $(SRC_DIR)/codegen.c $(SRC_DIR)/codegen.h
	gcc -c $(CFLAGS) -o $@ $<

$(OBJ_DIR)/main.o: $(SRC_DIR)/main.c $(SRC_DIR)/codegen.h
	gcc -c $(CFLAGS) -o $@ $<

test: $(EXEC)
	@chmod +x src/test.sh
	@src/test.sh

clean:
	rm -f $(OBJ_DIR)/*.o $(OBJ_DIR)/lexer.c $(BISON_SOURCE) $(BISON_HEADER) $(SRC_DIR)/tpbison.tab.c $(SRC_DIR)/tpbison.tab.h $(SRC_DIR)/main.h $(EXEC)
