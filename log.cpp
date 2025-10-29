#include <fstream>
#include <iostream>
#include <fstream>
#include <sstream>
#include "headers.hpp"
#include <string>
#include <filesystem>
using namespace std;
using namespace std::filesystem;

void display_current_pointer_commit(string file_sha)
{
    string dir_path = ".git/objects/" + file_sha.substr(0, 2);
    string file_path = dir_path + "/" + file_sha.substr(2);
    string parent_sha;
    if (!exists(dir_path))
    {
        // cout << "fatal: Not a valid object name " << file_sha << endl;
        return;
    }
    if (!is_directory(dir_path))
    {
        // cout << "Not a directory" << endl;
        return;
    }
    ifstream file_read_data(file_path, ios::binary);
    if (!file_read_data)
    {
        // cout << "ERROR: Unable to open file " << file_path << endl;
        return;
    }
    vector<unsigned char> compress_file_content((istreambuf_iterator<char>(file_read_data)), istreambuf_iterator<char>());
    file_read_data.close();

    string decompress_file_content = decompress_fun(compress_file_content);
    if (decompress_file_content == "")
    {
        // cout << "empty file content" << endl;
        return;
    }

    // hii
    // ifstream reading_commit_file(".git/objects/" + commit_sha_history.substr(0, 2) + "/" + commit_sha_history.substr(2));
    // if (!reading_commit_file)
    // {
    //     cout << "ERROR: File " << commit_sha_history << " not found" << endl;
    //     return;
    // }
    string line;
    istringstream content_stream(decompress_file_content);

    cout << "Commit SHA: " << file_sha << endl;

    while (getline(content_stream, line))
    {
        if (line.rfind("parent", 0) == 0)
        {
            parent_sha = line.substr(7);
            // cout << parent_sha << endl;
            cout << "Parent SHA: " << line.substr(7) << endl;
        }
        else if (line.rfind("message", 0) == 0)
        {
            cout << "Commit message: " << line.substr(8) << endl;
        }
        else if (line.rfind("committer", 0) == 0)
        {
            size_t email_start = line.find('<') + 1;
            size_t email_end = line.find('>');
            string email;
            string timestamp;

            if (email_start != string::npos && email_end != string::npos)
            {
                email = line.substr(email_start, email_end - email_start);
            }

            // Find the start of the timestamp by moving after the email ending character '>'
            size_t timestamp_start = line.find('>', email_end) + 2; // Skip "> "
            if (timestamp_start != string::npos)
            {
                timestamp = line.substr(timestamp_start);
            }

            cout << "Committer information: " << email << endl;
            cout << "Timestamp: " << timestamp << endl;
        }
    }
    cout << "-------------------------------------------------------------------------" << endl;
    // return parent_sha;

    // hii2
    // string line;
    // cout << "Commit SHA: " << file_sha << endl;
    // while (getline(decompress_file_content, line))
    // {
    //     if (line.rfind("parent", 0) == 0)
    //     {
    //         cout << "Parent SHA: " << line.substr(7) << endl;
    //     }
    //     else if (line.rfind("message", 0) == 0)
    //     {
    //         cout << "Commit message: " << line.substr(8) << endl;
    //     }
    //     else if (line.rfind("committer", 0) == 0)
    //     {
    //         size_t email_start = line.find('<') + 1;
    //         size_t email_end = line.find('>');
    //         string email;
    //         string timestamp;
    //         if (email_start != string::npos && email_end != string::npos)
    //         {
    //             email = line.substr(email_start, email_end - email_start);
    //         }

    //         // Find the start of the timestamp by moving after the email ending character '>'
    //         size_t timestamp_start = line.find('>', email_end) + 2; // Skip "> "
    //         if (timestamp_start != string::npos)
    //         {
    //             timestamp = line.substr(timestamp_start);
    //         }
    //         cout << "Timestamp: " << timestamp << endl;
    //         cout << "Committer information: " << email;
    //     }
    // }
}
void log_fun()
{
    ifstream head_file_sha_extract(".git/HEAD");
    string commit_sha_history;

    head_file_sha_extract >> commit_sha_history;
    if (commit_sha_history.empty())
    {
        cout << "No commits made till yet!" << endl;
        return;
    }

    while (!commit_sha_history.empty())
    {
        // cout << "hii" << endl;
        display_current_pointer_commit(commit_sha_history);

        string dir_path = ".git/objects/" + commit_sha_history.substr(0, 2);
        string file_path = dir_path + "/" + commit_sha_history.substr(2);
        string parent_sha;
        if (!exists(dir_path))
        {
            // cout << "fatal: Not a valid object name " << commit_sha_history << endl;
            return;
        }
        if (!is_directory(dir_path))
        {
            // cout << "Not a directory" << endl;
            return;
        }
        ifstream file_read_data(file_path, ios::binary);
        if (!file_read_data)
        {
            // cout << "ERROR: Unable to open file " << file_path << endl;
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

        // hii
        // ifstream reading_commit_file(".git/objects/" + commit_sha_history.substr(0, 2) + "/" + commit_sha_history.substr(2));
        // if (!reading_commit_file)
        // {
        //     cout << "ERROR: File " << commit_sha_history << " not found" << endl;
        //     return;
        // }
        string line;
        istringstream content_stream(decompress_file_content);

        // std::cout << "Commit SHA: " << commit_sha_history << std::endl;

        while (getline(content_stream, line))
        {
            if (line.rfind("parent", 0) == 0)
            {
                parent_sha = line.substr(7);
                // cout << parent_sha << endl;
                // std::cout << "Parent SHA: " << line.substr(7) << std::endl;
                commit_sha_history = parent_sha;
                break;
            }
        }
    }
}