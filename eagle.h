/*
 * eagle.h
 * Author: Amittai Aviram - aviram@cslabv2.bc.edu
 */

#pragma once

#include <memory>
#include <vector>

#include "location.h"

namespace Eagle {

    enum NodeKind {
        kNode,
        kExpr,
        kLetExpr,
        kIntNumLiteral,
        kRatNumLiteral,
        kStringLiteral,
        kVarExpr,
        kBinOpExpr,
        kDefSeq,
        kDef,
        kVarDecl,
        kType
    };

    enum DataType {
        kInt,
        kRat,
        kText
    };

    enum OpKind {
        kPlus,
        kMinus,
        kTimes,
        kDiv,
        kMod
    };

    class Node {
        public:
            Node(yy::location& loc);
            virtual ~Node();
            virtual NodeKind kind() const;
            yy::location get_location() const;
        private:
            yy::location loc;
    };

    class Expr : public Node {
        public:
            Expr(yy::location& loc);
    };

    class IntNumLiteral : public Expr {
        public:
            IntNumLiteral(int value, yy::location& loc);
            NodeKind kind() const override;
            int get_value() const;
        private:
            int value;
    };

    class RatNumLiteral : public Expr {
        public:
            RatNumLiteral(double value, yy::location& loc);
            NodeKind kind() const override;
            double get_value() const;
        private:
            double value;
    };

    class StringLiteral : public Expr {
        public:
            StringLiteral(std::string& value, yy::location& loc);
            NodeKind kind() const override;
            std::string get_value() const;
        private:
            std::string value;
    };

    class VarExpr : public Expr {
        public:
            VarExpr(std::string& id, yy::location& loc);
            NodeKind kind() const override;
            std::string get_id() const;
        private:
            std::string id;
    };

    class Type : public Node {
        public:
            Type(DataType type, yy::location& loc);
            NodeKind kind() const override;
            DataType get_type() const;
        private:
            DataType type;
    };

    class BinOpExpr : public Expr {
        public:
            BinOpExpr(
                    std::shared_ptr<Expr> left_operand,
                    std::shared_ptr<Expr> right_operand,
                    OpKind op_kind,
                    yy::location& loc
                    );
            NodeKind kind() const override;
            std::shared_ptr<Expr> get_left_operand() const;
            std::shared_ptr<Expr> get_right_operand() const;
            OpKind get_op_kind() const;
        private:
            std::shared_ptr<Expr> left_operand;
            std::shared_ptr<Expr> right_operand;
            OpKind op_kind;
    };

    class VarDecl : public Node {
        public:
            VarDecl(
                    std::shared_ptr<VarExpr> var, std::shared_ptr<Type> type,
                    yy::location& loc
                    );
            NodeKind kind() const;
            std::shared_ptr<VarExpr> get_var_expr() const;
            std::shared_ptr<Type> get_type() const;
        private:
            std::shared_ptr<VarExpr> var_expr;
            std::shared_ptr<Type> type;
    };

    class Def : public Node {
        public:
            Def(
                    std::shared_ptr<VarDecl> var_decl,
                    std::shared_ptr<Expr> value,
                    yy::location& loc
               );
            NodeKind kind() const;
            std::shared_ptr<VarDecl> get_var_decl() const;
            std::shared_ptr<Expr> get_value() const;
        private:
            std::shared_ptr<VarDecl> var_decl;
            std::shared_ptr<Expr> value;
    };

    class DefSeq : public Node {
        public:
            DefSeq(std::shared_ptr<Def> def, yy::location& loc);
            NodeKind kind() const;
            void add_def(std::shared_ptr<Def> def);
            const std::vector<std::shared_ptr<Def>>& get_definitions() const;
        private:
            std::vector<std::shared_ptr<Def>> definitions;
    };

    class LetExpr : public Expr {
        public:
            LetExpr(
                    std::shared_ptr<DefSeq> definitions,
                    std::shared_ptr<Expr> expression,
                    yy::location& loc
                   );
            NodeKind kind() const override;
            std::shared_ptr<DefSeq> get_definitions() const;
            std::shared_ptr<Expr> get_expression() const;
        private:
            std::shared_ptr<DefSeq> definitions;
            std::shared_ptr<Expr> expression;
    };

};

