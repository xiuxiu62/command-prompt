#include "git.hpp"
#include "prompt.h"
#include <cstdio>
#include <cstring>

namespace git {

void get_branch(char *branch, uintptr_t size) {
    FILE *proc = popen("git branch --show-current 2>/dev/null", "r");
    if (proc == nullptr) {
        branch[0] = '\0';
        return;
    }

    if (fgets(branch, size, proc) != nullptr) {
        // Remove newline
        size_t len = strlen(branch);
        if (len > 0 && branch[len - 1] == '\n') {
            branch[len - 1] = '\0';
        }
    } else {
        branch[0] = '\0';
    }

    pclose(proc);
}

status get_status() {
    status status = {0};

    FILE *proc = popen("git status --porcelain 2>/dev/null", "r");
    if (proc == nullptr) {
        goto done;
    }

    char line[1024];
    while (fgets(line, sizeof(line), proc) != NULL) {
        if (strlen(line) < 2) continue;

        char index = line[0]; // Staged status
        char work = line[1];  // Working tree status

        // Check for conflicts (both sides modified)
        if (index == 'U' || work == 'U' || (index == 'A' && work == 'A') || (index == 'D' && work == 'D')) {
            status.conflicts++;
            continue;
        }

        // Index (staged) changes
        if (index == 'M' || index == 'A' || index == 'D' || index == 'R' || index == 'C') {
            status.staged++;
            if (index == 'R' || index == 'C') {
                status.renamed++;
            }
            if (index == 'D') {
                status.deleted++;
            }
        }

        // Working tree changes
        if (work == 'M') {
            status.modified++;
        } else if (work == 'D') {
            status.deleted++;
        }

        // Untracked files
        if (index == '?' && work == '?') {
            status.untracked++;
        }
    }

    pclose(proc);

done:
    return status;
}

void render_status(status status) {
    bool has_changes = status.staged || status.modified || status.untracked || status.deleted || status.conflicts;

    if (has_changes) {
        printf(" ");

        // Conflicts
        if (status.conflicts > 0) {
            printf("%s✖%s", COLOR_RED, COLOR_RESET);
        }

        // Staged changes
        if (status.staged > 0) {
            printf("%s●%s", COLOR_GREEN, COLOR_RESET);
        }

        // Modified
        if (status.modified > 0) {
            printf("%s+%s", COLOR_YELLOW, COLOR_RESET);
        }

        // Deleted
        if (status.deleted > 0) {
            printf("%s-%s", COLOR_RED, COLOR_RESET);
        }

        // Untracked
        if (status.untracked > 0) {
            printf("%s?%s", COLOR_CYAN, COLOR_RESET);
        }
    }
}

}; // namespace git
