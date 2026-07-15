#include"kxproduct.h"

int main() {
	ProductFactory factory;
	KxProduct* kxProduct = factory.createProduct(ProduceID::MouseProduce);
    kxProduct->showProduct();
	return 0;
}