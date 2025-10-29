#include <string>
#include "headers.hpp"
#include <fstream>
#include <iostream>
#include <filesystem>
using namespace std;
using namespace std::filesystem;

struct Index_Structure
{
    string permissions;
    string sha_val;
    string file_path;
};
void readIndex(vector<Index_Structure> &index_contents)
{
    ifstream index_file(".git/index");
    if (!index_file)
    {
        cout << "ERROR: Index file does not exists" << endl;
        return;
    }
    string permissions;
    string sha_val;
    string file_path;
    while (index_file >> permissions >> sha_val >> file_path)
    {
        index_contents.push_back({permissions, sha_val, file_path});
    }
}

string create_tree_obj_index_file(vector<Index_Structure> &index_contents)
{
    // ostringstream tree_obj_content;
    // for (const auto &val : index_contents)
    // {
    //     tree_obj_content << val.permissions << ' ' << val.file_path << '\0' << val.sha_val;
    // }
    // string header = "tree " + to_string(tree_obj_content.str().size()) + "\0" + tree_obj_content.str();
    // string sha1_content = header + tree_obj_content.str();

    // // // sha-1 calculation
    // string hashed_value = sha_calculation_fun(sha1_content);

    // // compress the data
    // vector<unsigned char> compressed_output = compress_fun(sha1_content);
    // // if (compressed_output.empty())
    // // {
    // //     return;
    // // }
    // // create blob object
    // blob_obj(hashed_value, compressed_output);
    // cout << "1st hash" << hashed_value << endl;
    // return hashed_value;
    stringstream buffer;
    for (const auto &val : index_contents)
    {
        buffer << val.permissions << " " << hex << val.sha_val << " " << val.file_path << "\n";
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
// string get_current_timestamp()
// {
//     time_t now = time(0);
//     return std::to_string(now);
// }

void blob_obj_commit(string hashed_value, vector<unsigned char> compressed_output)
{
    // creating directory
    string path_for_directory = ".git/objects/" + hashed_value.substr(0, 2);
    string path_for_file = path_for_directory + "/" + hashed_value.substr(2);
    create_directories(path_for_directory);
    ofstream outfile(path_for_file, ios::binary);
    if (outfile)
    {
        outfile.write(reinterpret_cast<const char *>(compressed_output.data()), compressed_output.size());
        // cout << "Stored object in " << file_path_in_dir << '\n';
    }
    else
    {
        cout << "Error: Failed to write data to the file" << endl;
    }
}

std::string get_current_timestamp()
{
    time_t now = time(nullptr);
    tm *ltm = localtime(&now); // Convert to local time structure

    // Format the time to dd/mm/yy HH:MM:SS
    ostringstream time_format;
    time_format << put_time(ltm, "%d/%m/%y %H:%M:%S");
    return time_format.str();
}

void commit_implementation(string sha_value_tree_obj, string message)
{
    // fetching parent_sha from head
    string parent_sha;
    ifstream head_read(".git/HEAD");
    if (head_read)
    {
        head_read >> parent_sha;
    }

    // snapshot content
    // string commit_content;
    // commit_content = "tree " + sha_value_tree_obj + "\n";
    // if (!parent_sha.empty())
    // {
    //     commit_content += "parent " + parent_sha + "\n";
    // }
    // commit_content += "author User <user@example.com> " + get_current_timestamp() + "\n";
    // commit_content += "committer User <user@example.com> " + get_current_timestamp() + "\n";
    // commit_content += message + "\n";

    // string header = "commit " + to_string(commit_content.size()) + "\0";
    // string sha1_content = header + commit_content;

    ostringstream commit_content;
    commit_content << "tree " << sha_value_tree_obj << "\n";
    if (!parent_sha.empty())
    {
        commit_content << "parent " << parent_sha << "\n";
    }
    auto now = chrono::system_clock::to_time_t(chrono::system_clock::now());
    commit_content << "author : <kritika@gmail.com> " << get_current_timestamp() << "\n";
    commit_content << "committer: <user@gmail.com> " << get_current_timestamp() << "\n";
    commit_content << "message: " << message << "\n";

    // Compute commit SHA
    string sha1_content = "commit " + to_string(commit_content.str().size()) + '\0' + commit_content.str();

    string hashed_value = sha_calculation_fun(sha1_content);
    // cout << commit_content << endl;

    // compress the data
    vector<unsigned char> compressed_output = compress_fun(sha1_content);
    // if (compressed_output.empty())
    // {
    //     return;
    // }
    // create blob object
    blob_obj_commit(hashed_value, compressed_output);
    cout << hashed_value << endl;

    ofstream head_update(".git/HEAD");
    head_update << hashed_value;

    // hii

    // stringstream buffer;
    // for (const auto &val : cur_tree)
    // {
    //     buffer << val.permissions << " " << val.file_type << " " << hex << val.sha_value << " " << val.file_name << "\n";
    // }
    // string header = "tree " + to_string(buffer.str().size()) + '\0';
    // string cur_tree_content = header + buffer.str();
    // string tree_hash = sha_calculation_fun(cur_tree_content);

    // string dir_path = ".git/objects/" + tree_hash.substr(0, 2);
    // string file_path = dir_path + "/" + tree_hash.substr(2);
    // vector<unsigned char> compressed_output = compress_fun(cur_tree_content);
    // // if (compressed_output.empty())
    // // {
    // //     cout << "empty compressed output" << endl;
    // //     return;
    // // }
    // create_directories(dir_path);
    // ofstream outfile(file_path, ios::binary);
    // if (outfile)
    // {
    //     outfile.write(reinterpret_cast<const char *>(compressed_output.data()), compressed_output.size());
    //     // cout << "Stored object in " << file_path_in_dir << '\n';
    // }
    // else
    // {
    //     cout << "Error: Failed to write data to the file" << endl;
    // }
    // return tree_hash;
}
void truncate_index_file()
{
    ofstream index_file(".git/index", ios::trunc);
    if (!index_file)
    {
        cout << "ERROR: In opening index file for tuncation" << endl;
    }
    index_file.close();
}

void commit_fun(string message)
{
    // creating object for index items
    vector<Index_Structure> index_contents;
    readIndex(index_contents);
    string sha_value_tree_obj = create_tree_obj_index_file(index_contents);
    commit_implementation(sha_value_tree_obj, message);
    truncate_index_file();
}