#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include <memory_resource>
#include <list>
#include <cstddef>
#include <algorithm>

class ListMemoryResource : public std::pmr::memory_resource {
public:
    explicit ListMemoryResource(size_t bytes);
    ~ListMemoryResource();

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* p, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

private:
    struct FreeBlock {
        std::byte* ptr;
        size_t size;
    };

    std::byte* buffer_;
    size_t capacity_;
    size_t offset_;
    std::list<FreeBlock> free_blocks_;

    static std::uintptr_t align_up(std::uintptr_t p, size_t align) {
        size_t a = align;
        if (a == 0) return p;
        std::uintptr_t mask = static_cast<std::uintptr_t>(a - 1);
        return (p + mask) & ~mask;
    }

    void* allocate_from_free_blocks(size_t bytes, size_t alignment);
    void* allocate_from_buffer(size_t bytes, size_t alignment);
    void coalesce_free_blocks();
};

#endif