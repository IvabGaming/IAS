#ifndef PATH_H
#define PATH_H

#include <filesystem>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

#include "utils.h"

namespace path_ {
    using namespace std;
    using namespace std::filesystem;

    string handle_stream(ifstream& file) {
        if (file) {
            ostringstream ss;
            ss << file.rdbuf();
            string content = ss.str();
            return content;
        }
        return "error.";
    }

    vector<string> split(const string& str, const string& delimiter) {
        vector<string> tokens;
        size_t start = 0;
        size_t end = str.find(delimiter);
    
        while (end != string::npos) {
            tokens.push_back(str.substr(start, end - start));
            start = end + delimiter.length();
            end = str.find(delimiter, start);
        }
    
        tokens.push_back(str.substr(start));
        return tokens;
    }

    vector<string> get_ls() {
        path app_cat_path = utils_::get_home_dir() / ".config" / "IAS" / "catalog.txt";
        ifstream file(app_cat_path);
        if (!file.is_open()) return { "error." };
        string cat_str = utils_::trim(handle_stream(file));
        cat_str.erase(std::remove(cat_str.begin(), cat_str.end(), '\r'), cat_str.end());
        vector<string> app_cat = split(cat_str, "\n");
        if (!app_cat.empty() && app_cat.back().empty()) {
            app_cat.pop_back();
        } 
        file.close();
        return app_cat;
    }
}

#endif