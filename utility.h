#pragma once

namespace Eagle {
    class Node;
}

namespace Utility {
    void print_tree(
            const Eagle::Node * const program,
            const char * file_name
            );

    extern const char * node_kind_names[];
    extern const char * var_type_names[];
    extern const char * op_kind_names[];
}
