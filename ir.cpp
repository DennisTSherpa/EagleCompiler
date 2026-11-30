/*
 * ir.cpp
 * Translates a type-check Simple Eagle AST into an
 * Intermediate Representation (IR) and prints it.
 * Author: Dennis Sherpa - sherpad@bc.edu
 */

#include <iostream>
#include <sstream>

#include "ir.h"

namespace IR {
    // Register names, in CallerSavedReg order
    static const char * reg_names[] = {"A", "C", "D",
        "SI", "DI", "8", "9", "10", "11"
    };
    
    // Operation names, in OperationType order
    static const char * op_names[] = {"add", "sub",
        "mul", "div", "div", "extend", "load", "store"
    };

    // Helper functions
    static Operand imm_op(int value, size_t size) {
        Operand op;
        op.type = kImm;
        op.size = size;
        op.value.i = value;
        return op;
    }

    static Operand reg_op(CallerSavedReg reg, size_t size) {
        Operand op;
        op.type = kReg;
        op.size = size;
        op.value.reg = reg;
        return op;
    }

    static Operand mem_op(size_t offset, size_t size) {
        Operand op;
        op.type = kMem;
        op.size = size;
        op.value.i = offset;
        return op;
    }

    // struct Operand Definition
    std::string Operand::to_string() {
        std::ostringstream oss;
        switch (type) {
            case kImm:
                oss << "imm (" << size << ") $" 
                    << value.i;
                break;
            case kReg:
                oss << "reg (" << size << ") _" 
                    << reg_names[value.reg];
                break;
            case kMem:
                oss << "mem (" << size << ") -"
                    << value.i << "(_BP)";
                break;
        }
        return oss.str();
    }
    
    // struct Operation definitions
    Operation::Operation(OperationType type, size_t size) 
        : type(type), size(size) {}

    std::string Operation::to_string() {
        std::ostringstream oss;
        oss << op_names[type] << " [" << size << "]";
        if (type == kDiv || type == kMod) {
            oss << " " << src.to_string();
        } else if (type != kExtend) {
            oss << " " << src.to_string() << ", " 
                << dst.to_string();
        }
        return oss.str();
    }
    
    // struct Function definitions
    Function::Function(std::string name) : name(name) {}
    
    // class Translator definitions
    Translator::Translator(std::shared_ptr<Eagle::Expr>& program) 
        : ast(program) {}

    std::shared_ptr<Function> Translator::translate() {
        function = std::make_shared<Function>("main");
        function->var_tables.push_back(std::make_shared<VarTable>());
        Translator::translate(Translator::ast);
        return function;
    }

    void Translator::print_ir() {
        std::cout << "Function: " << function->name << std::endl;
        for (auto& op: function->instructions) {
            std::cout << op->to_string() << std::endl;
        }
    }

    size_t Translator::translate(std::shared_ptr<Eagle::Expr> expr) {
        switch (expr->kind()) {
            case Eagle::NodeKind::kLetExpr:
                return Translator::translate(
                        std::static_pointer_cast<Eagle::LetExpr>(expr)
                        );
            case Eagle::NodeKind::kVarExpr:
                return Translator::translate(
                        std::static_pointer_cast<Eagle::VarExpr>(expr)
                        );
            case Eagle::NodeKind::kBinOpExpr:
                return Translator::translate(
                        std::static_pointer_cast<Eagle::BinOpExpr>(expr)
                        );
            case Eagle::NodeKind::kIntNumLiteral:
                return Translator::translate(
                        std::static_pointer_cast<Eagle::IntNumLiteral>(expr)
                        );
            case Eagle::NodeKind::kRatNumLiteral:
                return Translator::translate(
                        std::static_pointer_cast<Eagle::RatNumLiteral>(expr)
                        );
            case Eagle::NodeKind::kStringLiteral:
                return Translator::translate(
                        std::static_pointer_cast<Eagle::StringLiteral>(expr)
                        );
            default:
                break;
        }
        return 0;
    }

    size_t Translator::translate(std::shared_ptr<Eagle::LetExpr> let_expr) {
        auto table = std::make_shared<VarTable>();
        table->max_offset = function->var_tables.back()->max_offset;
        function->var_tables.push_back(table);
        for (auto& def : let_expr->get_definitions()->get_definitions()) {
            std::string id = def->get_var_decl()->get_var_expr()->get_id();
            size_t size = 4;
            auto top = function->var_tables.back();
            top->max_offset += size;
            size_t offset = top->max_offset;
            top->size_offset[id] = {size, offset};
            auto init = def->get_value();
            if (init->kind() == Eagle::NodeKind::kIntNumLiteral) {
                int value = 
                    std::static_pointer_cast<Eagle::IntNumLiteral>
                    (init)->get_value();
                add_imm_store_op(value, offset, size);
            } else {
                translate(init);
                add_reg_store_op(kA, offset, size);
            }
        }
        size_t result = translate(let_expr->get_expression());
        function->var_tables.pop_back();
        return result;
    }

    size_t Translator::translate(std::shared_ptr<Eagle::VarExpr> var_expr) {
        size_t offset = 0;
        size_t size = get_var_info(var_expr, &offset);
        add_mem_load_op(offset, kA, size);
        return size;
    }

    size_t Translator::translate(std::shared_ptr<Eagle::BinOpExpr> bin_op_expr) {
        size_t size = translate(bin_op_expr->get_left_operand());
        Operand left = reg_op(kA, size);
        auto right_kind = bin_op_expr->get_right_operand()->kind();
        // If RHS does not need further computation, then it is simple
        if (right_kind == Eagle::NodeKind::kIntNumLiteral ||
            right_kind == Eagle::NodeKind::kVarExpr) {
            return translate_simple_bin_op(bin_op_expr, left);
        }
        // Else it is complex
        return translate_complex_bin_op(bin_op_expr, left);
    }

    size_t Translator::translate(std::shared_ptr<Eagle::IntNumLiteral> num) {
        add_imm_load_op(num->get_value(), kA, 4);
        return 4;
    }

    size_t Translator::translate(std::shared_ptr<Eagle::RatNumLiteral>) {
        std::cerr << "Unimplemented" << std::endl;
        return 0;
    }

    size_t Translator::translate(std::shared_ptr<Eagle::StringLiteral>) {
        std::cerr << "Unimplemented" << std::endl;
        return 0;
    }

    size_t Translator::translate_simple_bin_op(
           std::shared_ptr<Eagle::BinOpExpr> bin_op_expr,
           Operand left_operand
           ) {
        size_t size = left_operand.size;
        auto right = bin_op_expr->get_right_operand();
        OperationType type =
            static_cast<OperationType>(bin_op_expr->get_op_kind());
        Operand src;
        if (right->kind() == Eagle::NodeKind::kIntNumLiteral) {
            int value = 
                std::static_pointer_cast<Eagle::IntNumLiteral>
                (right)->get_value();
            src = imm_op(value, size);
        } else {
            size_t offset = 0;
            get_var_info(
                std::static_pointer_cast<Eagle::VarExpr>(right), &offset
                );
            src = mem_op(offset, size);
        }
        if (type == kDiv || type == kMod) {
            if (src.type == kImm) {
                add_imm_load_op(src.value.i, kC, size);
                src = reg_op(kC, size);
            }
            if (type == kDiv) {
                add_div_op(src, left_operand, size);
            } else {
                add_mod_op(src, left_operand, size);
            }
        } else {
            auto op = std::make_unique<Operation>(type, size);
            op->src = src;
            op->dst = left_operand;
            function->instructions.push_back(std::move(op));
        }
        return size;
    }

    size_t Translator::translate_complex_bin_op(
           std::shared_ptr<Eagle::BinOpExpr> bin_op_expr,
           Operand left_operand
           ) {
        size_t size = left_operand.size;
        OperationType type =
            static_cast<OperationType>(bin_op_expr->get_op_kind());
        add_stash_op(kA, size);
        translate(bin_op_expr->get_right_operand());
        Operand a = reg_op(kA, size);
        Operand c = reg_op(kC, size);
        if (type == kAdd || type == kMul) {
            add_unstash_op(kC, size);
            auto op = std::make_unique<Operation>(type, size);
            op->src = c;
            op->dst = a;
            function->instructions.push_back(std::move(op));
        } else if (type == kSub) {
            add_unstash_op(kC, size);
            auto op = std::make_unique<Operation>(type, size);
            op->src = a;
            op->dst = c;
            function->instructions.push_back(std::move(op));
            add_reg_load_op(kC, kA, size);
        } else {
            add_reg_load_op(kA, kC, size);
            add_unstash_op(kA, size);
            if (type == kDiv) {
                add_div_op(c, a, size);
            } else {
                add_mod_op(c, a, size);
            }
        }
        return size;
    }

    void Translator::add_mem_load_op(size_t offset, 
            CallerSavedReg reg, size_t size) {
        auto op = std::make_unique<Operation>(kLoad, size);
        op->src = mem_op(offset, size);
        op->dst = reg_op(reg, size);
        function->instructions.push_back(std::move(op));
    }

    void Translator::add_imm_load_op(int value,
            CallerSavedReg reg, size_t size) {
        auto op = std::make_unique<Operation>(kLoad, size);
        op->src = imm_op(value, size);
        op->dst = reg_op(reg, size);
        function->instructions.push_back(std::move(op));
    }

    void Translator::add_reg_load_op(CallerSavedReg from,
            CallerSavedReg to, size_t size) {
        auto op = std::make_unique<Operation>(kLoad, size);
        op->src = reg_op(from, size);
        op->dst = reg_op(to, size);
        function->instructions.push_back(std::move(op));
    }

    void Translator::add_imm_store_op(int value,
            size_t offset, size_t size) {
        auto op = std::make_unique<Operation>(kStore, size);
        op->src = imm_op(value, size);
        op->dst = mem_op(offset, size);
        function->instructions.push_back(std::move(op));
    }

    void Translator::add_reg_store_op(CallerSavedReg reg,
            size_t offset, size_t size) {
        auto op = std::make_unique<Operation>(kStore, size);
        op->src = reg_op(reg, size);
        op->dst = mem_op(offset, size);
        function->instructions.push_back(std::move(op));
    }
    
    void Translator::add_stash_op(CallerSavedReg reg, size_t size) {
        auto top = function->var_tables.back();
        top->max_offset += size;
        add_reg_store_op(reg, top->max_offset, size);
    }

    void Translator::add_unstash_op(CallerSavedReg reg, size_t size) {
        auto top = function->var_tables.back();
        add_mem_load_op(top->max_offset, reg, size);
        top->max_offset -= size;
    }

    void Translator::add_div_op(Operand& divisor, Operand&, size_t size) {
        function->instructions.push_back(std::make_unique<Operation>
                (kExtend, size));
        auto op = std::make_unique<Operation>(kDiv, size);
        op->src = divisor;
        function->instructions.push_back(std::move(op));
    }

    void Translator::add_mod_op(Operand& divisor, Operand&, size_t size) {
        function->instructions.push_back(std::make_unique<Operation>
                (kExtend, size));
        auto op = std::make_unique<Operation>(kMod, size);
        op->src = divisor;
        function->instructions.push_back(std::move(op));
        add_reg_load_op(kD, kA, size);
    }

    size_t Translator::get_var_info(
            std::shared_ptr<Eagle::VarExpr> var_expr, size_t * offset
            ) {
        std::string id = var_expr->get_id();
        for (size_t i = function->var_tables.size(); i >= 1; --i) {
            auto& table = function->var_tables[i - 1];
            auto it = table->size_offset.find(id);
            if (it != table->size_offset.end()) {
                *offset = it->second.second;
                return it->second.first;
            }
        }
        return 0;
    }
} 
