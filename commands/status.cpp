#include "../common.h"

int cmd_status() {
    if (!isVCSInitialized()) {
        cout << "fatal: not a gitlite repository (or any of the parent directories): .gitlite\n";
        return 1;
    }
    
    vector<Commit> commits = loadCommits();
    vector<string> stagedFiles = getStagedFiles();
    vector<string> modifiedFiles = getModifiedFiles();
    vector<string> untrackedFiles = getUntrackedFiles();
    
    cout << "On branch master\n";
    
    if (commits.empty()) {
        cout << "\nNo commits yet\n";
    }
    
    // Changes to be committed
    if (!stagedFiles.empty()) {
        cout << "\nChanges to be committed:\n";
        cout << "  (use \"gitlite rm --cached <file>...\" to unstage)\n";
        cout << "\n";
        for (const string& file : stagedFiles) {
            bool isNew = !isFileTracked(file);
            cout << "\t" << (isNew ? "new file:   " : "modified:   ") << file << "\n";
        }
    }
    
    // Untracked files
    if (!untrackedFiles.empty()) {
        cout << "\nUntracked files:\n";
        cout << "  (use \"gitlite add <file>...\" to include in what will be committed)\n";
        cout << "\n";
        for (const string& file : untrackedFiles) {
            cout << "\t" << file << "\n";
        }
    }
    
    // Clean working tree
    if (stagedFiles.empty() && untrackedFiles.empty()) {
        cout << "\nnothing to commit, working tree clean\n";
    } else if (stagedFiles.empty() && !untrackedFiles.empty()) {
        cout << "\nnothing added to commit but untracked files present (use \"gitlite add\" to track)\n";
    }
    
    return 0;
}
