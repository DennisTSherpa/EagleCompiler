%{
/*
 * eagle.lex
 * A Flex specification file for a Simple Eagle Compiler
 * Author: Amittai Aviram - aviram@bc.edu, Dennis Sherpa - sherpad@bc.edu
 */

#include <cstdlib>

#include "lexer.h"
#include "parser.h"

int yyFlexLexer::yylex() { return 0; }

#undef YY_DECL
#define YY_DECL \
    int Scanner::Lexer::yylex( \
        yy::Parser::semantic_type * const lval, \
        yy::Parser::location_type * lloc \
    )
#define YY_USER_ACTION update_location(lloc, YYText(), YYLeng());
#define EMIT(token) \
    do { \
        previous_text = current_text; \
        current_text = YYText(); \
        return token; \
    } while (0)

inline void update_location(yy::Parser::location_type * lloc, const char * text, int length) {
    lloc->step();
    for (int i = 0; i < length; ++i) {
        if (text[i] == '\n') {
            lloc->lines(1);
        } else {
            lloc->columns(1);
        }
    }
}
%}

%option noyywrap nounput noinput
%option c++

ws [ \n\t\r]+
digit [0-9]
integer {digit}+
rational {digit}*\.{digit}+
id [a-zA-Z][a-zA-Z0-9]*
string \"[^\"\n]*\"

%%
{ws}         {}
"//".*       {}
"let"        { EMIT(yy::Parser::token::LET); }
"in"         { EMIT(yy::Parser::token::IN); }
":"          { EMIT(yy::Parser::token::COLON); }
"int"        { EMIT(yy::Parser::token::INT); }
"rat"        { EMIT(yy::Parser::token::RAT); }
"text"       { EMIT(yy::Parser::token::TEXT); }
{id}         { 
               lval->emplace<std::string>(yytext);
               EMIT(yy::Parser::token::ID);
             }
"="          { EMIT(yy::Parser::token::ASSIGN); }
";"          { EMIT(yy::Parser::token::SEMICOLON); }
"("          { EMIT(yy::Parser::token::LPAREN); }
")"          { EMIT(yy::Parser::token::RPAREN); }
"+"          { EMIT(yy::Parser::token::PLUS); }
"-"          { EMIT(yy::Parser::token::MINUS); }
"/"          { EMIT(yy::Parser::token::DIV); }
"*"          { EMIT(yy::Parser::token::TIMES); }
"%"          { EMIT(yy::Parser::token::MOD); }
{integer}    {
                lval->emplace<int>(std::strtol(yytext, nullptr, 10));
                EMIT(yy::Parser::token::INTEGER);
             }
{rational}   {
                lval->emplace<double>(std::strtod(yytext, nullptr));
                EMIT(yy::Parser::token::RATIONAL);
             }
{string}     {
                lval->emplace<std::string>(yytext+1, yyleng-2);
                EMIT(yy::Parser::token::STRING);
             }
.            { EMIT(yy::Parser::token::YYerror); }

%%

