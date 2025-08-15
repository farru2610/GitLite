#include "../common.h"

int cmd_diff() {
    if (!isVCSInitialized()) {
        cout << "fatal: not a gitlite repository (or any of the parent directories): .gitlite\n";
        return 1;
    }
    
    vector<Commit> commits = loadCommits();
    if (commits.empty()) {
        cout << "No commits to show diff for.\n";
        return 1;
    }
    
    Commit lastCommit = commits.back();
    cout << "commit " << lastCommit.hash << "\n";
    cout << "Author: " << lastCommit.author << "\n";
    cout << "Date: " << lastCommit.timestamp << "\n";
    cout << "\n";
    cout << "    " << lastCommit.message << "\n\n";
    
    if (lastCommit.isSnapshot) {
        cout << "This is a snapshot commit - no diff operations.\n";
        return 0;
    }
    
    if (lastCommit.operations.empty()) {
        cout << "No changes in this commit.\n";
        return 0;
    }
    
    string currentFile = "";
    for (const string& op : lastCommit.operations) {
        size_t colonPos = op.find(":");
        if (colonPos != string::npos) {
            string filename = op.substr(0, colonPos);
            string operation = op.substr(colonPos + 1);
            
            if (filename != currentFile) {
                cout << "diff --git a/" << filename << " b/" << filename << "\n";
                currentFile = filename;
            }
            
            cout << operation << "\n";
        }
    }
    
    return 0;
}
