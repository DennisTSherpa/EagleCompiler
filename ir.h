#pragma once

#include <memory>
#include <unordered_map>

#include "eagle.h"
#include "semantics.h"

namespace IR {

    inline constexpr size_t kWordSize = 8;

    enum CallerSavedReg {
        kA,
        kC,
        kD,
        kSi,
        kDi,
        k8,
        k9,
        k10,
        k11
    };

    enum OperandType { kImm, kReg, kMem };

    struct Operand {
        OperandType type;
        int size;
        union {
            size_t i;
            CallerSavedReg reg;
        } value;
        std::string to_string();
    };

    // Follows the same order as Eagle::OpKind.
    enum OperationType {
        kAdd,
        kSub,
        kMul,
        kDiv,
        kMod,
        kExtend,
        kLoad,
        kStore
    };

    struct Operation {
        Operation(OperationType, size_t);
        OperationType type;
        size_t size;
        Operand src;
        Operand dst;
        std::string to_string();
    };

    struct VarTable {
        size_t max_offset = 0u;
        std::unordered_map<std::string, std::pair<size_t, size_t>> size_offset;
    };

    struct Function {
        Function(std::string name);
        std::string name;
        std::vector<std::shared_ptr<VarTable>> var_tables;
        std::vector<std::unique_ptr<Operation>> instructions;
    };

    class Translator {
        public:
            Translator(std::shared_ptr<Eagle::Expr>& program);
            std::shared_ptr<Function> translate();
            void print_ir();
        private:
            size_t translate(std::shared_ptr<Eagle::Expr>);
            size_t translate(std::shared_ptr<Eagle::LetExpr>);
            size_t translate(std::shared_ptr<Eagle::VarExpr>);
            size_t translate(std::shared_ptr<Eagle::BinOpExpr>);
            size_t translate(std::shared_ptr<Eagle::IntNumLiteral>);
            size_t translate(std::shared_ptr<Eagle::RatNumLiteral>);
            size_t translate(std::shared_ptr<Eagle::StringLiteral>);
            size_t translate_simple_bin_op(
                    std::shared_ptr<Eagle::BinOpExpr> bin_op_expr,
                    Operand left_operand
                    );
            size_t translate_complex_bin_op(
                    std::shared_ptr<Eagle::BinOpExpr> bin_op_expr,
                    Operand left_operand
                    );
            void add_mem_load_op(size_t, CallerSavedReg, size_t);
            void add_imm_load_op(int, CallerSavedReg, size_t);
            void add_reg_load_op(CallerSavedReg, CallerSavedReg, size_t);
            void add_imm_store_op(int value, size_t offset, size_t size);
            void add_reg_store_op(CallerSavedReg reg, size_t offset, size_t size);
            void add_stash_op(CallerSavedReg reg, size_t size);
            void add_unstash_op(CallerSavedReg reg, size_t size);
            void add_div_op(Operand&, Operand&, size_t size);
            void add_mod_op(Operand&, Operand&, size_t size);
            size_t get_var_info(std::shared_ptr<Eagle::VarExpr> var_expr, size_t * offset);

            std::shared_ptr<Eagle::Expr> ast;
            std::shared_ptr<Function> function;
    };
};
