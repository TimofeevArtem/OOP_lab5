
#include <gtest/gtest.h>
#include <memory>
#include <cstring>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <cstddef>

#include "Product.h"
#include "Node.h"
#include "Selection.h"
#include "Criteria.h"
#include "BinaryTree.h"

// Вспомогательные функции

std::shared_ptr<Product> makeProduct(const char* title, const char* category, double price){
    return std::make_shared<Product>(title, category, price);
}

void insertProduct(BinaryTree& tree, const char* title, const char* category, double price){
    tree.insert(makeProduct(title, category, price));
}

void expectAscending(const Selection& selection){
    for(std::size_t i = 1; i < selection.size(); ++i){
        std::shared_ptr<Product> previous = selection[i - 1].lock();
        std::shared_ptr<Product> current = selection[i].lock();

        ASSERT_NE(previous, nullptr);
        ASSERT_NE(current, nullptr);

        EXPECT_LT(previous->getPrice(), current->getPrice());
    }
}

void expectDescending(const Selection& selection){
    for(std::size_t i = selection.size(); i > 1; --i){
        std::shared_ptr<Product> previous = selection[i - 1].lock();
        std::shared_ptr<Product> current = selection[i - 2].lock();

        ASSERT_NE(previous, nullptr);
        ASSERT_NE(current, nullptr);

        EXPECT_GT(previous->getPrice(), current->getPrice());
    }
}

void expectSelectionContains(const Selection& selection, std::size_t index, double price){
    ASSERT_LT(index, selection.size());

    std::shared_ptr<Product> product = selection[index].lock();

    ASSERT_NE(product, nullptr);
    EXPECT_DOUBLE_EQ(product->getPrice(), price);
}

// Product tests

TEST(ProductTests, DefaultConstructor){
    Product product;

    ASSERT_NE(product.getTitle(), nullptr);
    ASSERT_NE(product.getCategory(), nullptr);

    EXPECT_STREQ(product.getTitle(), "");
    EXPECT_STREQ(product.getCategory(), "");
    EXPECT_DOUBLE_EQ(product.getPrice(), 0.0);
}

TEST(ProductTests, ParameterizedConstructor){
    Product product("Phone", "Electronics", 1000.0);

    ASSERT_NE(product.getTitle(), nullptr);
    ASSERT_NE(product.getCategory(), nullptr);

    EXPECT_STREQ(product.getTitle(), "Phone");
    EXPECT_STREQ(product.getCategory(), "Electronics");
    EXPECT_DOUBLE_EQ(product.getPrice(), 1000.0);
}

TEST(ProductTests, CopyConstructor){
    Product original("Phone", "Electronics", 1000.0);
    Product copy(original);

    EXPECT_STREQ(copy.getTitle(), "Phone");
    EXPECT_STREQ(copy.getCategory(), "Electronics");
    EXPECT_DOUBLE_EQ(copy.getPrice(), 1000.0);

    EXPECT_NE(original.getTitle(), copy.getTitle());
    EXPECT_NE(original.getCategory(), copy.getCategory());
}

TEST(ProductTests, MoveConstructor){
    Product original("Phone", "Electronics", 1000.0);
    Product moved(std::move(original));

    EXPECT_STREQ(moved.getTitle(), "Phone");
    EXPECT_STREQ(moved.getCategory(), "Electronics");
    EXPECT_DOUBLE_EQ(moved.getPrice(), 1000.0);

    ASSERT_NE(original.getTitle(), nullptr);
    ASSERT_NE(original.getCategory(), nullptr);

    EXPECT_STREQ(original.getTitle(), "");
    EXPECT_STREQ(original.getCategory(), "");
}

TEST(ProductTests, CopyAssignment){
    Product original("Phone", "Electronics", 1000.0);
    Product copy;

    copy = original;

    EXPECT_STREQ(copy.getTitle(), "Phone");
    EXPECT_STREQ(copy.getCategory(), "Electronics");
    EXPECT_DOUBLE_EQ(copy.getPrice(), 1000.0);

    EXPECT_NE(original.getTitle(), copy.getTitle());
    EXPECT_NE(original.getCategory(), copy.getCategory());
}

TEST(ProductTests, MoveAssignment){
    Product original("Phone", "Electronics", 1000.0);
    Product moved;

    moved = std::move(original);

    EXPECT_STREQ(moved.getTitle(), "Phone");
    EXPECT_STREQ(moved.getCategory(), "Electronics");
    EXPECT_DOUBLE_EQ(moved.getPrice(), 1000.0);

    ASSERT_NE(original.getTitle(), nullptr);
    ASSERT_NE(original.getCategory(), nullptr);

    EXPECT_STREQ(original.getTitle(), "");
    EXPECT_STREQ(original.getCategory(), "");
}

TEST(ProductTests, Comparison){
    Product first("Phone", "Electronics", 100.0);
    Product second("Laptop", "Electronics", 200.0);
    Product third("Tablet", "Electronics", 100.0);

    EXPECT_TRUE(first < second);
    EXPECT_FALSE(second < first);

    EXPECT_TRUE(first == third);
    EXPECT_FALSE(first == second);
}

TEST(ProductTests, LiveCounter){
    std::size_t startCount = Product::getCount();

    {
        Product first("Phone", "Electronics", 100.0);
        Product second("Laptop", "Electronics", 200.0);

        EXPECT_EQ(Product::getCount(), startCount + 2);
    }

    EXPECT_EQ(Product::getCount(), startCount);
}

// Criteria tests

TEST(CriteriaTests, PriceCriterion){
    PriceCriterion criterion(100.0);

    Product cheap("Book", "Education", 50.0);
    Product expensive("Laptop", "Electronics", 500.0);

    EXPECT_TRUE(criterion.check(cheap));
    EXPECT_FALSE(criterion.check(expensive));
}

TEST(CriteriaTests, PriceCriterionBoundary){
    PriceCriterion criterion(100.0);
    Product product("Book", "Education", 100.0);

    EXPECT_FALSE(criterion.check(product));
}

TEST(CriteriaTests, AllCriterion){
    AllCriterion criterion;

    Product first("Book", "Education", 50.0);
    Product second("Laptop", "Electronics", 500.0);

    EXPECT_TRUE(criterion.check(first));
    EXPECT_TRUE(criterion.check(second));
}

// Node tests

TEST(NodeTests, Constructor){
    std::shared_ptr<Product> product = makeProduct("Phone", "Electronics", 100.0);
    Node node(product);

    EXPECT_EQ(node.getProduct(), product);
    EXPECT_EQ(node.getLeft(), nullptr);
    EXPECT_EQ(node.getRight(), nullptr);
}

TEST(NodeTests, SetChildren){
    std::shared_ptr<Product> product = makeProduct("Phone", "Electronics", 100.0);
    Node node(product);

    std::shared_ptr<Product> leftProduct = makeProduct("Book", "Education", 50.0);
    std::shared_ptr<Product> rightProduct = makeProduct("Laptop", "Electronics", 200.0);

    node.getLeft() = std::make_unique<Node>(leftProduct);
    node.getRight() = std::make_unique<Node>(rightProduct);

    ASSERT_NE(node.getLeft(), nullptr);
    ASSERT_NE(node.getRight(), nullptr);

    EXPECT_EQ(node.getLeft()->getProduct(), leftProduct);
    EXPECT_EQ(node.getRight()->getProduct(), rightProduct);
}

// Selection tests

TEST(SelectionTests, DefaultConstructor){
    Selection selection;

    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.size(), 0);
}

TEST(SelectionTests, Add){
    Selection selection;
    std::shared_ptr<Product> product = makeProduct("Phone", "Electronics", 100.0);

    selection.add(product);

    EXPECT_FALSE(selection.empty());
    EXPECT_EQ(selection.size(), 1);
    expectSelectionContains(selection, 0, 100.0);
}

TEST(SelectionTests, AddMultiple){
    Selection selection;

    std::shared_ptr<Product> first = makeProduct("Book", "Education", 10.0);
    std::shared_ptr<Product> second = makeProduct("Phone", "Electronics", 100.0);
    std::shared_ptr<Product> third = makeProduct("Laptop", "Electronics", 500.0);

    selection.add(first);
    selection.add(second);
    selection.add(third);

    EXPECT_EQ(selection.size(), 3);
}

TEST(SelectionTests, IndexOperator){
    Selection selection;

    std::shared_ptr<Product> first = makeProduct("Book", "Education", 10.0);
    std::shared_ptr<Product> second = makeProduct("Phone", "Electronics", 100.0);

    selection.add(first);
    selection.add(second);

    expectSelectionContains(selection, 0, 10.0);
    expectSelectionContains(selection, 1, 100.0);
}

TEST(SelectionTests, InvalidIndex){
    Selection selection;

    EXPECT_THROW(selection[0], std::out_of_range);
}

TEST(SelectionTests, CopyConstructor){
    Selection original;

    std::shared_ptr<Product> first = makeProduct("Book", "Education", 10.0);
    std::shared_ptr<Product> second = makeProduct("Phone", "Electronics", 100.0);

    original.add(first);
    original.add(second);

    Selection copy(original);

    EXPECT_EQ(copy.size(), original.size());

    expectSelectionContains(copy, 0, 10.0);
    expectSelectionContains(copy, 1, 100.0);

    std::shared_ptr<Product> third = makeProduct("Laptop", "Electronics", 500.0);
    copy.add(third);

    EXPECT_EQ(copy.size(), 3);
    EXPECT_EQ(original.size(), 2);
}

TEST(SelectionTests, CopyAssignment){
    Selection original;

    std::shared_ptr<Product> first = makeProduct("Book", "Education", 10.0);
    std::shared_ptr<Product> second = makeProduct("Phone", "Electronics", 100.0);

    original.add(first);
    original.add(second);

    Selection copy;
    copy = original;

    EXPECT_EQ(copy.size(), original.size());

    expectSelectionContains(copy, 0, 10.0);
    expectSelectionContains(copy, 1, 100.0);

    std::shared_ptr<Product> third = makeProduct("Laptop", "Electronics", 500.0);
    copy.add(third);

    EXPECT_EQ(copy.size(), 3);
    EXPECT_EQ(original.size(), 2);
}

TEST(SelectionTests, MoveConstructor){
    Selection original;

    std::shared_ptr<Product> first = makeProduct("Book", "Education", 10.0);
    std::shared_ptr<Product> second = makeProduct("Phone", "Electronics", 100.0);

    original.add(first);
    original.add(second);

    Selection moved(std::move(original));

    EXPECT_TRUE(original.empty());
    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(moved.size(), 2);
    expectSelectionContains(moved, 0, 10.0);
    expectSelectionContains(moved, 1, 100.0);
}

TEST(SelectionTests, MoveAssignment){
    Selection original;

    std::shared_ptr<Product> first = makeProduct("Book", "Education", 10.0);
    std::shared_ptr<Product> second = makeProduct("Phone", "Electronics", 100.0);

    original.add(first);
    original.add(second);

    Selection moved;
    moved = std::move(original);

    EXPECT_TRUE(original.empty());
    EXPECT_EQ(original.size(), 0);

    EXPECT_EQ(moved.size(), 2);
    expectSelectionContains(moved, 0, 10.0);
    expectSelectionContains(moved, 1, 100.0);
}

TEST(SelectionTests, WeakPointerExpiration){
    Selection selection;
    std::shared_ptr<Product> product = makeProduct("Phone", "Electronics", 100.0);

    selection.add(product);

    EXPECT_FALSE(selection[0].expired());

    product.reset();

    EXPECT_TRUE(selection[0].expired());
    EXPECT_EQ(selection.size(), 1);
}

// BinaryTree tests

TEST(BinaryTreeTests, DefaultConstructor){
    BinaryTree tree;

    EXPECT_EQ(tree.size(), 0);
    EXPECT_EQ(tree.height(), 0);
}

TEST(BinaryTreeTests, Insert){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);

    EXPECT_EQ(tree.size(), 1);
    EXPECT_EQ(tree.height(), 1);
}

TEST(BinaryTreeTests, InsertMultiple){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);
    insertProduct(tree, "Book", "Education", 50.0);
    insertProduct(tree, "Laptop", "Electronics", 200.0);

    EXPECT_EQ(tree.size(), 3);
}

TEST(BinaryTreeTests, DuplicateKey){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);
    insertProduct(tree, "Tablet", "Electronics", 100.0);

    EXPECT_EQ(tree.size(), 1);
}

TEST(BinaryTreeTests, Search){
    BinaryTree tree;

    std::shared_ptr<Product> stored = makeProduct("Phone", "Electronics", 100.0);
    tree.insert(stored);

    Product searchProduct("Different", "Different", 100.0);

    std::weak_ptr<Product> result = tree.search(searchProduct);
    std::shared_ptr<Product> found = result.lock();

    ASSERT_NE(found, nullptr);

    EXPECT_EQ(found, stored);
    EXPECT_NE(found.get(), &searchProduct);
    EXPECT_STREQ(found->getTitle(), "Phone");
    EXPECT_STREQ(found->getCategory(), "Electronics");
}

TEST(BinaryTreeTests, SearchMissing){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);

    Product missing("Book", "Education", 500.0);

    std::weak_ptr<Product> result = tree.search(missing);

    EXPECT_TRUE(result.expired());
}

TEST(BinaryTreeTests, SearchAfterRemove){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);

    Product key("Phone", "Electronics", 100.0);

    EXPECT_TRUE(tree.remove(key));

    std::weak_ptr<Product> result = tree.search(key);

    EXPECT_TRUE(result.expired());
}

TEST(BinaryTreeTests, HeightEmpty){
    BinaryTree tree;

    EXPECT_EQ(tree.height(), 0);
}

TEST(BinaryTreeTests, HeightOneNode){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);

    EXPECT_EQ(tree.height(), 1);
}

TEST(BinaryTreeTests, HeightMultipleLevels){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 50.0);
    insertProduct(tree, "Book", "Education", 30.0);
    insertProduct(tree, "Laptop", "Electronics", 70.0);
    insertProduct(tree, "Tablet", "Electronics", 20.0);
    insertProduct(tree, "Monitor", "Electronics", 40.0);

    EXPECT_EQ(tree.height(), 3);
}

TEST(BinaryTreeTests, InorderAscending){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 30.0);
    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Laptop", "Electronics", 50.0);
    insertProduct(tree, "Tablet", "Electronics", 20.0);
    insertProduct(tree, "Monitor", "Electronics", 40.0);

    AllCriterion criterion;
    Selection selection = tree.select(criterion);

    ASSERT_EQ(selection.size(), 5);
    expectAscending(selection);
}

TEST(BinaryTreeTests, ReverseOrder){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 30.0);
    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Laptop", "Electronics", 50.0);
    insertProduct(tree, "Tablet", "Electronics", 20.0);
    insertProduct(tree, "Monitor", "Electronics", 40.0);

    AllCriterion criterion;
    Selection selection = tree.select(criterion);

    ASSERT_EQ(selection.size(), 5);
    expectDescending(selection);
}

TEST(BinaryTreeTests, RemoveLeaf){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 20.0);
    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Laptop", "Electronics", 30.0);

    Product key("Book", "Education", 10.0);

    EXPECT_TRUE(tree.remove(key));
    EXPECT_EQ(tree.size(), 2);

    AllCriterion criterion;
    Selection selection = tree.select(criterion);

    expectAscending(selection);
}

TEST(BinaryTreeTests, RemoveOneChild){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 20.0);
    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Tablet", "Electronics", 5.0);
    insertProduct(tree, "Laptop", "Electronics", 30.0);

    Product key("Book", "Education", 10.0);

    EXPECT_TRUE(tree.remove(key));
    EXPECT_EQ(tree.size(), 3);

    AllCriterion criterion;
    Selection selection = tree.select(criterion);

    expectAscending(selection);
}

TEST(BinaryTreeTests, RemoveTwoChildren){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 20.0);
    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Laptop", "Electronics", 30.0);
    insertProduct(tree, "Tablet", "Electronics", 25.0);
    insertProduct(tree, "Monitor", "Electronics", 40.0);

    Product key("Phone", "Electronics", 20.0);

    EXPECT_TRUE(tree.remove(key));
    EXPECT_EQ(tree.size(), 4);

    AllCriterion criterion;
    Selection selection = tree.select(criterion);

    expectAscending(selection);
}

TEST(BinaryTreeTests, RemoveMissing){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);

    Product missing("Book", "Education", 500.0);

    EXPECT_FALSE(tree.remove(missing));
    EXPECT_EQ(tree.size(), 1);
}

TEST(BinaryTreeTests, PriceSelection){
    BinaryTree tree;

    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Phone", "Electronics", 100.0);
    insertProduct(tree, "Laptop", "Electronics", 500.0);
    insertProduct(tree, "Pen", "Education", 5.0);

    PriceCriterion criterion(100.0);
    Selection selection = tree.select(criterion);

    ASSERT_EQ(selection.size(), 2);

    expectSelectionContains(selection, 0, 5.0);
    expectSelectionContains(selection, 1, 10.0);
}

TEST(BinaryTreeTests, EmptySelection){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);
    insertProduct(tree, "Laptop", "Electronics", 500.0);

    PriceCriterion criterion(10.0);
    Selection selection = tree.select(criterion);

    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.size(), 0);
}

TEST(BinaryTreeTests, DifferentCriteria){
    BinaryTree tree;

    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Phone", "Electronics", 100.0);
    insertProduct(tree, "Laptop", "Electronics", 500.0);

    PriceCriterion cheapCriterion(100.0);
    AllCriterion allCriterion;

    Selection cheapSelection = tree.select(cheapCriterion);
    Selection allSelection = tree.select(allCriterion);

    EXPECT_EQ(cheapSelection.size(), 1);
    EXPECT_EQ(allSelection.size(), 3);

    expectSelectionContains(cheapSelection, 0, 10.0);
}

TEST(BinaryTreeTests, TreeUnchangedAfterSelection){
    BinaryTree tree;

    insertProduct(tree, "Phone", "Electronics", 100.0);
    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Laptop", "Electronics", 500.0);

    std::size_t originalSize = tree.size();
    std::size_t originalHeight = tree.height();

    AllCriterion criterion;
    Selection selection = tree.select(criterion);

    EXPECT_EQ(tree.size(), originalSize);
    EXPECT_EQ(tree.height(), originalHeight);

    Selection secondSelection = tree.select(criterion);

    EXPECT_EQ(secondSelection.size(), 3);
    expectAscending(secondSelection);
}

TEST(BinaryTreeTests, CopySelectionAfterRemove){
    BinaryTree tree;

    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Phone", "Electronics", 100.0);

    AllCriterion criterion;
    Selection first = tree.select(criterion);
    Selection second(first);

    EXPECT_EQ(first.size(), 2);
    EXPECT_EQ(second.size(), 2);

    Product key("Book", "Education", 10.0);

    EXPECT_TRUE(tree.remove(key));

    EXPECT_EQ(first.size(), 2);
    EXPECT_EQ(second.size(), 2);

    EXPECT_TRUE(first[0].expired());
    EXPECT_TRUE(second[0].expired());

    EXPECT_FALSE(first[1].expired());
    EXPECT_FALSE(second[1].expired());
}

TEST(BinaryTreeTests, SelectionAfterRemove){
    BinaryTree tree;

    insertProduct(tree, "Book", "Education", 10.0);
    insertProduct(tree, "Phone", "Electronics", 100.0);

    AllCriterion criterion;
    Selection selection = tree.select(criterion);

    Product key("Book", "Education", 10.0);

    EXPECT_TRUE(tree.remove(key));

    EXPECT_EQ(selection.size(), 2);
    EXPECT_TRUE(selection[0].expired());
    EXPECT_FALSE(selection[1].expired());
}

TEST(BinaryTreeTests, LiveCounterAfterRemove){
    std::size_t startCount = Product::getCount();

    {
        BinaryTree tree;

        insertProduct(tree, "Book", "Education", 10.0);
        insertProduct(tree, "Phone", "Electronics", 100.0);

        EXPECT_EQ(Product::getCount(), startCount + 2);

        Product key("Book", "Education", 10.0);
        std::size_t countBeforeRemove = Product::getCount();

        EXPECT_TRUE(tree.remove(key));

        EXPECT_EQ(Product::getCount(), countBeforeRemove - 1);
    }

    EXPECT_EQ(Product::getCount(), startCount);
}

TEST(BinaryTreeTests, LiveCounterAfterDestruction){
    std::size_t startCount = Product::getCount();

    {
        BinaryTree tree;

        insertProduct(tree, "Book", "Education", 10.0);
        insertProduct(tree, "Phone", "Electronics", 100.0);
        insertProduct(tree, "Laptop", "Electronics", 500.0);

        EXPECT_EQ(Product::getCount(), startCount + 3);
    }

    EXPECT_EQ(Product::getCount(), startCount);
}

TEST(BinaryTreeTests, MoveConstructor){
    BinaryTree original;

    insertProduct(original, "Book", "Education", 10.0);
    insertProduct(original, "Phone", "Electronics", 100.0);

    BinaryTree moved(std::move(original));

    EXPECT_EQ(original.size(), 0);
    EXPECT_EQ(moved.size(), 2);
}

TEST(BinaryTreeTests, MoveAssignment){
    BinaryTree original;

    insertProduct(original, "Book", "Education", 10.0);
    insertProduct(original, "Phone", "Electronics", 100.0);

    BinaryTree moved;
    moved = std::move(original);

    EXPECT_EQ(original.size(), 0);
    EXPECT_EQ(moved.size(), 2);
}

TEST(BinaryTreeTests, CopyDisabled){
    EXPECT_FALSE(std::is_copy_constructible_v<BinaryTree>);
    EXPECT_FALSE(std::is_copy_assignable_v<BinaryTree>);
}
