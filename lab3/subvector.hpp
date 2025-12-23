#ifndef SUBVECTOR_H
#define SUBVECTOR_H

#include <stdexcept>
#include <cstdlib>
#include <cstddef>

template<typename T>
class Subvector {
public:
    Subvector(T* data, size_t size);
    Subvector(size_t size = 0);
    Subvector(const Subvector<T>& other);
    Subvector(Subvector<T>&& other);
    Subvector<T>& operator=(const Subvector<T>& other);
    Subvector<T>& operator=(Subvector<T>&& other);

    T& operator[](size_t index);

    void append(const T& value);
    void pop();
    void clear();
    void shrink_to_fit();

    size_t size();
    size_t capacity();

    ~Subvector();

private:
    T* data_;
    size_t size_;
    size_t capacity_;
    void _resize(size_t new_capacity);
};

template<typename T>
Subvector<T>::Subvector(T* data, size_t size)
    : data_(data), size_(size), capacity_(size) {}

template<typename T>
Subvector<T>::Subvector(size_t size)
    : data_(reinterpret_cast<T*>(calloc(size, sizeof(T)))), size_(size), capacity_(size) {}

template<typename T>
Subvector<T>::Subvector(const Subvector<T>& other)
    : data_(reinterpret_cast<T*>(calloc(other.capacity_, sizeof(T)))), size_(other.size_), capacity_(other.capacity_) {
    for (size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}

template<typename T>
Subvector<T>::Subvector(Subvector<T>&& other)
{
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
}

template<typename T>
Subvector<T>& Subvector<T>::operator=(const Subvector<T>& other) {
    if (this == &other) {
        return *this;
    }
    free(data_);
    data_ = reinterpret_cast<T*>(calloc(other.capacity_, sizeof(T)));
    size_ = other.size_;
    capacity_ = other.capacity_;
    for (size_t i = 0; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
    return *this;
}

template<typename T>
Subvector<T>& Subvector<T>::operator=(Subvector<T>&& other) {
    if (this == &other) {
        return *this;
    }
    free(data_);
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    return *this;
}


template<typename T>
T& Subvector<T>::operator[](size_t index) {
    if (index >= size_ || index < 0) {
        throw std::out_of_range("Index out of range");
    }
    return data_[index];
}

template<typename T>
void Subvector<T>::append(const T& value) {
    if (size_ == 0) {
        capacity_ = 1;
        _resize(capacity_ * 2);
    }
    if (size_ >= capacity_) {
        _resize(capacity_ * 2);
    }
    data_[size_++] = value;
}

template<typename T>
void Subvector<T>::pop() {
    if (size_ > 0) {
        --size_;
    }
}

template<typename T>
void Subvector<T>::_resize(size_t new_capacity) {
    T* new_data = reinterpret_cast<T*>(calloc(new_capacity, sizeof(T)));
    for (size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    free(data_);
    data_ = new_data;
    capacity_ = new_capacity;
}

template<typename T>
void Subvector<T>::shrink_to_fit() {
    if (size_ < capacity_) {
        _resize(size_);
    }
}


template<typename T>
void Subvector<T>::clear() {
    for (size_t i = 0; i < size_; ++i) {
        data_[i].~T();
    }
    free(data_);
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
}



template<typename T>
size_t Subvector<T>::size() {
    return size_;
}

template<typename T>
size_t Subvector<T>::capacity() {
    return capacity_;
}

template<typename T>
Subvector<T>::~Subvector() {
    free(data_);
    size_ = 0;
    capacity_ = 0;
}



#endif