#include "BinaryTree.h"
#include "Node.h"
#include "Product.h"
#include "Criteria.h"
#include "Selection.h"

BinaryTree::BinaryTree(){
    size_ = 0;
}

BinaryTree::BinaryTree(BinaryTree&& tree) noexcept{
    root_ = std::move(tree.root_);
    size_ = tree.size_;
    tree.size_ = 0;
}

BinaryTree& BinaryTree::operator=(BinaryTree&& tree) noexcept{
    if (this != &tree){
        root_ = std::move(tree.root_);
        size_ = tree.size_;
        tree.size_ = 0;
    }
    return *this;
}

BinaryTree::~BinaryTree() = default;

int BinaryTree::insert(std::shared_ptr<Product> product){
    if (product == nullptr){
        return 0;
    }
    return insertNode(root_, std::move(product));
}

int BinaryTree::remove(const Product& product){
    return removeNode(root_, product);
}

std::size_t BinaryTree::size() const noexcept{
    return size_;
}

std::size_t BinaryTree::height() const noexcept{
    return getHeight(root_);
}

std::weak_ptr<Product> BinaryTree::search(const Product& product) const{
    Node* current = root_.get();

    while(current != nullptr){
        if (*(current->getProduct()) == product){
            return current->getProduct();
        }
        else if (*(current->getProduct()) < product){
            current = current->getRight().get();
        }
        else{
            current = current->getLeft().get();
        }
    }

    return {};
}

int BinaryTree::insertNode(std::unique_ptr<Node>& node, std::shared_ptr<Product> product){
    if (node == nullptr){
        node = std::make_unique<Node>(std::move(product));
        size_++;
        return 1;
    }

    if (*(node->getProduct()) == *product){ 
        return 0;
    }
    else if (*(node->getProduct()) < *product){
        return insertNode(node->getRight(), std::move(product));
    }
    else{
        return insertNode(node->getLeft(), std::move(product));
    }
}

int BinaryTree::removeNode(std::unique_ptr<Node>& node, const Product& product){
    if (node == nullptr){
        return 0;
    }

    if (*(node->getProduct()) == product){
        if (node->getLeft() == nullptr && node->getRight() == nullptr){
            node.reset();
        }
        else if (node->getLeft() == nullptr){
            node = std::move(node->getRight());
        }
        else if (node->getRight() == nullptr){
            node = std::move(node->getLeft());
        }
        else{
            std::unique_ptr<Node>& minNode = findMin(node->getRight());
            std::unique_ptr<Node> newNode = std::move(minNode);
            minNode = std::move(newNode->getRight());
            newNode->getLeft() = std::move(node->getLeft());

            if (newNode->getRight() == nullptr){
                newNode->getRight() = std::move(node->getRight());
            }
            node = std::move(newNode);
        }
        size_--;
        return 1;
    }
    else if (*(node->getProduct()) < product){
        return removeNode(node->getRight(), product);
    }
    else{
        return removeNode(node->getLeft(), product);
    }
}

Selection BinaryTree::select(const Criterion& criterion) const{
    Selection selection;
    inorderTraversal(root_, criterion, selection);
    return selection;
}

void BinaryTree::inorderTraversal(const std::unique_ptr<Node>& node, const Criterion& criterion, Selection& selection) const{
    if (node == nullptr){
        return;
    }

    inorderTraversal(node->getLeft(), criterion, selection);

    if (criterion.check(*node->getProduct())){
        selection.add(node->getProduct());
    }

    inorderTraversal(node->getRight(), criterion, selection);
}


std::size_t BinaryTree::getHeight(const std::unique_ptr<Node>& node) const{
    if (node == nullptr){
        return 0;
    }

    std::size_t leftHeight = getHeight(node->getLeft());
    std::size_t rightHeight = getHeight(node->getRight());

    if (leftHeight > rightHeight){
        return leftHeight + 1;
    }
    else{
        return rightHeight + 1;
    }
}

std::unique_ptr<Node>& BinaryTree::findMin(std::unique_ptr<Node>& node) const{
    if (node->getLeft() == nullptr){
        return node;
    }

    return findMin(node->getLeft());
}