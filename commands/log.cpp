#include "../common.h"

int cmd_log() {
    if (!isVCSInitialized()) {
        cout << "fatal: not a gitlite repository (or any of the parent directories): .gitlite\n";
        return 1;
    }
    
    vector<Commit> commits = loadCommits();
    if (commits.empty()) {
        cout << "fatal: your current branch 'master' does not have any commits yet\n";
        return 1;
    }
    
    // Display commits in reverse chronological order
    for (auto it = commits.rbegin(); it != commits.rend(); ++it) {
        cout << "commit " << it->hash;
        if (it->isSnapshot) cout << " [SNAPSHOT]";
        cout << "\n";
        cout << "Author: " << it->author << "\n";
        cout << "Date:   " << it->timestamp << "\n";
        cout << "\n";
        cout << "    " << it->message << "\n";
        if (!it->isSnapshot && !it->operations.empty()) {
            cout << "\n";
            // Show first few operations as preview
            int count = 0;
            for (const string& op : it->operations) {
                if (count++ < 3) {
                    cout << "    " << op << "\n";
                } else {
                    cout << "    ... (" << (it->operations.size() - 3) << " more operations)\n";
                    break;
                }
            }
        }
        
        if (it != commits.rend() - 1) {
            cout << "\n";
        }
    }
    
    return 0;
}
