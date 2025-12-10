#pragma once

#include <iostream>
#include <memory_resource>
#include <map>
#include <exception>

class mapmemoryresource : public std::pmr::memory_resource {
private:
    static const int total_memory = 1024;
    char memory[total_memory];
    std::map<size_t, size_t> usedblocks;
    std::map<size_t, size_t> freeblocks;
    void combinefreeblocks();
protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override;
    bool do_is_equal(const memory_resource& other) const noexcept override;

public:
    mapmemoryresource();
    ~mapmemoryresource() override;

};