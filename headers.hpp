#include <string>
#include <vector>
using namespace std;
string hash_obj_with_flag(string);
void hash_obj_wo_flag(string);
void cat_file_fun(string, string);
void write_tree_fun();
string sha_calculation_fun(string);
void blob_obj(string hashed_value, vector<unsigned char> compressed_output);
string read_file(string file_path);
void ls_tree_with_flag_fun(string, string);
void ls_tree_fun(string);
string decompress_fun(vector<unsigned char>);
void add_fun(vector<string>);
vector<unsigned char> compress_fun(const string &);
void commit_fun(string);
void log_fun();
