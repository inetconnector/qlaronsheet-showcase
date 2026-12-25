#include <iostream>
#include "vrelonsheet.h"

int main() {
    uint64_t wb = vrelonsheet_wb_new();
    vrelonsheet_wb_set_cell(wb, 0, "A1", "100");
    vrelonsheet_wb_set_cell(wb, 0, "A2", "250");
    vrelonsheet_wb_set_cell(wb, 0, "A3", "=AVERAGE(A1:A2)");
    vrelonsheet_wb_recalc(wb);
    if (char* v = vrelonsheet_wb_get_cell(wb, 0, "A3")) {
        std::cout << "VrelonSheet C++ =AVERAGE(A1:A2) => " << v << "\n";
        vrelonsheet_free_str(v);
    }
    vrelonsheet_wb_close(wb);
    return 0;
}
