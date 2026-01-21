#ifndef JUNGLE_JOBS_JOB_H
#define JUNGLE_JOBS_JOB_H

class Job {
    void (*fn)(void*) = nullptr;
    void* ctx = nullptr;

public:
    Job() = default;
    Job(void(*f)(void*), void* c) : fn(f), ctx(c) {}

    void execute() const noexcept;
};


#endif //JUNGLE_JOBS_JOB_H
