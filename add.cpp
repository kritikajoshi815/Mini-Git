#include "headers.hpp"
#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include <filesystem>

using namespace std;
using namespace std::filesystem;
void add_fun(vector<string> staging_area_files)
{
    ofstream index_content(".git/index", ios::app);
    if (!index_content)
    {
        cout << "ERROR: In opening index file" << endl;
        return;
    }
    for (const auto &new_file_path : staging_area_files)
    {
        // cout << new_file_path << endl;
        if (!exists(new_file_path) || !is_regular_file(new_file_path))
        {
            // cout << "in continue" << endl;
            continue;
        }
        string file_contents_binary = read_file(new_file_path);
        // if (file_contents_binary.empty())
        // {
        //     cout << "empty" << endl;
        //     return;
        // }
        // cout << file_contents_binary << endl;
        string header = "blob " + to_string(file_contents_binary.size()) + '\0';
        // cout << "header is " << header << endl;
        string sha1_content = header + file_contents_binary;

        // // sha-1 calculation
        string hashed_value = sha_calculation_fun(sha1_content);
        vector<unsigned char> compressed_output = compress_fun(sha1_content);
        blob_obj(hashed_value, compressed_output);

        string permissions = "100644";
        index_content << permissions << " " << hashed_value << " " << new_file_path << '\n';
    }
}