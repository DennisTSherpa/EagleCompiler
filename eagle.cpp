/*
 * eagle.cpp
 * Author: Dennis Sherpa - sherpad@bc.edu
 */

#include <string>
#include <vector>

#include "eagle.h"

namespace Eagle {
    // Node class definitions
    Node::Node(yy::location& loc) : loc(loc) {}

    Node::~Node() {}

    NodeKind Node::kind() const {
        return NodeKind::kNode;
    }

    yy::location Node::get_location() const {
        return loc;
    }

    // Expr class definitions
    Expr::Expr(yy::location& loc) : Node(loc) {}

    // IntNumLiteral class definitions
    IntNumLiteral::IntNumLiteral(
        int value,
        yy::location& loc
        ) : Expr(loc), value(value) {}

    NodeKind IntNumLiteral::kind() const {
        return NodeKind::kIntNumLiteral;
    }

    int IntNumLiteral::get_value() const {
        return value;
    }

    // RatNumLiteral class definitions
    RatNumLiteral::RatNumLiteral(
        double value,
        yy::location& loc
        ) : Expr(loc), value(value) {}

    NodeKind RatNumLiteral::kind() const {
        return NodeKind::kRatNumLiteral;
    }

    double RatNumLiteral::get_value() const {
        return value;
    }

    // StringLiteral class definitions
    StringLiteral::StringLiteral(
        std::string& value,
        yy::location& loc
        ) : Expr(loc), value(value) {}

    NodeKind StringLiteral::kind() const {
        return NodeKind::kStringLiteral;
    }

    std::string StringLiteral::get_value() const {
        return value;
    }

    // VarExpr class definitions
    VarExpr::VarExpr(
        std::string& id,
        yy::location& loc
        ) : Expr(loc), id(id) {}

    NodeKind VarExpr::kind() const {
        return NodeKind::kVarExpr;
    }

    std::string VarExpr::get_id() const {
        return id;
    }

    // Type class definitions
    Type::Type(
        DataType type,
        yy::location& loc
        ) : Node(loc), type(type) {}

    NodeKind Type::kind() const {
        return NodeKind::kType;
    }

    DataType Type::get_type() const {
        return type;
    }

    // BinOpExpr class definitions
    BinOpExpr::BinOpExpr(
        std::shared_ptr<Expr> left_operand,
        std::shared_ptr<Expr> right_operand,
        OpKind op_kind,
        yy::location& loc
        ) : Expr(loc),
            left_operand(left_operand),
            right_operand(right_operand),
            op_kind(op_kind) {}

    NodeKind BinOpExpr::kind() const {
        return NodeKind::kBinOpExpr;
    }

    std::shared_ptr<Expr> BinOpExpr::get_left_operand() const {
        return left_operand;
    }

    std::shared_ptr<Expr> BinOpExpr::get_right_operand() const {
        return right_operand;
    }

    OpKind BinOpExpr::get_op_kind() const {
        return op_kind;
    }

    // VarDecl class definitions
    VarDecl::VarDecl(
        std::shared_ptr<VarExpr> var,
        std::shared_ptr<Type> type,
        yy::location& loc
        ) : Node(loc), var_expr(var), type(type) {}

    NodeKind VarDecl::kind() const {
        return NodeKind::kVarDecl;
    }

    std::shared_ptr<VarExpr> VarDecl::get_var_expr() const {
        return var_expr;
    }

    std::shared_ptr<Type> VarDecl::get_type() const {
        return type;
    }

    // Def class definitions
    Def::Def(
        std::shared_ptr<VarDecl> var_decl,
        std::shared_ptr<Expr> value,
        yy::location& loc
        ) : Node(loc), var_decl(var_decl), value(value) {}

    NodeKind Def::kind() const {
        return NodeKind::kDef;
    }

    std::shared_ptr<VarDecl> Def::get_var_decl() const {
        return var_decl;
    }

    std::shared_ptr<Expr> Def::get_value() const {
        return value;
    }

    // DefSeq class definitions
    DefSeq::DefSeq(
        std::shared_ptr<Def> def,
        yy::location& loc
        ) : Node(loc) {
        definitions.push_back(def);
    }

    NodeKind DefSeq::kind() const {
        return NodeKind::kDefSeq;
    }

    void DefSeq::add_def(std::shared_ptr<Def> def) {
        definitions.push_back(def);
    }

    const std::vector<std::shared_ptr<Def>>& DefSeq::get_definitions() const {
        return definitions;
    }

    // LetExpr class definitions
    LetExpr::LetExpr(
        std::shared_ptr<DefSeq> definitions,
        std::shared_ptr<Expr> expression,
        yy::location& loc
        ) : Expr(loc), definitions(definitions), expression(expression) {}

    NodeKind LetExpr::kind() const {
        return NodeKind::kLetExpr;
    }

    std::shared_ptr<DefSeq> LetExpr::get_definitions() const {
        return definitions;
    }

    std::shared_ptr<Expr> LetExpr::get_expression() const {
        return expression;
    }
}
