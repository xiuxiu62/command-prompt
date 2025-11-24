#pragma once

#include <cstddef>
#include <cstdint>

namespace git {

struct status {
    uint32_t staged;
    uint32_t modified;
    uint32_t untracked;
    uint32_t deleted;
    uint32_t renamed;
    uint32_t conflicts;
};

void get_branch(char *branch, uintptr_t size);
status get_status();

void render_status(status status);

}; // namespace git
