#pragma once

#include <fstream>
#include <memory>

#include "ir.h"

namespace CG {
    class Emitter {
        public:
            Emitter(
                    std::shared_ptr<IR::Function>&,
                    const char * input_file_name,
                    const std::string&,
                    bool for_mac = false
                    );
            void emit();
        private:
            void emit_assembler_header();
            void emit_prologue();
            void emit_operand(IR::Operand& operand);
            void emit_instruction(IR::Operation * op);
            void emit_epilogue();

            std::shared_ptr<IR::Function> function;
            // size_t function_num = 0;
            const char * input_file_name;
            std::unique_ptr<std::ofstream> out_file;
            bool for_mac;
    };
};
