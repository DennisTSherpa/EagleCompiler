/*
 * semantics.cpp
 * Author: Dennis Sherpa - sherpad@bc.edu
 */

#include <iostream>

#include "eagle.h"
#include "semantics.h"
#include "utility.h"

namespace Semantics {
    // public functions
    TypeChecker::TypeChecker(const Eagle::Expr * ast) {
        TypeChecker::ast = ast;
    }

    bool TypeChecker::check_program() {
        Eagle::DataType type = type_of(static_cast<const Eagle::Expr *>(ast));
        if (type != Eagle::kInt) {
            error(ast);
            std::cerr << "Program must return an integer status code." << std::endl;
        }
        return TypeChecker::check_ok;
    }

    // private functions
    void TypeChecker::check(const Eagle::DefSeq * def_seq) {
        for (std::shared_ptr<Eagle::Def> def : def_seq->get_definitions()) {
            TypeChecker::check(def.get());
        }
    }

    void TypeChecker::check(const Eagle::Def * def) {
        Eagle::DataType declared = def->get_var_decl()->get_type()->get_type();
        Eagle::DataType actual = type_of(def->get_value().get());
        if (declared != actual) {
            error(def);
            std::cerr << "Type mismatch:" << std::endl;
            std::cerr << "Declaration has type " << Utility::var_type_names[declared] << "." << std::endl;
            std::cerr << "Initialization has type " << Utility::var_type_names[actual] << "." << std::endl;
        }
        std::string name = def->get_var_decl()->get_var_expr()->get_id();
        (*symbol_tables.back())[name] = declared;
    }

    Eagle::DataType TypeChecker::type_of(const Eagle::Expr * expr) {
        switch (expr->kind()) {
            case Eagle::kIntNumLiteral:
                return Eagle::kInt;
            case Eagle::kRatNumLiteral:
                return Eagle::kRat;
            case Eagle::kStringLiteral:
                return Eagle::kText;
            case Eagle::kVarExpr:
                return type_of(static_cast<const Eagle::VarExpr *>(expr));
            case Eagle::kBinOpExpr:
                return type_of(static_cast<const Eagle::BinOpExpr *>(expr));
            case Eagle::kLetExpr:
                return type_of(static_cast<const Eagle::LetExpr *>(expr));
            default:
                return Eagle::kInt;
        }
    }

    Eagle::DataType TypeChecker::type_of(const Eagle::LetExpr * let_expr) {
        symbol_tables.push_back(std::make_unique<SymbolTable>());
        check(let_expr->get_definitions().get());
        Eagle::DataType type = type_of(let_expr->get_expression().get());
        symbol_tables.pop_back();
        return type;
    }

    Eagle::DataType TypeChecker::type_of(const Eagle::BinOpExpr * bin_op_expr) {
        const Eagle::Expr * left = bin_op_expr->get_left_operand().get();
        const Eagle::Expr * right = bin_op_expr->get_right_operand().get();
        Eagle::DataType left_type = type_of(left);
        Eagle::DataType right_type = type_of(right);
        if (left_type == Eagle::kText || right_type == Eagle::kText) {
            if (left_type == Eagle::kText) {
                error(left);
                std::cerr << "Arithmetic does not support text operands." << std::endl;
            }
            if (right_type == Eagle::kText) {
                error(right);
                std::cerr << "Arithmetic does not support text operands." << std::endl;
            }
        } else if (left_type != right_type) {
            error(bin_op_expr);
            std::cerr << "LHS does not equal RHS." << std::endl;
        }
        return left_type;
    }

    Eagle::DataType TypeChecker::type_of(const Eagle::VarExpr * var) {
        std::string name = var->get_id();
        for (int index = (int)symbol_tables.size() - 1; index >= 0; --index) {
            if (symbol_tables[index]->count(name)) {
                return symbol_tables[index]->at(name);
            }
        }
        error(var);
        std::cerr << "Undeclared variable " << name << "." << std::endl;
        return Eagle::kInt;
    }

    void TypeChecker::error(const Eagle::Node * node) {
        std::cerr << "Semantic error at " << node->get_location() << std::endl;
        check_ok = false;
    }
}
