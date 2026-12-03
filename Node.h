#pragma once
#include <memory>
#include "Product.h"

class Node{
public:
    Node(std::shared_ptr<Product> product);
    std::shared_ptr<Product> getProduct() const noexcept;
    Node* getLeft() const noexcept;
    Node* getRight() const noexcept;
    void setLeft(std::unique_ptr<Node> left) noexcept;
    void setRight(std::unique_ptr<Node> right) noexcept;

private:
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;
    std::shared_ptr<Product> product_;
};