#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include "headers.hpp"
#include <vector>
#include <zlib.h>
#include <algorithm>
using namespace std;
using namespace std::filesystem;

string decompress_fun(vector<unsigned char> compress_file_content)
{
    uLongf decompressed_size = compress_file_content.size() * 4;
    vector<unsigned char> decompressed_data(decompressed_size);

    // Decompress the data
    if (uncompress(decompressed_data.data(), &decompressed_size, compress_file_content.data(), compress_file_content.size()) != Z_OK)
    {
        cout << "ERROR: In decompressing data.\n";
        return {};
    }

    // Resize to actual decompressed size
    decompressed_data.resize(decompressed_size);
    return string(decompressed_data.begin(), decompressed_data.end());
}

void cat_file_fun(string flag, string file_sha)
{
    // reaching to the directory
    string dir_path = ".git/objects/" + file_sha.substr(0, 2);
    string file_path = dir_path + "/" + file_sha.substr(2);
    if (!exists(dir_path))
    {
        cout << "fatal: Not a valid object name " << file_sha << endl;
        return;
    }
    if (!is_directory(dir_path))
    {
        cout << "Not a directory" << endl;
        return;
    }
    ifstream file_read_data(file_path, ios::binary);
    if (!file_read_data)
    {
        cout << "ERROR: Unable to open file " << file_path << endl;
        return;
    }
    vector<unsigned char> compress_file_content((istreambuf_iterator<char>(file_read_data)), istreambuf_iterator<char>());
    file_read_data.close();

    string decompress_file_content = decompress_fun(compress_file_content);
    if (decompress_file_content == "")
    {
        cout << "empty file content" << endl;
        return;
    }

    // seperating file
    auto header_last_index = find(decompress_file_content.begin(), decompress_file_content.end(), '\0');
    auto space_first_index = find(decompress_file_content.begin(), decompress_file_content.end(), ' ');
    int space_first_index_int = space_first_index - decompress_file_content.begin() + 1;
    int header_last_index_int = header_last_index - decompress_file_content.begin() + 1;
    int last_index_int = decompress_file_content.end() - decompress_file_content.begin();
    int size_first_index;
    // cout << space_first_index_int << endl;
    // cout << header_last_index_int << endl;
    // cout << header_last_index_int << endl;
    // cout << last_index_int << endl;
    //-p
    if (flag == "-p")
    {
        // cout << "within p flag" << endl;
        // cout << header_last_index_int << endl;
        // cout << last_index_int << endl;
        for (int i = header_last_index_int; i <= last_index_int; i++)
        {
            cout << decompress_file_content[i];
        }
        cout << endl;
    }
    //-s
    if (flag == "-s")
    {
        string file_size = "";
        for (int i = space_first_index_int; i < header_last_index_int; i++)
        {
            file_size += decompress_file_content[i];
        }
        cout << file_size << endl;
    }
    //-t
    if (flag == "-t")
    {
        string file_type = "";
        for (int i = 0; i <= space_first_index_int - 1; i++)
        {
            if (decompress_file_content[i] != ' ')
            {
                file_type += decompress_file_content[i];
            }
        }
        cout << file_type << endl;
    }
    if (flag == "--only-tree")
    {
        string file_type = "";
        for (int i = 0; i <= space_first_index_int - 1; i++)
        {
            if (decompress_file_content[i] != ' ')
            {
                file_type += decompress_file_content[i];
            }
        }
        if (file_type != "tree")
        {
            cout << "fatal : not a tree object" << endl;
            return;
        }
        for (int i = header_last_index_int; i <= last_index_int; i++)
        {
            cout << decompress_file_content[i];
        }
        cout << endl;
    }

    if (flag == "--name-only")
    {
        string file_type = "";
        for (int i = 0; i <= space_first_index_int - 1; i++)
        {
            if (decompress_file_content[i] != ' ')
            {
                file_type += decompress_file_content[i];
            }
        }
        if (file_type != "tree")
        {
            cout << "fatal : not a tree object" << endl;
            return;
        }
        int i = header_last_index_int;
        while (i <= last_index_int)
        {
            // Find the end of the line
            auto line_end = find(decompress_file_content.begin() + i, decompress_file_content.end(), '\n');

            // Find the third space within this line
            int space_count = 0;
            auto space_iter = decompress_file_content.begin() + i;
            while (space_iter != line_end && space_count < 3)
            {
                if (*space_iter == ' ')
                {
                    space_count++;
                }
                ++space_iter;
            }

            // Check if the line has the correct format with at least three spaces
            if (space_iter != line_end && space_count == 3)
            {
                // Print everything from the third space to the end of the line
                for (auto j = space_iter; j < line_end; ++j)
                {
                    cout << static_cast<char>(*j);
                }
                cout << endl;
            }

            // Move to the next line
            i = line_end - decompress_file_content.begin() + 1;
        } // cout << endl;
    }
}