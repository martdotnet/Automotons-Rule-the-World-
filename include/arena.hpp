#pragma once

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <utility>

class Arena {
  private:
    // the buffer
    std::unique_ptr<std::byte[]> buf_;
    // how much the buffer is
    size_t alloc_size_;
    // next free loc
    std::byte* current_;
    // if there is no space in buffer, alloc next arena and ref it
    std::unique_ptr<Arena> next_;

    // picks the nearest address that is a multiple of alignment
    std::byte* align_ptr(std::byte* p, size_t alignment) {
        // type allows bitwise operations
        uintptr_t addr = reinterpret_cast<uintptr_t>(p);
        // rounds up the pointer to a multiple of alignment
        uintptr_t aligned_addr = (addr + alignment - 1) & ~(alignment - 1);
        return reinterpret_cast<std::byte*>(aligned_addr);
    }

  public:
    // default is 4MB
    Arena(size_t alloc_size = 4 * 1024 * 1024)
        : buf_(new std::byte[alloc_size]), alloc_size_(alloc_size), current_(buf_.get()),
          next_(nullptr) {}
    Arena(const Arena&) = delete;
    Arena& operator=(const Arena&) = delete;

    // alloc obj in arena
    template <typename T, typename... Args> T* alloc(Args&&... args) {
        // get aligned ptr address
        auto aligned = align_ptr(current_, alignof(T));

        // if pointer is out of bounds we alloc arena and alloc there
        if (static_cast<std::byte*>(aligned) + sizeof(T) > buf_.get() + alloc_size_) {
            // next is alr allocated
            if (next_) {
                std::cout << "alloc to next" << std::endl;
                // we alloc in there instead
                return next_->alloc<T>(std::forward<Args>(args)...);
            }
            // create next arena and alloc there
            std::cout << "allocating to next" << std::endl;
            next_ = std::make_unique<Arena>(alloc_size_);
            return next_->alloc<T>(std::forward<Args>(args)...);
        }

        // move pointer to next free loc
        current_ = aligned + sizeof(T);
        // space for T
        return new (aligned) T(std::forward<Args>(args)...);
    }

    template <typename T, typename... Args> T* alloc_arr(size_t elems, Args&&... args) {
        // we align
        auto aligned = align_ptr(current_, alignof(T));
        // calc total arr size on arena
        auto arr_size = elems * sizeof(T);

        // if pointer is out of bounds we alloc arena and alloc there
        if (static_cast<std::byte*>(aligned) + arr_size > buf_.get() + alloc_size_) {
            // next is alr allocated
            if (next_) {
                // we alloc in there instead
                return next_->alloc<T>(elems, std::forward<Args>(args)...);
            }
            // create next arena and alloc there
            next_ = std::make_unique<Arena>(alloc_size_);
            return next_->alloc<T>(elems, std::forward<Args>(args)...);
        }

        // move pointer to next free loc
        current_ = aligned + arr_size;

        // make array
        T* arr_start = reinterpret_cast<T*>(aligned);
        // call constructor for each elem
        for (int i = 0; i < elems; i++) {
            new (aligned[i]) T(std::forward<Args>(args)...);
        }
        return arr_start;
    }
};