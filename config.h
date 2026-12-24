#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <vector>
#include <filesystem>

#include "path.h"
#include "utils.h"

namespace config_ {
    using namespace std;
    using namespace std::filesystem;

    vector<string> get_conf() {
        path app_cat_path = utils_::get_home_dir() / ".config" / "IAS" / "config.txt";
        ifstream file(app_cat_path);
        if (!file.is_open() || !exists(app_cat_path)) return { "error." };
        string cat_str = utils_::trim(path_::handle_stream(file));
        vector<string> app_cat = path_::split(cat_str, "\n");
        file.close();
        return app_cat;
    }
}

#endif