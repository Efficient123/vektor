#pragma once

#include <cstddef>
#include <iostream>

namespace vutils {
    template <typename T>
    class Vektor {
    public:
        Vektor();
        ~Vektor();

        void push_back(const T &data);
        void print_all() const;

        void pop_back();

        T* begin();
        T* end();

        T* data();

        void shift();
        void unshift(const T &data);

        void slice(T* start, T* end);

        T* getPointer(int elem);

        const std::size_t size() const;

        T& operator[](std::size_t index);
        const T& operator[](std::size_t index) const;
    private:
        T* data_;
        std::size_t size_;
        std::size_t capacity_;
    };

    // Implmentations:

    template <typename T>
    Vektor<T>::Vektor(): data_(nullptr), size_(0), capacity_(10) {
        data_ = new T[capacity_];
    }

    template <typename T>
    Vektor<T>::~Vektor() {
        delete[] data_;
    }

    template <typename T>
    void Vektor<T>::push_back(const T &data) {
        if (size_ < capacity_) {
            data_[size_] = data;
            size_++;
        } else {
            T* data_copy = new T[capacity_ * 2];
            for (int i = 0; i < size_; ++i) {
                data_copy[i] = data_[i];
            }
            data_copy[size_] = data;

            capacity_ *= 2;
            size_++;

            delete[] data_;

            data_ = data_copy;
        }
    }

    template <typename T>
    void Vektor<T>::print_all() const
    {
        for (int i = 0; i < size_; ++i) {
            std::cout << data_[i] << std::endl;
        }
    }

    template <typename T>
    void Vektor<T>::pop_back() {
        T* data_copy = new T[capacity_];
        for (int i = 0; i < size_ - 1; ++i) {
            data_copy[i] = data_[i];
        }

        delete[] data_;
        size_--;

        data_ = data_copy;
    }

    template <typename T>
    T* Vektor<T>::begin() {
        return data_[0];
    }

    template <typename T>
    T* Vektor<T>::end() {
        return data_ + size_;
    }

    template <typename T>
    T* Vektor<T>::getPointer(int elem) {
        if (elem < 0 || elem >= size_) return nullptr;
        return data_ + elem;
    }

    template <typename T>
    T* Vektor<T>::data() {
        return data_;
    }

    template <typename T>
    void Vektor<T>::shift() {
        T* data_copy = new T[capacity_];

        for (int i = 1; i < size_; ++i)
        {
            data_copy[i - 1] = data_[i];
        }

        delete[] data_;
        size_--;

        data_ = data_copy;
    }

    template <typename T>
    void Vektor<T>::unshift(const T &data) {
        T* data_copy = new T[capacity_ + 1];
        data_copy[0] = data;

        for (int i = 0; i < size_; ++i)
        {
            data_copy[i + 1] = data_[i];
        }

        delete[] data_;
        size_++;

        data_ = data_copy;
    }

    template <typename T>
    void Vektor<T>::slice(T *start, T *end)
    {
        if (start > end || end > data_ + size_ || start < data_ ) {
            std::cerr << "Invalid size." << std::endl;
            return;
        }

        std::size_t new_size = end - start;

        T* data_copy = new T[capacity_];

        for (std::size_t i = 0; i < new_size; ++i) {
            data_copy[i] = start[i];
        }

        delete[] data_;

        data_ = data_copy;
        size_ = new_size;
    }

    template <typename T>
    const std::size_t Vektor<T>::size() const
    {
        return size_;
    }

    template <typename T>
    T &Vektor<T>::operator[](std::size_t index)
    {
        return data_[index];
    }

    template <typename T>
    const T &Vektor<T>::operator[](std::size_t index) const
    {
        return data_[index];
    }
}