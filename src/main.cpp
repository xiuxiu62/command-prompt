#include "git.hpp"
#include "prompt.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <pwd.h>
#include <unistd.h>

int main() {
    char hostname[256];
    char path[PATH_MAX];
    char git_branch[256];
    git::status git_status;

    struct passwd *pw = getpwuid(getuid());
    const char *username = pw ? pw->pw_name : "unknown";

    if (gethostname(hostname, sizeof(hostname)) != 0) {
        strncpy(hostname, "unknown", sizeof(hostname));
    }

    get_shortened_path(path, sizeof(path));

    git::get_branch(git_branch, sizeof(git_branch));

    printf("%s%s@%s%s", COLOR_GREEN, username, hostname, COLOR_RESET);
    printf(":");
    printf("%s%s%s", COLOR_BLUE, path, COLOR_RESET);

    if (git_branch[0] != '\0') {
        printf(" %s(%s", COLOR_YELLOW, git_branch);

        git::render_status(git::get_status());

        printf(")%s", COLOR_RESET);
    }

    const char *status = getenv("PROMPT_STATUS");
    if (status != NULL && atoi(status) != 0) {
        printf(" %s✗%s", COLOR_RED, COLOR_RESET);
    }

    printf("\n:: ");

    return 0;
}
