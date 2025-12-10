#include "mapmemoryresource.h"
#include <algorithm>

mapmemoryresource::mapmemoryresource() {
    freeblocks[0] = total_memory;
}

void* mapmemoryresource::do_allocate(size_t bytes, size_t alignment) {
    for (auto it = freeblocks.begin(); it != freeblocks.end(); ++it) {
        size_t offset = it->first;
        size_t size = it->second;
        size_t alignedoffset = offset;
        size_t padding = 0;  
        if (alignedoffset % alignment != 0) {
            padding = alignment - (alignedoffset % alignment);
            alignedoffset += padding;
        }
        

        if (alignedoffset + bytes <= offset + size) {
            size_t allocoffset = alignedoffset;
            
            freeblocks.erase(it);
            
            if (padding > 0) {
                freeblocks[offset] = padding;
                
            }
            
            size_t remainingsize = size - padding - bytes;
            if (remainingsize > 0) {
                size_t remainingoffset = allocoffset + bytes;
                freeblocks[remainingoffset] = remainingsize;
            }
            
            usedblocks[allocoffset] = bytes;
            
            std::cout << "Cмещение " << allocoffset << ", размер " << bytes << " байт." << std::endl;
            
            return memory + allocoffset;
        }
    }
    
    throw std::bad_alloc();
}

void mapmemoryresource::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    std::cout << "Освобождено: адрес " << ptr << ", размер " << bytes << " байт" << std::endl;

    char* charptr = static_cast<char*>(ptr);
    size_t offset = charptr - memory;
    
    auto it = usedblocks.find(offset);
    if (it == usedblocks.end()) {
        throw std::logic_error("Попытка освобождения невыделенного блока.");
    }
    
    usedblocks.erase(it);
    freeblocks[offset] = bytes;
    combinefreeblocks();
}

bool mapmemoryresource::do_is_equal(const memory_resource& other) const noexcept {
    return this == &other;
}

void mapmemoryresource::combinefreeblocks() {
    if (freeblocks.empty()) return;
    
    auto it = freeblocks.begin();
    auto next = std::next(it);
    
    while (next != freeblocks.end()) {
        size_t currentend = it->first + it->second;
        size_t nextstart = next->first;
        if (currentend == nextstart) {
            it->second += next->second;
            freeblocks.erase(next);
            
            it = freeblocks.begin();
            next = std::next(it);
        } else {
            ++it;
            ++next;
        }
    }
}

mapmemoryresource::~mapmemoryresource() {
    if (!usedblocks.empty()) {
        std::cout << "Предупреждение: не вся память была освобождена" << std::endl;
    }
    std::cout << "MapMemoryResource уничтожен." << std::endl;
}

