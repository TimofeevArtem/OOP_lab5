#include "Selection.h"
#include <utility>
#include <stdexcept>

Selection::Selection(){
    size_ = 0;
    capacity_ = 0;
}

Selection::Selection(const Selection& selection){
    size_ = selection.size_;
    capacity_ = selection.capacity_;

    if (capacity_ > 0){
        data_ = std::make_unique<std::weak_ptr<Product>[]>(capacity_);

        for(std::size_t i = 0; i < size_; i++){
            data_[i] = selection.data_[i];
        }
    }
}

Selection::Selection(Selection&& selection) noexcept{
    data_ = std::move(selection.data_);
    size_ = selection.size_;
    capacity_ = selection.capacity_;

    selection.size_ = 0;
    selection.capacity_ = 0;
}

Selection& Selection::operator=(const Selection& selection){
    if (this == &selection){
        return *this;
    }

    Selection temp(selection);

    data_ = std::move(temp.data_);
    size_ = temp.size_;
    capacity_ = temp.capacity_;

    return *this;
}

Selection& Selection::operator=(Selection&& selection) noexcept{
    if (this == &selection){
        return *this;
    }

    data_ = std::move(selection.data_);
    size_ = selection.size_;
    capacity_ = selection.capacity_;

    selection.size_ = 0;
    selection.capacity_ = 0;

    return *this;
}

Selection::~Selection() = default;

void Selection::reserve(std::size_t newCapacity){
    if (newCapacity <= capacity_){
        return;
    }

    std::unique_ptr<std::weak_ptr<Product>[]> newData = std::make_unique<std::weak_ptr<Product>[]>(newCapacity);

    for(std::size_t i = 0; i < size_; i++){
        newData[i] = data_[i];
    }

    data_ = std::move(newData);
    capacity_ = newCapacity;
}

void Selection::add(const std::shared_ptr<Product>& product){
    if (size_ == capacity_){
        std::size_t newCapacity = 1;

        if (capacity_ > 0){
            newCapacity = capacity_ * 2;
        }

        reserve(newCapacity);
    }

    data_[size_] = product;
    size_++;
}

std::size_t Selection::size() const noexcept{
    return size_;
}

std::size_t Selection::capacity() const noexcept{
    return capacity_;
}

int Selection::empty() const noexcept{
    return size_ == 0;
}

const std::weak_ptr<Product>& Selection::operator[](std::size_t index) const{
    if (index >= size_){
        throw std::out_of_range("Selection index out of range");
    }

    return data_[index];
}