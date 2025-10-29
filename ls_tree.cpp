#include <string>
#include "headers.hpp"
#include <filesystem>
#include <iostream>
#include <fstream>
#include <zlib.h>

using namespace std::filesystem;

void ls_tree_with_flag_fun(string flag, string file_sha)
{
    cat_file_fun("--name-only", file_sha);
}

void ls_tree_fun(string file_sha)
{
    cat_file_fun("--only-tree", file_sha);
}