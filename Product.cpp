#include <cstring>
#include <utility>
#include "Product.h"

std::size_t Product::count_ = 0;

Product::Product(){
    title_ = std::make_unique<char[]>(1);
    category_ = std::make_unique<char[]>(1);

    title_[0] = '\0';
    category_[0] = '\0';
    price_ = 0;

    count_++;
}

Product::Product(const char* title, const char* category, double price){
    if (title == nullptr){
        title = "";
    }

    if (category == nullptr){
        category = "";
    }

    title_ = std::make_unique<char[]>(std::strlen(title) + 1);
    category_ = std::make_unique<char[]>(std::strlen(category) + 1);

    std::strcpy(title_.get(), title);
    std::strcpy(category_.get(), category);
    price_ = price;

    count_++;
}

Product::Product(const Product& product){
    title_ = std::make_unique<char[]>(std::strlen(product.getTitle()) + 1);
    category_ = std::make_unique<char[]>(std::strlen(product.getCategory()) + 1);

    std::strcpy(title_.get(), product.getTitle());
    std::strcpy(category_.get(), product.getCategory());
    price_ = product.price_;

    count_++;
}

Product::Product(Product&& product) noexcept{
    title_ = std::move(product.title_);
    category_ = std::move(product.category_);
    price_ = product.price_;

    count_++;
}

Product& Product::operator=(const Product& product){
    if (this == &product){
        return *this;
    }

    std::unique_ptr<char[]> newTitle = std::make_unique<char[]>(std::strlen(product.getTitle()) + 1);
    std::unique_ptr<char[]> newCategory = std::make_unique<char[]>(std::strlen(product.getCategory()) + 1);

    std::strcpy(newTitle.get(), product.getTitle());
    std::strcpy(newCategory.get(), product.getCategory());

    title_ = std::move(newTitle);
    category_ = std::move(newCategory);
    price_ = product.price_;

    return *this;
}

Product& Product::operator=(Product&& product) noexcept{
    if (this == &product){
        return *this;
    }

    title_ = std::move(product.title_);
    category_ = std::move(product.category_);
    price_ = product.price_;

    return *this;
}

Product::~Product(){
    --count_;
}

std::size_t Product::getCount() noexcept{
    return count_;
}

const char* Product::getTitle() const noexcept{
    if (title_ == nullptr){
        return "";
    }
    return title_.get();
}

const char* Product::getCategory() const noexcept{
    if (category_ == nullptr){
        return "";
    }
    return category_.get();
}

double Product::getPrice() const noexcept{
    return price_;
}

int Product::operator<(const Product& product) const noexcept{
    return price_ < product.price_;
}

int Product::operator==(const Product& product) const noexcept{
    return price_ == product.price_;
}
