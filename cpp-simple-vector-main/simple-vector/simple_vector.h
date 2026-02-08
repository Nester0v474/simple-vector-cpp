#pragma once

#include <cassert>
#include <initializer_list>
#include <stdexcept>
#include <algorithm>
#include <memory>
#include "array_ptr.h" 

template <typename Type>
class SimpleVector {
public:
    using Iterator = Type*;
    using ConstIterator = const Type*;

    class ReserveProxyObj {
    public:
        explicit ReserveProxyObj(size_t capacity) : capacity_(capacity) {}

        size_t GetCapacity() const noexcept {
            return capacity_;
        }

    private:
        size_t capacity_;
    };

    SimpleVector() noexcept : size_(0), capacity_(0), data_() {}

    explicit SimpleVector(ReserveProxyObj reserve_proxy)
        : size_(0), capacity_(reserve_proxy.GetCapacity()), data_(capacity_) {}

    explicit SimpleVector(size_t size) 
        : size_(size), capacity_(size), data_(capacity_) {}

    SimpleVector(size_t size, const Type& value) 
        : size_(size), capacity_(size), data_(capacity_) {
        std::fill(data_.Get(), data_.Get() + size, value);
    }

    SimpleVector(std::initializer_list<Type> init) 
        : size_(init.size()), capacity_(init.size()), data_(capacity_) {
        std::copy(init.begin(), init.end(), data_.Get());
    }

    SimpleVector(SimpleVector&& other) noexcept 
        : size_(other.size_), capacity_(other.capacity_), data_(std::move(other.data_)) {
        other.size_ = 0;
        other.capacity_ = 0;
    }

    SimpleVector& operator=(SimpleVector&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    SimpleVector(const SimpleVector& other) 
        : size_(other.size_), capacity_(other.capacity_), data_(capacity_) {
        std::copy(other.data_.Get(), other.data_.Get() + size_, data_.Get());
    }

    SimpleVector& operator=(const SimpleVector& rhs) {
        if (this != &rhs) {
            SimpleVector temp(rhs);
            swap(temp);
        }
        return *this;
    }

    ~SimpleVector() = default;

    size_t GetSize() const noexcept {
        return size_;
    }

    size_t GetCapacity() const noexcept {
        return capacity_;
    }

    bool IsEmpty() const noexcept {
        return size_ == 0;
    }

    Type& operator[](size_t index) noexcept {
        return data_[index];
    }

    const Type& operator[](size_t index) const noexcept {
        return data_[index];
    }

    Type& At(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    const Type& At(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    void Clear() noexcept {
        size_ = 0;
    }

    void Resize(size_t new_size) {
        if (new_size < size_) {
            size_ = new_size;
        } else {
            Reserve(new_size);
            for (size_t i = size_; i < new_size; ++i) {
                data_[i] = Type();
            }
            size_ = new_size;
        }
    }

    void PushBack(Type&& item) {
        if (size_ == capacity_) {
            Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data_[size_] = std::move(item);
        ++size_;
    }

    void PopBack() noexcept {
        assert(size_ > 0);
        --size_;
    }

    Iterator Insert(ConstIterator pos, Type&& value) {
        assert(pos >= begin() && pos <= end());
        size_t index = static_cast<size_t>(pos - data_.Get());
        if (size_ == capacity_) {
            Reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        std::move(data_.Get() + index, data_.Get() + size_, data_.Get() + index + 1);
        data_[index] = std::move(value);
        ++size_;
        return data_.Get() + index;
    }

    Iterator Erase(ConstIterator pos) {
        assert(pos >= begin() && pos < end());
        size_t index = static_cast<size_t>(pos - data_.Get());
        std::move(data_.Get() + index + 1, data_.Get() + size_, data_.Get() + index);
        --size_;
        return data_.Get() + index;
    }

    void swap(SimpleVector& other) noexcept {
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
        std::swap(data_, other.data_);
    }

    Iterator begin() noexcept {
        return data_.Get();
    }

    Iterator end() noexcept {
        return data_.Get() + size_;
    }

    ConstIterator begin() const noexcept {
        return data_.Get();
    }

    ConstIterator end() const noexcept {
        return data_.Get() + size_;
    }

    ConstIterator cbegin() const noexcept {
        return data_.Get();
    }

    ConstIterator cend() const noexcept {
        return data_.Get() + size_;
    }

    void Reserve(size_t new_capacity) {
        if (new_capacity > capacity_) {
            ArrayPtr<Type> new_data(new_capacity);
            std::move(data_.Get(), data_.Get() + size_, new_data.Get());
            data_.swap(new_data);
            capacity_ = new_capacity;
        }
    }

private:
    size_t size_;
    size_t capacity_;
    ArrayPtr<Type> data_;
};

template <typename Type>
inline bool operator==(const SimpleVector<Type>& lhs, const SimpleVector<Type>& rhs) {
    return lhs.GetSize() == rhs.GetSize() && std::equal(lhs.begin(), lhs.end(), rhs.begin());
}

template <typename Type>
inline bool operator!=(const SimpleVector<Type>& lhs, const SimpleVector<Type>& rhs) {
    return !(lhs == rhs);
}

template <typename Type>
inline bool operator<(const SimpleVector<Type>& lhs, const SimpleVector<Type>& rhs) {
    return std::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

template <typename Type>
inline bool operator<=(const SimpleVector<Type>& lhs, const SimpleVector<Type>& rhs) {
    return !(rhs < lhs);
}

template <typename Type>
inline bool operator>(const SimpleVector<Type>& lhs, const SimpleVector<Type>& rhs) {
    return rhs < lhs;
}

template <typename Type>
inline bool operator>=(const SimpleVector<Type>& lhs, const SimpleVector<Type>& rhs) {
    return !(lhs < rhs);
}

inline SimpleVector<int>::ReserveProxyObj Reserve(size_t capacity_to_reserve) {
    return SimpleVector<int>::ReserveProxyObj(capacity_to_reserve);
}
