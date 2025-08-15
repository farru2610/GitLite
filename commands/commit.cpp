#include "../common.h"

int cmd_commit(const string& message) {
    if (!isVCSInitialized()) {
        cout << "fatal: not a gitlite repository (or any of the parent directories): .gitlite\n";
        return 1;
    }
    
    vector<string> stagedFiles = getStagedFiles();
    if (stagedFiles.empty()) {
        cout << "nothing to commit, working tree clean\n";
        return 0;
    }
    
    // Get next commit ID
    vector<Commit> existingCommits = loadCommits();
    int newCommitId = existingCommits.empty() ? 1 : existingCommits.back().id + 1;
    
    // Create commit object
    Commit commit;
    commit.id = newCommitId;
    commit.message = message;
    commit.author = getCurrentAuthor();
    commit.timestamp = getCurrentTimestamp();
    commit.files = stagedFiles;
    commit.isSnapshot = (newCommitId == 1 || newCommitId % 10 == 0); // 1st and every 10th commit
    
    if (commit.isSnapshot) {
        // For snapshot commits, no diff operations needed
        cout << "Creating snapshot commit...\n";
    } else {
        // Generate diff operations for each file
        for (const string& filename : stagedFiles) {
            // Read current file content
            vector<string> currentLines = readFileLines(filename);
            
            // Read previous file content (from .gitlite/prev directory)
            vector<string> prevLines;
            string prevFilePath = ".gitlite/prev/" + filename;
            if (fs::exists(prevFilePath)) {
                prevLines = readFileLines(prevFilePath);
            }
            
            // Generate diff using LCS
            auto dp = LCS(prevLines, currentLines);
            vector<string> fileOps;
            diff(prevLines, currentLines, dp, prevLines.size(), currentLines.size(), fileOps);
            
            // Add file prefix to operations
            for (const string& op : fileOps) {
                commit.operations.push_back(filename + ":" + op);
            }
        }
    }
    
    // Generate content for hash
    string content = to_string(commit.id) + commit.message + commit.author + commit.timestamp;
    for (const string& file : stagedFiles) {
        content += file;
    }
    for (const string& op : commit.operations) {
        content += op;
    }
    commit.hash = generateHash(content);
    
    // Save commit object
    saveCommit(commit);
    
    // Create snapshot for 1st and every 10th commit
    if (commit.isSnapshot) {
        createSnapshot(newCommitId, stagedFiles);
    }
    
    // Create prev snapshot inside .gitlite for next commit comparison
    createPrevSnapshot(stagedFiles);
    
    // Track files
    for (const string& filename : stagedFiles) {
        if (!isFileTracked(filename)) {
            trackFile(filename);
        }
    }
    
    // Clear staging area
    saveStagedFiles({});
    
    cout << "[master";
    if (existingCommits.empty()) cout << " (root-commit)";
    if (commit.isSnapshot) cout << " SNAPSHOT";
    cout << " " << commit.hash << "] " << message << "\n";
    cout << " " << stagedFiles.size() << " file" << (stagedFiles.size() > 1 ? "s" : "") 
         << " changed";
    if (!commit.isSnapshot) {
        cout << ", " << commit.operations.size() << " operation" 
             << (commit.operations.size() > 1 ? "s" : "");
    }
    cout << "\n";
    
    return 0;
}
