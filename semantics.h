#pragma once

#include <memory>
#include <unordered_map>

#include "eagle.h"

namespace Semantics {
    typedef std::unordered_map<std::string, Eagle::DataType> SymbolTable;
    typedef std::unique_ptr<SymbolTable> SymbolTablePtr;

    class TypeChecker {
        public:
            TypeChecker(const Eagle::Expr * ast);
            bool check_program();
        private:
            void check(const Eagle::DefSeq * def_seq);
            void check(const Eagle::Def * def);
            Eagle::DataType type_of(const Eagle::Expr * expr);
            Eagle::DataType type_of(const Eagle::LetExpr * let_expr);
            Eagle::DataType type_of(const Eagle::BinOpExpr * bin_op_expr);
            Eagle::DataType type_of(const Eagle::VarExpr * var_expr);
            void error(const Eagle::Node * node);

            const Eagle::Expr * ast;
            bool check_ok = true;
            std::vector<SymbolTablePtr> symbol_tables;
    };
};

