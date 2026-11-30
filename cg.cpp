/*
 * cg.cpp
 * Function definitions of cg.h
 * Author: Dennis Sherpa - sherpad@bc.edu
 */

#include <fstream>
#include <iostream>
#include <sstream>

#include "cg.h"

namespace CG {
    static const std::unordered_map<IR::OperationType, std::string> op_codes = {
        {IR::kAdd, "add"},
        {IR::kSub, "sub"},
        {IR::kMul, "imul"},
        {IR::kDiv, "idiv"},
        {IR::kMod, "idiv"},
        {IR::kLoad, "mov"},
        {IR::kStore, "mov"}
    };

    static const std::unordered_map<size_t, std::string> size_suffixes = {
        {1, "b"}, {2, "w"}, {4, "l"}, {8, "q"}
    };

    static const std::unordered_map<IR::CallerSavedReg, std::string> reg_names = {
        {IR::kA, "ax"}, {IR::kC, "cx"}, {IR::kD, "dx"},
        {IR::kSi, "si"}, {IR::kDi, "di"},
        {IR::k8, "r8"}, {IR::k9, "r9"}, {IR::k10, "r10"}, {IR::k11, "r11"}
    };

    static const std::unordered_map<size_t, std::string> reg_prefixes = {
        {2, ""}, {4, "e"}, {8, "r"}
    };

    static const std::unordered_map<size_t, std::string> numbered_reg_suffixes = {
        {2, "w"}, {4, "d"}, {8, ""}
    };

    Emitter::Emitter(
            std::shared_ptr<IR::Function>& function,
            const char * input_file_name,
            const std::string&,
            bool for_mac
            ) : function(function),
        input_file_name(input_file_name),
        for_mac(for_mac) {}

    void Emitter::emit() {
        std::string name(input_file_name);
        size_t dot = name.rfind('.');
        if (dot != std::string::npos) {
            name = name.substr(0, dot);
        }
        out_file = std::make_unique<std::ofstream>(name + ".s");
        emit_assembler_header();
        emit_prologue();
        for (auto& op : function->instructions) {
            emit_instruction(op.get());
        }
        emit_epilogue();
    }

    void Emitter::emit_assembler_header() {
        std::string function_label = for_mac ? "_main" : "main";
        *out_file << "\t.text\n";
        *out_file << "\t.globl\t" << function_label << "\n";
        *out_file << function_label << ":\n";
    }

    void Emitter::emit_prologue() {
        *out_file << "\tpushq\t%rbp\n";
        *out_file << "\tmovq\t%rsp, %rbp\n";
    }
    
    void Emitter::emit_operand(IR::Operand& operand) {
        switch (operand.type) {
            case IR::kImm:
                *out_file << "$" << static_cast<long long>(operand.value.i);
                break;
            case IR::kReg:
                if (operand.value.reg >= IR::k8) {
                    *out_file << "%" << reg_names.at(operand.value.reg)
                        << numbered_reg_suffixes.at(operand.size);
                } else {
                    *out_file << "%" << reg_prefixes.at(operand.size)
                        << reg_names.at(operand.value.reg);
                }
                break;
            case IR::kMem:
                *out_file << "-" << operand.value.i << "(%rbp)";
                break;
        }
    }

    void Emitter::emit_instruction(IR::Operation * op) {
        switch (op->type) {
            case IR::kExtend:
                *out_file << "\t" << (op->size == 8 ? "cqto" : "cltd") << "\n";
                break;
            case IR::kDiv:
            case IR::kMod:
                *out_file << "\t" << op_codes.at(op->type)
                    << size_suffixes.at(op->size) << "\t";
                emit_operand(op->src);
                *out_file << "\n";
                break;
            default:
                *out_file << "\t" << op_codes.at(op->type)
                    << size_suffixes.at(op->size) << "\t";
                emit_operand(op->src);
                *out_file << ", ";
                emit_operand(op->dst);
                *out_file << "\n";
                break;
        }
    }

    void Emitter::emit_epilogue() {
        *out_file << "\tleave\n";
        *out_file << "\tret\n";
        if (!for_mac) {
            *out_file << "\t.section\t.note.GNU-stack,\"\",@progbits\n";
        }
    }
}
