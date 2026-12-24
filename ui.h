#ifndef UI_H
#define UI_H

#include <iostream>
#include <stdlib.h>
#include <filesystem>

#include <sysutils.hpp>

#include "path.h"
#include "utils.h"
#include "config.h"

#ifdef _WIN32
    #include <process.h>
    #define execvp _execvp
#else
    #include <unistd.h>
#endif


namespace ui_ {
    using namespace std;
    using namespace std::filesystem;

    char getch() {
        cout << "IAS [" << sys::whoami() <<"] # ";
        char ch;
        std::cin >> ch;
        return ch;
    }

    void ls_apps(vector<string> catalog) {
        " == IAS Catalog == \n"_pln;
        for (int i = 0; i < catalog.size(); i++) {
            std::cout << utils_::u64_to_base62(i) << ": " << catalog[i] << "\n";
        }
        "?: list the IAS catalog"_pln;
        "^C: exit IAS to the shell"_pln;
        "!: restart IAS"_pln;
        "~: edit the IAS catalog"_pln;
        "`: edit the IAS configuration"_pln;
    }

    void main_(int argc, char* argv[]) {
        vector<string> cfg = config_::get_conf();
        string txt_edit = cfg[0];
        path app_cat_path = utils_::get_home_dir() / ".config" / "IAS" / "catalog.txt";
        path app_conf_path = utils_::get_home_dir() / ".config" / "IAS" / "config.txt";

        " == IvanOS Application System == "_pln;
        while (1) {
            vector catalog = path_::get_ls();
            if (catalog[0] == "error." && catalog.size() == 1) {
                "Error: an error seems to have ocurred while accessing the IAS Catalog\nlocated at <home directory>/.config/IAS/catalog.txt."_eln;
                exit(1);
            }
            char ch = getch();
            if (ch == '?') {
                ls_apps(catalog);
                continue;
            } else if (ch == '!') {
                execvp(argv[0], argv);
            } else if (ch == '~') {
                string cmd = static_cast<string>(txt_edit) + string(" ");
                cmd += app_cat_path.string();
                system(cmd.c_str());
                continue;
            } else if (ch == '`') {
                string cmd = static_cast<string>(txt_edit) + string(" ");
                cmd += app_conf_path.string();
                system(cmd.c_str());
                continue;
            } else if (ch == ' ') {
                system("make");
                continue;
            }
            uint64_t index = utils_::base62_to_u64(ch);
            if (index >= catalog.size() || catalog[index].empty()) {
                "Error: not a valid entry in the IAS catalog.\nType '?' to see the catalog."_eln;
            }
            system(catalog[index].c_str());
        }
    }
}

#endif