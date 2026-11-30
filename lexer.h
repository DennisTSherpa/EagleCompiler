/* lexer.hpp
 * Definition of a class type (with inline implementations)
 * to serve as a bridge between Bison-generated C++ code for a parser
 * and Flex-generated C++ code for a scanner (lexical analyzer).
 * This bridge is necessary because the Bison code calls yylex, passing
 * to it a pointer to the object into which to store the value (yylval),
 * whereas Flex generates C++ source code that defines a class yyFlexLexer
 * whose yylex function takes no parameters.
 * Author: Amittai Aviram - aviram@bc.edu
 */
#pragma once

#ifndef __FLEX_LEXER_H
#include <FlexLexer.h>
#endif

#include "eagle.h"
#include "parser.h"


namespace Scanner {
    class Lexer;
}

class Scanner::Lexer : public yyFlexLexer {
    public:
        Lexer(std::istream * in = nullptr, std::ostream * out = nullptr)
            : yyFlexLexer(in, out)
        {}
        using yyFlexLexer::yylex;
        virtual int yylex(
                yy::Parser::semantic_type * const lval,
                yy::Parser::location_type * const lloc
                );
        // Text of the most recently returned token and the one before it
        std::string current_text;
        std::string previous_text;
};

