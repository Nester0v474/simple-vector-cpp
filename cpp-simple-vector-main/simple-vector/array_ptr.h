#pragma once

#include <cstddef>
#include <utility>
#include <stdexcept>

template <typename Type>
class ArrayPtr {
public:
    ArrayPtr() noexcept = default;

    explicit ArrayPtr(size_t size) {
        if (size > 0) {
            raw_ptr_ = new Type[size]();
        }
    }

    explicit ArrayPtr(Type* raw_ptr) noexcept
        : raw_ptr_(raw_ptr) {
    }

    ArrayPtr(const ArrayPtr&) = delete;
    ArrayPtr& operator=(const ArrayPtr&) = delete;

    ArrayPtr(ArrayPtr&& other) noexcept
        : raw_ptr_(other.raw_ptr_) {
        other.raw_ptr_ = nullptr;
    }

    ArrayPtr& operator=(ArrayPtr&& other) noexcept {
        if (this != &other) {
            delete[] raw_ptr_;
            raw_ptr_ = other.raw_ptr_;
            other.raw_ptr_ = nullptr;
        }
        return *this;
    }

    ~ArrayPtr() {
        delete[] raw_ptr_;
    }

    Type& operator[](size_t index) noexcept {
        return raw_ptr_[index];
    }

    const Type& operator[](size_t index) const noexcept {
        return raw_ptr_[index];
    }

    Type* Get() const noexcept {
        return raw_ptr_;
    }

    Type* Release() noexcept {
        Type* old_ptr = raw_ptr_;
        raw_ptr_ = nullptr;
        return old_ptr;
    }

    void Reset(Type* new_ptr = nullptr) noexcept {
        delete[] raw_ptr_;
        raw_ptr_ = new_ptr;
    }

    void swap(ArrayPtr& other) noexcept {
        std::swap(raw_ptr_, other.raw_ptr_);
    }

    explicit operator bool() const noexcept {
        return raw_ptr_ != nullptr;
    }

private:
    Type* raw_ptr_ = nullptr; 
};
