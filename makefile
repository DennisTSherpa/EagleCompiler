# AST makefile
# Builds the Simple Eagle parser
# Author: Dennis Sherpa - sherpad@bc.edu

APP = eagle
FLAGS = -Wall -Werror -std=c++17 -g
CXX = g++

${APP}: ir.o parser.o scanner.o eagle.o \
		semantics.o utility.o main.cpp \
		cg.o
	${CXX} ${FLAGS} $^ -o $@

cg.o: cg.cpp cg.h
	${CXX} ${FLAGS} -c $< -o $@

ir.o: ir.cpp ir.h eagle.h semantics.h \
	  location.h
	${CXX} ${FLAGS} -c $< -o $@

parser.o: parser.cpp parser.h lexer.h \
   	   	  eagle.h location.h
	${CXX} ${FLAGS} -c $< -o $@

scanner.o: scanner.cpp lexer.h eagle.h \
		   parser.h location.h
	${CXX} ${FLAGS} -c $< -o $@

eagle.o: eagle.cpp eagle.h location.h
	${CXX} ${FLAGS} -c $< -o $@

semantics.o: semantics.cpp semantics.h \
   		   	 eagle.h location.h
	${CXX} ${FLAGS} -c $< -o $@

utility.o: utility.cpp utility.h eagle.h \
   	       location.h
	${CXX} ${FLAGS} -c $< -o $@

parser.cpp: eagle.grm
	bison $<

parser.h: parser.cpp

location.h: parser.cpp

scanner.cpp: eagle.lex
	flex -o $@ $^

.PHONY: clean

clean:
	rm -f scanner.cpp parser.cpp parser.h \
		location.h scanner.o parser.o \
		semantics.o eagle.o utility.o ir.o \
	    cg.o ${APP}
	rm -rf *.dSYM

