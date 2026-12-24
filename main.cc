// -- IvanOS Application System --
#include "ui.h"
#include "no_ui.h"

int main(int argc, char* argv[]) {
    if (argc == 1) {
        ui_::main_(argc, argv);
    } else if (argc > 1) {
        no_ui_::main_(argc, argv);
    }
    return 0;
}