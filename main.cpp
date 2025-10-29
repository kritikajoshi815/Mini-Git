#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <unistd.h>       //for getcwd
#include <linux/limits.h> //for path max

#include "headers.hpp"
using namespace std;
using namespace std::filesystem;

int main(int argc, char *argv[])
{
    // cout << "hii" << endl;
    // Flush after every std::cout / std::cerr
    cout << unitbuf;
    cerr << unitbuf;

    if (argc < 2)
    {
        cerr << "No command provided.\n";
        return EXIT_FAILURE;
    }

    string main_command = argv[1];
    // cout << main_command << endl;

    if (main_command == "init")
    {
        char pwd[PATH_MAX];
        if (getcwd(pwd, sizeof(pwd)) == nullptr)
        {
            cout << "ERROR: Failed to get current working directory.\n";
            return EXIT_FAILURE;
        }
        try
        {
            // create_directory(".git");
            if (!exists(".git") && !create_directory(".git"))
            {
                cout << "ERROR: Failed to create .git directory.\n";
                return EXIT_FAILURE;
            }
            if (!exists(".git/objects") && !create_directory(".git/objects"))
            {
                cout << "ERROR: Failed to create .git/objects directory.\n";
                return EXIT_FAILURE;
            }
            if (!exists(".git/refs") && !create_directory(".git/refs"))
            {
                cerr << "ERROR: Failed to create .git/refs directory.\n";
                return 0;
            }
            // create_directory(".git/index");

            ofstream file_head(".git/HEAD");
            if (file_head.is_open())
            {
                file_head << "ref: refs/heads/main\n";
                file_head.close();
            }
            else
            {
                cout << "ERROR: Failed to create .git/HEAD file.\n";
                return 0;
            }

            cout << "Initialized empty repository in " << pwd << endl;
        }
        catch (const filesystem_error &e)
        {
            cout << e.what() << '\n';
            return 0;
        }
    }
    // hash object
    else if (main_command == "hash-object")
    {
        //./ mygit hash - object[-w] test.txt
        string flag = argv[2];
        if (flag == "-w")
        {
            // call with flag
            string file_path = argv[3];
            // cout << "file path=" << file_path << endl;
            hash_obj_with_flag(file_path);
        }
        else
        {
            // call without
            string file_path = argv[2];
            // cout << "calling" << endl;
            hash_obj_wo_flag(file_path);
        }
    }
    else if (main_command == "cat-file")
    {
        if (argc != 4)
        {
            cout << "Invalid number of arguments" << endl;
            return 0;
        }
        string flag = argv[2];
        string file_sha = argv[3];
        cat_file_fun(flag, file_sha);
    }
    else if (main_command == "write-tree")
    {
        if (argc != 2)
        {
            cout << "Invalid number of arguments" << endl;
            return 0;
        }
        write_tree_fun();
    }
    else if (main_command == "ls-tree")
    {
        if (argc == 4)
        {
            string flag = argv[2];
            string provided_sha = argv[3];
            ls_tree_with_flag_fun(flag, provided_sha);
        }
        if (argc == 3)
        {
            string provided_sha = argv[2];
            ls_tree_fun(provided_sha);
        }
    }
    else if (main_command == "add")
    {
        if (argc < 3)
        {
            cout << "ERROR: Pass valid number of arguments" << endl;
            return 0;
        }
        vector<string> staging_area_files;
        // cout << "arg is " << argv[2] << endl;
        string file = argv[2];
        if (file == ".")
        {
            // cout << "hii" << endl;
            for (const auto &cur_dir_files : recursive_directory_iterator("."))
            {
                string file_name = cur_dir_files.path().filename().string();
                // string file_name = cur_dir_files.path().filename().string();
                string full_path = cur_dir_files.path().string();

                // Check if the file path contains ".git"
                if (full_path.find(".git") != string::npos)
                {
                    continue;
                }
                // cout << cur_dir_files.path().string() << endl;
                if (is_regular_file(cur_dir_files))
                {

                    // cout << cur_dir_files << endl;
                    staging_area_files.push_back(cur_dir_files.path().string());
                }
                // else if (is_directory(cur_dir_files))
                // {

                //     // permissions = "040000";
                //     // file_type = "tree";
                //     // sha_value = compute_hash_iteratively(dir_content.path().string());
                //     // Tree_structure obj(permissions, file_type, sha_value, file_name);
                //     // cur_tree.push_back(obj);
                //     // cout << "sha is " << sha_value << endl;
                // }
            }
        }
        else
        {
            for (int i = 2; i < argc; i++)
            {
                staging_area_files.push_back(argv[i]);
            }
        }
        add_fun(staging_area_files);
    }
    else if (main_command == "commit")
    {
        string message = "Commit default message";
        if (argc >= 4 && string(argv[2]) == "-m")
        {
            message = argv[3];
        }
        commit_fun(message);
    }
    else if (main_command == "log")
    {
        if (argc != 2)
        {
            cout << "ERROR:  Pass valid number of arguments";
            return 0;
        }
        log_fun();
    }
    else
    {
        cerr << "Unknown command " << main_command << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
