#pragma once

#include <cstddef>
#include <pwd.h>
#include <sys/syslimits.h>

#define COLOR_RESET "\033[0m"
#define COLOR_BLUE "\033[1;34m"
#define COLOR_GREEN "\033[1;32m"
#define COLOR_YELLOW "\033[1;33m"
#define COLOR_RED "\033[1;31m"
#define COLOR_CYAN "\033[1;36m"

// struct git_status {};

// void get_git_branch(char *branch, size_t size);
void get_shortened_path(char *path, size_t size);
