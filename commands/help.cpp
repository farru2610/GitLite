#include "../common.h"

int cmd_help() {
    cout << "usage: gitlite [--version] [--help] <command> [<args>]\n\n";
    cout << "These are common Gitlite commands used in various situations:\n\n";
    cout << "start a working area\n";
    cout << "   init      Create an empty Gitlite repository or reinitialize an existing one\n\n";
    cout << "work on the current change\n";
    cout << "   add       Add file contents to the index\n";
    cout << "   status    Show the working tree status\n";
    cout << "   revert    Revert to a specific commit\n\n";  // CHANGED: checkout -> revert
    cout << "examine the history and state\n";
    cout << "   log       Show commit logs\n";
    cout << "   diff      Show changes in the last commit\n\n";
    cout << "grow, mark and tweak your common history\n";
    cout << "   commit    Record changes to the repository\n\n";
    cout << "'gitlite help <command>' to read about a specific subcommand.\n";
    
    return 0;
}
