#ifndef NO_UI_H
#define NO_UI_H

#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <vector>
#include <string>

#include "utils.h"
#include "path.h"

namespace no_ui_ {
    void main_(int argc, char* argv[]) {
        "IAS No-UI mode"_pln;
        if (!strcmp(argv[1], "app")) {
            if (!argv[2]) {
                "No app specified."_eln;
                exit(1);
            }
            std::cout << "Launching app " << argv[2] << "..." << std::endl;
            std::vector<std::string> catalog = path_::get_ls();
            if (catalog[0] == "error." && catalog.size() == 1) {
                "Error: an error seems to have ocurred while accessing the IAS Catalog\nlocated at <home directory>/.config/IAS/catalog.txt."_eln;
                exit(1);
            }
            uint64_t index = utils_::base62_to_u64(argv[2]);
            if (index >= catalog.size() || catalog[index].empty()) {
                "Error: not a valid entry in the IAS catalog."_eln;
                exit(1);
            }
            system(catalog[index].c_str());
        } else {
            std::cerr << "Error: unknown command: \"" << argv[1] << "\"." << std::endl;
            exit(1);
        }
    }
}

#endif