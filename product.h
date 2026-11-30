#pragma once
#include <memory>
#include <cstddef>

class Product{
public:
    Product();
    Product(const char* title, const char* category, double price);
    Product(const Product& product);
    Product(Product&& product) noexcept;
    Product& operator=(const Product& product);
    Product& operator=(Product&& product) noexcept;
    ~Product();

    static std::size_t getCount() noexcept;
    const char* getTitle() const noexcept;
    const char* getCategory() const noexcept;
    double getPrice() const noexcept;

    int operator<(const Product& product) const noexcept;
    int operator>(const Product& product) const noexcept;
    int operator==(const Product& product) const noexcept;

private:
    double price_;
    std::unique_ptr<char[]> title_;
    std::unique_ptr<char[]> category_;
    static std::size_t count_;
};