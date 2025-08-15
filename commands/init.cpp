#include "../common.h"

int cmd_init() {
    if (isVCSInitialized()) {
        cout << "Reinitialized existing Gitlite repository in " << fs::current_path() << "/.gitlite/\n";
        return 0;
    }
    
    // Create .gitlite directory structure (Git-like)
    fs::create_directory(".gitlite");
    fs::create_directories(".gitlite/objects");
    fs::create_directories(".gitlite/refs/heads");
    fs::create_directories(".gitlite/logs");
    fs::create_directories(".gitlite/snapshots");
    
    // Initialize HEAD to point to master branch
    ofstream headFile(".gitlite/HEAD");
    headFile << "ref: refs/heads/master\n";
    
    // Create empty index and tracked files
    ofstream(".gitlite/index").close();
    ofstream(".gitlite/tracked").close();
    ofstream(".gitlite/logs/commits").close();
    
    cout << "Initialized empty Gitlite repository in " << fs::current_path() << "/.gitlite/\n";
    return 0;
}
