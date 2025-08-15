#include "../common.h"

int cmd_revert(const string& commitHash) {  // CHANGED: checkout -> revert
    if (!isVCSInitialized()) {
        cout << "fatal: not a gitlite repository (or any of the parent directories): .gitlite\n";
        return 1;
    }
    
    // Check if there are uncommitted changes
    vector<string> stagedFiles = getStagedFiles();
    if (!stagedFiles.empty()) {
        cout << "error: Your local changes to the following files would be overwritten by revert:\n";  // CHANGED: checkout -> revert
        for (const string& file : stagedFiles) {
            cout << "\t" << file << "\n";
        }
        cout << "Please commit your changes before reverting to other commits.\n";  // CHANGED: switching -> reverting
        return 1;
    }
    
    // Validate commit hash format (7 characters)
    if (commitHash.length() != 7) {
        cout << "fatal: invalid commit hash format\n";
        return 1;
    }
    
    // Check if commit exists
    string objectDir = ".gitlite/objects/" + commitHash.substr(0, 2);
    string objectFile = objectDir + "/" + commitHash.substr(2);
    
    if (!fs::exists(objectFile)) {
        cout << "fatal: reference '" << commitHash << "' not found\n";
        return 1;
    }
    
    // Perform the revert
    reconstructFilesFromCommit(commitHash);
    
    return 0;
}
