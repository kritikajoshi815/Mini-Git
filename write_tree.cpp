#include <string>
#include <vector>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <zlib.h>
#include "headers.hpp"

using namespace std;
using namespace std::filesystem;

class Tree_structure
{
public:
    string permissions;
    string file_type;
    string sha_value;
    string file_name;
    Tree_structure(string permissions, string file_type, string sha_value, string file_name)
    {
        this->permissions = permissions;
        this->file_name = file_name;
        this->sha_value = sha_value;
        this->file_type = file_type;
    }
};
// vector<unsigned char> compress_fun(const string &sha1_content)
// {
//     uLongf compressed_size = compressBound(sha1_content.size());
//     vector<unsigned char> compressed_data(compressed_size);

//     if (compress(compressed_data.data(), &compressed_size,
//                  reinterpret_cast<const unsigned char *>(sha1_content.c_str()), sha1_content.size()) != Z_OK)
//     {
//         cerr << "Error compressing data.\n";
//         return {};
//     }
//     compressed_data.resize(compressed_size);
//     return compressed_data;
// }

string hash_obj_with_flag_write_tree(string file_path)
{
    // cout << "reached" << endl;
    string file_contents_binary = read_file(file_path);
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

    // compress the data
    vector<unsigned char> compressed_output = compress_fun(sha1_content);
    // if (compressed_output.empty())
    // {
    //     return;
    // }
    // create blob object
    blob_obj(hashed_value, compressed_output);
    return hashed_value;
}

string compute_hash_iteratively(const string &directory_path)
{
    vector<Tree_structure> cur_tree;
    for (const auto &dir_content : directory_iterator(directory_path))
    {
        string file_name = dir_content.path().filename().string();
        string permissions;
        string sha_value;
        string file_type;
        if (file_name == ".git")
        {
            continue;
        }

        if (is_regular_file(dir_content))
        {
            permissions = "100644";
            sha_value = hash_obj_with_flag_write_tree(dir_content.path().string());
            file_type = "blob";
            Tree_structure obj(permissions, file_type, sha_value, file_name);
            cur_tree.push_back(obj);
            // cout << "sha is " << sha_value << endl;
        }
        else if (is_directory(dir_content))
        {

            permissions = "040000";
            file_type = "tree";
            sha_value = compute_hash_iteratively(dir_content.path().string());
            Tree_structure obj(permissions, file_type, sha_value, file_name);
            cur_tree.push_back(obj);
            // cout << "sha is " << sha_value << endl;
        }
    }

    stringstream buffer;
    for (const auto &val : cur_tree)
    {
        buffer << val.permissions << " " << val.file_type << " " << hex << val.sha_value << " " << val.file_name << "\n";
    }
    string header = "tree " + to_string(buffer.str().size()) + '\0';
    string cur_tree_content = header + buffer.str();
    string tree_hash = sha_calculation_fun(cur_tree_content);

    string dir_path = ".git/objects/" + tree_hash.substr(0, 2);
    string file_path = dir_path + "/" + tree_hash.substr(2);
    vector<unsigned char> compressed_output = compress_fun(cur_tree_content);
    // if (compressed_output.empty())
    // {
    //     cout << "empty compressed output" << endl;
    //     return;
    // }
    create_directories(dir_path);
    ofstream outfile(file_path, ios::binary);
    if (outfile)
    {
        outfile.write(reinterpret_cast<const char *>(compressed_output.data()), compressed_output.size());
        // cout << "Stored object in " << file_path_in_dir << '\n';
    }
    else
    {
        cout << "Error: Failed to write data to the file" << endl;
    }
    return tree_hash;
}

void write_tree_fun()
{
    string directory_root = ".";
    // creating a tree object4
    string hash_of_tree = compute_hash_iteratively(directory_root);
    cout << hash_of_tree << endl;
}