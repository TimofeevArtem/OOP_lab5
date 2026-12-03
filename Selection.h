#pragma once
#include <memory>
#include <cstddef>

class Product;

class Selection{
public:
    Selection();
    Selection(const Selection& selection);
    Selection(Selection&& selection) noexcept;
    Selection& operator=(const Selection& selection);
    Selection& operator=(Selection&& selection) noexcept;
    ~Selection();

    void add(const std::shared_ptr<Product>& product);

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;
    int empty() const noexcept;

    const std::weak_ptr<Product>& operator[](std::size_t index) const;

private:
    std::unique_ptr<std::weak_ptr<Product>[]> data_;
    std::size_t size_;
    std::size_t capacity_;

    void reserve(std::size_t newCapacity);
};
