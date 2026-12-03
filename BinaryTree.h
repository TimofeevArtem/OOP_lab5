#pragma once
#include <memory>
#include <cstddef>

class Node;
class Product;
class Criterion;
class Selection;

class BinaryTree{
public:
    BinaryTree();
    BinaryTree(const BinaryTree& tree) = delete;
    BinaryTree(BinaryTree&& tree) noexcept;
    BinaryTree& operator=(const BinaryTree& tree) = delete;
    BinaryTree& operator=(BinaryTree&& tree) noexcept;
    ~BinaryTree();

    int insert(std::shared_ptr<Product> product);
    int remove(const Product& product);

    std::size_t size() const noexcept;
    std::size_t height() const noexcept;

    std::weak_ptr<Product> search(const Product& product) const;
    Selection select(const Criterion& criterion) const;

private:
    std::unique_ptr<Node> root_;
    std::size_t size_;

    int insertNode(std::unique_ptr<Node>& node, std::shared_ptr<Product> product);
    int removeNode(std::unique_ptr<Node>& node, const Product& product);

    std::unique_ptr<Node>& findMin(std::unique_ptr<Node>& node) const;
    std::size_t getHeight(const std::unique_ptr<Node>& node) const;

    void inorderTraversal(const std::unique_ptr<Node>& node, const Criterion& criterion, Selection& selection) const;
};