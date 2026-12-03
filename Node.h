#pragma once
#include <memory>
#include "Product.h"

class Node{
public:
    Node(std::shared_ptr<Product> product);
    const std::shared_ptr<Product>& getProduct() const noexcept;
    std::unique_ptr<Node>& getLeft() noexcept;
    std::unique_ptr<Node>& getRight() noexcept;

    const std::unique_ptr<Node>& getLeft() const noexcept;
    const std::unique_ptr<Node>& getRight() const noexcept;

private:
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;
    std::shared_ptr<Product> product_;
};