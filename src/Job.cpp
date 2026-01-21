//
// Created by bobok on 21/01/2026.
//

#include "Job.h"

void Job::execute() const noexcept {
    if (fn) fn(ctx);
}
