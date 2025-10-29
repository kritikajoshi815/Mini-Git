Running Instructions:
Compilation: make
Running: ./mygit followed by the command
         eg: ./mygit init

Functionalities available:
1. Initialize Repository
	file: main.cpp
    Initializes a new repository by creating a directory called .mygit.
    Creates objects, refs and HEAD.
2. Hash-Object
	file: hash_object.cpp
    This command calculates the SHA-1 hash of a file, compresses it. If -w is not
    included, it simply prints the file's SHA-1 hash, and if included it
    stores it as a blob object in the repository when the -w option is used.
3. Cat-File
	file: cat_file.cpp
    This command reads and displays the content or metadata of a file stored as an
    object using its SHA-1 hash.
4. Write Tree
	file: write_tree.cpp
    ASSUMPTION: It also creates blob objects if they don't exists
    Writes the current directory structure to a tree object, which represents the hierarchy
    of files and directories.
    Creates a new tree object and stores it in the repository.
5. List Tree
	file:	ls_tree.cpp
    Lists the contents of a tree object (directory) using its SHA-1 hash.
    Apply --name-only flag to just get name of files
6. Add Files
	file:	add.cpp
    Adds files or directories to the staging area(i.e. index file), preparing them for the next commit
7. Commit Changes
	file:	commit.cpp
    Creates a commit object, representing a snapshot of the staged changes, and
    updates the repository’s history
8. Log Command
	file:	log.cpp
    Displays the commit history from the latest commit to the oldest.
