#include "mini/string.hpp"

#include "syscall.hpp"

namespace mini {
namespace {

void copy_bytes(char* destination, const char* source, usize length) {
    for (usize i = 0; i < length; ++i) {
        destination[i] = source[i];
    }
}

}

String::String() : data_(nullptr), size_(0), mapped_(0) {}

String::String(String&& other) noexcept
    : data_(other.data_), size_(other.size_), mapped_(other.mapped_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.mapped_ = 0;
}

String& String::operator=(String&& other) noexcept {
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

String::~String() {
    release();
}

bool String::append(const char* value) {
    if (value == nullptr) {
        return false;
    }
    usize length = 0;
    while (value[length] != '\0') {
        ++length;
    }
    return append_n(value, length);
}

bool String::append_n(const char* value, usize length) {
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
    copy_bytes(data_ + old_size, value, length);
    size_ = required;
    data_[size_] = '\0';
    return true;
}

void String::clear() {
    size_ = 0;
    if (data_ != nullptr) {
        data_[0] = '\0';
    }
}

const char* String::data() const {
    return data_ == nullptr ? "" : data_;
}

usize String::size() const {
    return size_;
}

bool String::empty() const {
    return size_ == 0;
}

bool String::reserve(usize required) {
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
        copy_bytes(next, data_, size_ + 1);
        detail::syscall3(11, reinterpret_cast<uptr>(data_), mapped_, 0);
    } else {
        next[0] = '\0';
    }
    data_ = next;
    mapped_ = map_size;
    return true;
}

void String::release() {
    if (data_ != nullptr) {
        detail::syscall3(11, reinterpret_cast<uptr>(data_), mapped_, 0);
        data_ = nullptr;
        size_ = 0;
        mapped_ = 0;
    }
}

}
