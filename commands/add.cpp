#include "../common.h"

int cmd_add(const string& filename) {
    if (!isVCSInitialized()) {
        cout << "fatal: not a gitlite repository (or any of the parent directories): .gitlite\n";
        return 1;
    }
    
    if (!fs::exists(filename)) {
        cout << "fatal: pathspec '" << filename << "' did not match any files\n";
        return 1;
    }
    
    vector<string> stagedFiles = getStagedFiles();
    
    // Check if already staged
    if (find(stagedFiles.begin(), stagedFiles.end(), filename) == stagedFiles.end()) {
        stagedFiles.push_back(filename);
        saveStagedFiles(stagedFiles);
    }
    
    // Track the file if not already tracked
    if (!isFileTracked(filename)) {
        trackFile(filename);
    }
    
    return 0;
}
