
#include <iostream>
#include <memory>
#include <utility>

#include "Product.h"
#include "BinaryTree.h"
#include "Selection.h"
#include "Criteria.h"

int main(){
    std::cout << "========== PRODUCTS ==========" << std::endl;

    Product product1{};
    Product product2{"Phone", "Electronics", 1000.0};
    Product product3{"Book", "Education", 20.0};

    std::cout << "1: " << product1 << std::endl;
    std::cout << "2: " << product2 << std::endl;
    std::cout << "3: " << product3 << std::endl;

    Product product4 = product2;
    std::cout << "4 (copy): " << product4 << std::endl;

    Product product5 = std::move(product3);
    std::cout << "5 (move): " << product5 << std::endl;
    std::cout << "3 (after move): " << product3 << std::endl;

    std::cout << "2 == 4: " << (product2 == product4) << std::endl;
    std::cout << "2 < 5: " << (product2 < product5) << std::endl;

    std::cout << "Live products: " << Product::getCount() << std::endl;

    std::cout << "========== BINARY TREE ==========" << std::endl;

    BinaryTree tree1{};

    std::cout << "Initial size: " << tree1.size() << std::endl;
    std::cout << "Initial height: " << tree1.height() << std::endl;

    std::shared_ptr<Product> phone = std::make_shared<Product>("Phone", "Electronics", 1000.0);

    std::shared_ptr<Product> book = std::make_shared<Product>("Book", "Education", 20.0);

    std::shared_ptr<Product> laptop = std::make_shared<Product>("Laptop", "Electronics", 2000.0);

    std::shared_ptr<Product> tablet = std::make_shared<Product>("Tablet", "Electronics", 500.0);

    std::shared_ptr<Product> pen = std::make_shared<Product>("Pen", "Education", 5.0);

    tree1.insert(phone);
    tree1.insert(book);
    tree1.insert(laptop);
    tree1.insert(tablet);
    tree1.insert(pen);

    std::cout << "Tree size: " << tree1.size() << std::endl;
    std::cout << "Tree height: " << tree1.height() << std::endl;

    std::cout << "========== SEARCH ==========" << std::endl;

    Product searchKey{"Unknown", "Unknown", 1000.0};

    std::weak_ptr<Product> searchResult = tree1.search(searchKey);
    std::shared_ptr<Product> found = searchResult.lock();

    if(found != nullptr){
        std::cout << "Found: " << *found << std::endl;
    }
    else{
        std::cout << "Product not found" << std::endl;
    }

    Product missingProduct{"Missing", "Unknown", 9999.0};

    std::weak_ptr<Product> missingResult = tree1.search(missingProduct);

    std::cout << "Missing product found: " << (!missingResult.expired()) << std::endl;

    std::cout << "========== SELECTION ==========" << std::endl;

    AllCriterion allCriterion;
    Selection allSelection = tree1.select(allCriterion);

    std::cout << "All products: " << allSelection.size() << std::endl;

    for(std::size_t i = 0; i < allSelection.size(); ++i){
        std::shared_ptr<Product> current = allSelection[i].lock();

        if(current != nullptr){
            std::cout << i + 1 << ": " << *current << std::endl;
        }
    }

    std::cout << "========== PRICE CRITERION ==========" << std::endl;

    PriceCriterion priceCriterion(1000.0);
    Selection cheapSelection = tree1.select(priceCriterion);

    std::cout << "Products cheaper than 1000: " << cheapSelection.size() << std::endl;

    for(std::size_t i = 0; i < cheapSelection.size(); ++i){
        std::shared_ptr<Product> current = cheapSelection[i].lock();

        if(current != nullptr){
            std::cout << i + 1 << ": " << *current << std::endl;
        }
    }

    std::cout << "========== SELECTION COPY ==========" << std::endl;

    Selection selectionCopy = allSelection;

    std::cout << "Original selection size: " << allSelection.size() << std::endl;

    std::cout << "Copied selection size: " << selectionCopy.size() << std::endl;

    std::cout << "========== SELECTION MOVE ==========" << std::endl;

    Selection selectionMoved = std::move(selectionCopy);

    std::cout << "Moved selection size: " << selectionMoved.size() << std::endl;

    std::cout << "Source selection size: "
              << selectionCopy.size() << std::endl;

    std::cout << "========== REMOVE ==========" << std::endl;

    Product removeKey{"Book", "Education", 20.0};

    std::cout << "Remove result: " << tree1.remove(removeKey) << std::endl;

    std::cout << "Tree size after remove: " << tree1.size() << std::endl;
    std::cout << "Tree height after remove: " << tree1.height() << std::endl;

    std::cout << "Book reference expired: " << allSelection[0].expired() << std::endl;

    std::cout << "Selection size after remove: " << allSelection.size() << std::endl;

    std::cout << "========== SEARCH AFTER REMOVE ==========" << std::endl;

    std::weak_ptr<Product> removedResult = tree1.search(removeKey);

    std::cout << "Removed product found: " << (!removedResult.expired()) << std::endl;

    std::cout << "========== REMOVE MISSING ==========" << std::endl;

    Product anotherMissing{"Unknown", "Unknown", 9999.0};

    std::cout << "Remove missing result: " << tree1.remove(anotherMissing) << std::endl;

    std::cout << "Tree size: " << tree1.size() << std::endl;

    std::cout << "========== TREE MOVE ==========" << std::endl;

    BinaryTree tree2 = std::move(tree1);

    std::cout << "Moved tree size: " << tree2.size() << std::endl;
    std::cout << "Original tree size: " << tree1.size() << std::endl;

    std::cout << "Live products: " << Product::getCount() << std::endl;

    return 0;
}
