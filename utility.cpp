#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <unordered_set>

#include "eagle.h"
#include "utility.h"

namespace Utility {

const char * node_kind_names[] = {
    "Node",
    "Expr",
    "LetExpr",
    "IntNumLiteral",
    "RatNumLiteral",
    "StringLiteral",
    "VarExpr",
    "BinOpExpr",
    "DefSeq",
    "Def",
    "VarDecl",
    "Type"
};

const char * var_type_names[] = {
    "int",
    "rat",
    "text"
};

const char * op_kind_names[] = {
    "+",
        "-",
        "*",
        "/",
        "%"
};

void print_tree(
        const Eagle::Node * const program,
        const char * file_name
        ) {
    std::ofstream out_file(file_name);
    std::queue<const Eagle::Node *> queue;
    std::unordered_set<const Eagle::Node *> nodes;
    out_file << "digraph Eagle_AST {" << std::endl;
    queue.push(program);
    while (!queue.empty()) {
        const Eagle::Node * node = queue.front();
        queue.pop();
        std::ostringstream oss;
        oss << "n" << std::hex << node;
        std::string node_name = oss.str();
        const Eagle::Expr * expr_node = nullptr;
        const Eagle::LetExpr * let_expr_node = nullptr;
        const Eagle::DefSeq * def_seq_node = nullptr;
        const Eagle::Def * def_node = nullptr;
        const Eagle::VarDecl * var_decl_node = nullptr;
        const Eagle::VarExpr * var_node = nullptr;
        const Eagle::Type * type_node = nullptr;
        const Eagle::IntNumLiteral * int_num_literal_node = nullptr;
        const Eagle::BinOpExpr * bin_op_expr_node = nullptr;
        if (!nodes.count(node)) {
            out_file << "\t" << node_name <<
                " [label=\"" << node_kind_names[node->kind()] <<
                " (" << std::dec << node->get_location() << ")";
            switch (node->kind()) {
                case Eagle::NodeKind::kIntNumLiteral:
                    int_num_literal_node =
                        static_cast<const Eagle::IntNumLiteral *>(node);
                    out_file << "\\n" << int_num_literal_node->get_value();
                    break;
                case Eagle::NodeKind::kVarExpr:
                    var_node = static_cast<const Eagle::VarExpr *>(node);
                    out_file << "\\n" << var_node->get_id();
                    break;
                case Eagle::NodeKind::kType:
                    type_node = static_cast<const Eagle::Type *>(node);
                    out_file << "\\n" << var_type_names[type_node->get_type()];
                    break;
                case Eagle::NodeKind::kBinOpExpr:
                    bin_op_expr_node = static_cast<const Eagle::BinOpExpr *>(node);
                    out_file << "\\n" << op_kind_names[bin_op_expr_node->get_op_kind()];
                    break;
                default:
                    break;
            }
            out_file << "\"];" << std::endl;
            nodes.insert(node);
        }
        switch (node->kind()) {
            case Eagle::NodeKind::kLetExpr:
                let_expr_node = static_cast<const Eagle::LetExpr *>(node);
                def_seq_node =
                    static_cast<const Eagle::DefSeq *>(let_expr_node->get_definitions().get());
                expr_node =
                    static_cast<const Eagle::Expr *>(let_expr_node->get_expression().get());
                out_file << "\t" << node_name <<
                    " -> n" << std::hex << def_seq_node <<
                    ";" << std::endl;
                queue.push(def_seq_node);
                out_file << "\t" << node_name <<
                    " -> n" << std::hex << expr_node <<
                    ";" << std::endl;
                queue.push(expr_node);
                break;
            case Eagle::NodeKind::kDefSeq:
                def_seq_node =
                    static_cast<const Eagle::DefSeq *>(node);
                for (std::shared_ptr<Eagle::Def> def_ptr : def_seq_node->get_definitions()) {
                    def_node = def_ptr.get();
                    out_file << "\t" << node_name <<
                        " -> n" << std::hex << def_node <<
                        ";" << std::endl;
                    queue.push(def_node);
                }
                break;
            case Eagle::NodeKind::kDef:
                def_node =
                    static_cast<const Eagle::Def *>(node);
                var_decl_node = def_node->get_var_decl().get();
                expr_node = def_node->get_value().get();
                out_file << "\t" << node_name <<
                    " -> n" << std::hex << var_decl_node <<
                    ";" << std::endl;
                queue.push(var_decl_node);
                out_file << "\t" << node_name <<
                    " -> n" << std::hex << expr_node <<
                    ";" << std::endl;
                queue.push(expr_node);
                break;
            case Eagle::NodeKind::kVarDecl:
                var_decl_node =
                    static_cast<const Eagle::VarDecl *>(node);
                var_node = var_decl_node->get_var_expr().get();
                out_file << "\t" << node_name <<
                    " -> n" << std::hex << var_node <<
                    ";" << std::endl;
                queue.push(var_node);
                type_node = var_decl_node->get_type().get();
                out_file << "\t" << node_name <<
                    " -> n" << std::hex << type_node <<
                    ";" << std::endl;
                queue.push(type_node);
                break;
            case Eagle::NodeKind::kBinOpExpr:
                bin_op_expr_node =
                    static_cast<const Eagle::BinOpExpr *>(node);
                expr_node = bin_op_expr_node->get_left_operand().get();
                out_file << "\t" << node_name <<
                    " -> n" << std::hex << expr_node <<
                    ";" << std::endl;
                queue.push(expr_node);
                expr_node = bin_op_expr_node->get_right_operand().get();
                out_file << "\t" << node_name <<
                    " -> n" << std::hex << expr_node <<
                    ";" << std::endl;
                queue.push(expr_node);
                break;
            default:
                break;
        }
    }
    out_file << "}" << std::endl;
    out_file.close();
}
};
