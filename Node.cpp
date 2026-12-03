#include "Node.h"
#include <utility>

Node::Node(std::shared_ptr<Product> product){
    product_ = std::move(product);
}

const std::shared_ptr<Product>& Node::getProduct() const noexcept {
    return product_;
}

std::unique_ptr<Node>& Node::getLeft() noexcept {
    return left_;
}

std::unique_ptr<Node>& Node::getRight() noexcept {
    return right_;
}

const std::unique_ptr<Node>& Node::getLeft() const noexcept {
    return left_;
}

const std::unique_ptr<Node>& Node::getRight() const noexcept {
    return right_;
}