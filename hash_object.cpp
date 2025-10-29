#include <openssl/sha.h>
#include <iomanip>
#include <iostream>
#include "headers.hpp"
#include <string>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <zlib.h>
#include <filesystem>

using namespace std;
// std::string sha_file(std::string data)
// {

//     unsigned char hash[20];

//     SHA1((unsigned char *)data.c_str(), data.size(), hash);

//     std::stringstream ss;

//     ss << std::hex << std::setfill('0');

//     for (const auto &byte : hash)
//     {

//         ss << std::setw(2) << static_cast<int>(byte);
//     }

//     std::cout << ss.str() << std::endl;

//     return ss.str();
// }

string read_file(string file_path)
{
    ifstream file(file_path, ios::binary);
    stringstream buffer;
    if (!file)
    {
        cout << "ERROR: In opening file " << file_path;
        return "";
    }

    buffer << file.rdbuf();
    return buffer.str();

    // sha-1 calulation

    // return buffer.str();

    // // Create blob content string

    // std::string content = "blob " + std::to_string(data.str().length()) + '\0' + data.str();

    // // // Calculate SHA1 hash

    // std::string buffer = sha_file(content);
    // return buffer;
}
string sha_calculation_fun(string sha1_content)
{
    unsigned char hash[SHA_DIGEST_LENGTH];
    SHA1(reinterpret_cast<const unsigned char *>(sha1_content.c_str()), sha1_content.size(), hash);

    ostringstream oss;
    for (int i = 0; i < SHA_DIGEST_LENGTH; ++i)
    {
        oss << hex << setw(2) << setfill('0') << static_cast<int>(hash[i]);
    }
    return oss.str();
}
vector<unsigned char> compress_fun(const string &sha1_content)
{
    uLongf compressed_size = compressBound(sha1_content.size());
    vector<unsigned char> compressed_data(compressed_size);

    if (compress(compressed_data.data(), &compressed_size,
                 reinterpret_cast<const unsigned char *>(sha1_content.c_str()), sha1_content.size()) != Z_OK)
    {
        cerr << "Error compressing data.\n";
        return {};
    }
    compressed_data.resize(compressed_size);
    return compressed_data;
}
void blob_obj(string hashed_value, vector<unsigned char> compressed_output)
{
    // creating directory
    string path_for_directory = ".git/objects/" + hashed_value.substr(0, 2);
    string path_for_file = path_for_directory + "/" + hashed_value.substr(2);
    filesystem::create_directories(path_for_directory);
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

string hash_obj_with_flag(string file_path)
{
    // cout << "reached" << endl;
    string file_contents_binary = read_file(file_path);
    string header = "blob " + to_string(file_contents_binary.size()) + '\0';
    string sha1_content = header + file_contents_binary;

    // // sha-1 calculation
    string hashed_value = sha_calculation_fun(sha1_content);
    cout << hashed_value << endl;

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

void hash_obj_wo_flag(string file_path)
{
    // cout << "reached" << endl;
    string file_contents_binary = read_file(file_path);
    if (file_contents_binary.empty())
    {
        cout << "empty" << endl;
        return;
    }
    // cout << file_contents_binary << endl;
    string header = "blob " + to_string(file_contents_binary.size()) + '\0';

    string sha1_content = header + file_contents_binary;

    // // sha-1 calculation
    string hashed_value = sha_calculation_fun(sha1_content);
    cout << hashed_value << endl;
    /// return hashed_value;
}