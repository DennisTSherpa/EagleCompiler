/*
 * main.cpp
 * A compiler for Simple Eagle
 * Author: Dennis Sherpa - sherpad@bc.edu
 */

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>

#include "cg.h"
#include "ir.h"
#include "lexer.h"
#include "parser.h"
#include "semantics.h"
#include "utility.h"

struct Args {
    bool print_ast = false, success = false,
         print_ir = false, mac_compile = false,
         file_read = false;
    std::string file_name;
};

void get_args(int argc, char * argv[], Args& args, std::istream *& in_file) {
    for (int arg_idx = 1; arg_idx < argc; ++arg_idx) {
        if (argv[arg_idx][0] == '-') {
            if (argv[arg_idx][1] != '\0' &&
                argv[arg_idx][2] == '\0') {
                switch(argv[arg_idx][1]) {
                    case 'p':
                        args.print_ast = true;
                        break;
                    case 'r':
                        args.success = true;
                        break;
                    case 'i':
                        args.print_ir = true;
                        break;
                    case 'm':
                        args.mac_compile = true;
                        break;
                    default:
                        std::cerr << "Unknown argument." << std::endl;
                        exit(EXIT_FAILURE);
                }
            } else {
                std::cerr << "Unknown argument." << std::endl;
                exit(EXIT_FAILURE);
            }
        } else {
            if (args.file_read == true) {
                std::cerr << "More than 1 input file cannot be given."
                    << std::endl;
                exit(EXIT_FAILURE);
            }
            const char * in_file_name = argv[arg_idx];
            in_file = new std::ifstream(in_file_name);
            if (!*in_file) {
                std::cerr << "Failed to open input file "
                    << in_file_name << std::endl;
                exit(EXIT_FAILURE);
            }
            args.file_read = true;
            args.file_name = in_file_name;
        }
    }
}

int main(int argc, char * argv[]) {
    std::istream * in_file;
    Args args;
    get_args(argc, argv, args, in_file);
    if (args.file_read == false) {
        std::cerr << "Input file must be provided."
            << std::endl;
        exit(EXIT_FAILURE);
    }
    Scanner::Lexer lexer(in_file);
    std::shared_ptr<Eagle::Expr> ast_var;
    yy::Parser parser(lexer, ast_var);
    if (parser.parse() == 0) {
        if (args.success == true) {
            std::cout << "Parsing completed successfully." << std::endl;
        }
        if (ast_var) {
            Semantics::TypeChecker checker(ast_var.get());
            if (checker.check_program()) {
                if (args.success == true) {
                    std::cout << "Program has passed type checking." << std::endl;
                }
                // Translates the ast into an Intermediate Representation
                // and prints it
                IR::Translator translator(ast_var);
                std::shared_ptr<IR::Function> ir_function = translator.translate();
                if (args.print_ir == true) {
                    translator.print_ir();
                }
                // Translates the IR into x86-64 Assembly code
                CG::Emitter emitter(ir_function, args.file_name.c_str(), "",
                        args.mac_compile);
                emitter.emit();
            } else {
                std::cerr << "Program has failed type checking." << std::endl;
                return EXIT_FAILURE;
            }
        }
        if (args.print_ast == true) {
            if (ast_var) {
                Utility::print_tree(ast_var.get(), "ast.dot");
            } else {
                std::cout << "AST is empty." << std::endl;
            }
        }
    } else {
        std::cerr << "Parsing failed." << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
