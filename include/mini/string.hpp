#pragma once

#include <mini/types.hpp>
#include <mini/syscall.hpp>
namespace mini {

class String {
public:
    String() : data_(nullptr), size_(0), mapped_(0) {}

    String(const char* value) : data_(nullptr), size_(0), mapped_(0) {
        append(value);
    }

    String operator+(const String& other) const {
        String result;
        if (!result.reserve(size_ + other.size())) {
            return result;
        }

        result.append_n(data(), size_);
        result.append_n(other.data(), other.size());
        return result;
    }

    String(String&& other) noexcept
    : data_(other.data_), size_(other.size_), mapped_(other.mapped_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.mapped_ = 0;
    }
    
    String& operator=(String&& other) noexcept {
        if (this != &other) {
            release();
            data_ = other.data_;
            size_ = other.size_;
            mapped_ = other.mapped_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.mapped_ = 0;
        }
        return *this;
    }

    ~String() {
        release();
    }

    bool append(const char* value) {
        if (value == nullptr) {
            return false;
        }
        usize length = 0;
        while (value[length] != '\0') {
            ++length;
        }
        return append_n(value, length);
    }
    bool append_n(const char* value, usize length) {
        if (length == 0) {
            return true;
        }
        if (value == nullptr || length > static_cast<usize>(-1) - size_) {
            return false;
        }

        const usize old_size = size_;
        const usize required = size_ + length;
        bool aliases = false;
        usize source_offset = 0;
        if (data_ != nullptr) {
            const uptr source_address = reinterpret_cast<uptr>(value);
            const uptr data_address = reinterpret_cast<uptr>(data_);
            if (source_address >= data_address &&
                source_address - data_address <= size_) {
                source_offset = static_cast<usize>(source_address - data_address);
                if (length > size_ + 1 - source_offset) {
                    return false;
                }
                aliases = true;
            }
        }

        if (!reserve(required)) {
            return false;
        }
        if (aliases) {
            value = data_ + source_offset;
        }
        for (usize i = 0; i < length; ++i) {
            data_[old_size + i] = value[i];
        }
        size_ = required;
        data_[size_] = '\0';
        return true;
    }
    void clear() {
        size_ = 0;
        if (data_ != nullptr) {
            data_[0] = '\0';
        }
    }

    const char* data() const {
        return data_ == nullptr ? "" : data_;
    }

    usize size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }

private:
    bool reserve(usize required) {
        const usize capacity = mapped_ == 0 ? 0 : mapped_ - 1;
        if (required <= capacity) {
            return true;
        }

        if (required >= static_cast<usize>(-1) ||
            required + 1 > static_cast<usize>(-1) - 4095) {
            return false;
        }
        const usize map_size = (required + 1 + 4095) & ~static_cast<usize>(4095);
        const isize mapped = detail::syscall6(
            9,
            0,
            map_size,
            3,
            0x22,
            static_cast<usize>(-1),
            0);
        if (detail::syscall_failed(mapped)) {
            return false;
        }

        auto* next = reinterpret_cast<char*>(static_cast<uptr>(mapped));
        if (data_ != nullptr) {
            for (usize i = 0; i < size_ + 1; ++i) {
                next[i] = data_[i];
            }
            detail::syscall3(11, reinterpret_cast<uptr>(data_), mapped_, 0);
        } else {
            next[0] = '\0';
        }
        data_ = next;
        mapped_ = map_size;
        return true;
    }

    void release() {
        if (data_ != nullptr) {
            detail::syscall3(11, reinterpret_cast<uptr>(data_), mapped_, 0);
            data_ = nullptr;
            size_ = 0;
            mapped_ = 0;
        }
    }

    char* data_;
    usize size_;
    usize mapped_;
};

}
