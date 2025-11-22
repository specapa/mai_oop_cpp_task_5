#include "MemoryResource.hpp"

ListMemoryResource::ListMemoryResource(size_t bytes)
    : buffer_(nullptr), capacity_(bytes), offset_(0) {
    if (capacity_ == 0) {
        buffer_ = nullptr;
        return;
    }
    buffer_ = static_cast<std::byte*>(::operator new(capacity_, std::nothrow));
    if (!buffer_) throw std::bad_alloc();
}

ListMemoryResource::~ListMemoryResource() {
    ::operator delete(buffer_);
    buffer_ = nullptr;
    capacity_ = 0;
    offset_ = 0;
    free_blocks_.clear();
}

void* ListMemoryResource::allocate_from_free_blocks(size_t bytes, size_t alignment) {
    for (auto it = free_blocks_.begin(); it != free_blocks_.end(); ++it) {
        std::byte* start = it->ptr;
        std::byte* block_end = it->ptr + it->size;

        std::uintptr_t aligned = align_up(reinterpret_cast<std::uintptr_t>(start), alignment);
        std::byte* aligned_ptr = reinterpret_cast<std::byte*>(aligned);

        if (aligned_ptr + bytes <= block_end) {
            std::byte* before = start;
            std::byte* after = aligned_ptr + bytes;

            size_t before_size = static_cast<size_t>(aligned_ptr - before);
            size_t after_size = static_cast<size_t>(block_end - after);

            auto savedIt = it++;
            free_blocks_.erase(savedIt);

            if (after_size > 0) {
                free_blocks_.push_back({ after, after_size });
            }
            if (before_size > 0) {
                free_blocks_.push_back({ before, before_size });
            }

            return static_cast<void*>(aligned_ptr);
        }
    }
    return nullptr;
}

void* ListMemoryResource::allocate_from_buffer(size_t bytes, size_t alignment) {
    if (!buffer_) return nullptr;
    std::uintptr_t base = reinterpret_cast<std::uintptr_t>(buffer_);
    std::uintptr_t cur = base + offset_;
    std::uintptr_t aligned = align_up(cur, alignment);
    std::uintptr_t end = aligned + bytes;
    if (end - base > capacity_) return nullptr;
    offset_ = static_cast<size_t>(end - base);
    return reinterpret_cast<void*>(aligned);
}

void* ListMemoryResource::do_allocate(size_t bytes, size_t alignment) {
    if (bytes == 0) bytes = 1;

    if (!free_blocks_.empty()) {
        void* p = allocate_from_free_blocks(bytes, alignment);
        if (p) return p;
    }

    void* p = allocate_from_buffer(bytes, alignment);
    if (p) return p;

    throw std::bad_alloc();
}

void ListMemoryResource::do_deallocate(void* p, size_t bytes, size_t /*alignment*/) {
    if (p == nullptr || bytes == 0) return;
    free_blocks_.push_back({ static_cast<std::byte*>(p), bytes });
    coalesce_free_blocks();
}

bool ListMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

void ListMemoryResource::coalesce_free_blocks() {
    if (free_blocks_.size() < 2) return;

    std::vector<FreeBlock> tmp;
    tmp.reserve(free_blocks_.size());
    for (const auto& b : free_blocks_) tmp.push_back(b);
    std::sort(tmp.begin(), tmp.end(), [](const FreeBlock& a, const FreeBlock& b) {
        return a.ptr < b.ptr;
    });

    std::vector<FreeBlock> merged;
    merged.reserve(tmp.size());

    for (const auto& b : tmp) {
        if (merged.empty()) {
            merged.push_back(b);
        } else {
            FreeBlock& last = merged.back();
            if (last.ptr + last.size == b.ptr) {
                last.size += b.size;
            } else {
                merged.push_back(b);
            }
        }
    }

    free_blocks_.clear();
    for (auto& b : merged) free_blocks_.push_back(b);
}
