#include "Criteria.h"
#include <cstring>

Criterion::~Criterion() = default;

PriceCriterion::PriceCriterion(double maxPrice){
    maxPrice_ = maxPrice;
}

int PriceCriterion::check(const Product& product) const{
    return product.getPrice() < maxPrice_;
}

AllCriterion::AllCriterion(){
}

int AllCriterion::check(const Product& product) const{
    return true;
}