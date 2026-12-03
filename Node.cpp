#include "Node.h"
#include <utility>

Node::Node(std::shared_ptr<Product> product){
    product_ = std::move(product);
}

std::shared_ptr<Product> Node::getProduct() const noexcept{
    return product_;
}

Node* Node::getLeft() const noexcept {
    return left_.get();
}

Node* Node::getRight() const noexcept {
    return right_.get();
}

void Node::setLeft(std::unique_ptr<Node> left) noexcept{
    left_ = std::move(left);
}

void Node::setRight(std::unique_ptr<Node> right) noexcept{
    right_ = std::move(right);
}