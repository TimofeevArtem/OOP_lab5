#pragma once
#include "Product.h"

class Criterion{
public:
    virtual ~Criterion();
    virtual int check(const Product& product) const = 0;
};

class PriceCriterion : public Criterion{
public:
    PriceCriterion(double maxPrice);
    int check(const Product& product) const override;

private:
    double maxPrice_;
};

class CategoryCriterion : public Criterion{
public:
    CategoryCriterion();
    int check(const Product& product) const override;
};

class AllCriterion : public Criterion{
public:
    AllCriterion();
    int check(const Product& product) const override;
};