#include "prompt.h"
#include <cstdio>
#include <limits.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

void get_git_branch(char *branch, size_t size) {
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

void get_shortened_path(char *path, size_t size) {
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == nullptr) {
        strncpy(path, "?", size);
        return;
    }

    // Replace home directory with ~
    const char *home = getenv("HOME");
    if (home != nullptr && strncmp(cwd, home, strlen(home)) == 0) {
        snprintf(path, size, "~%s", cwd + strlen(home));
    } else {
        strncpy(path, cwd, size);
    }
}
