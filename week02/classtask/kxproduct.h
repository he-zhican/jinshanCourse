#ifndef _KXPRODUCT_H_
#define _KXPRODUCT_H_

#include <iostream>

enum class ProduceID : int
{
	MouseProduce = 1,
	KeyBoardProduce = 2
};

class KxProduct {
public:
	virtual void showProduct() = 0;
};


class KxProductMouse : public KxProduct {
public:
	void showProduct() override {
		std::cout << "create Mouse Product" << std::endl;
	}
};

class KxProductKeyBoard : public KxProduct {
public:
	void showProduct() override {
		std::cout << "create keyBoard Product" << std::endl;
	}
};

class ProductFactory {
public:
	KxProduct* createProduct(ProduceID id) {
		KxProduct* productPtr = nullptr;
		if (id == ProduceID::KeyBoardProduce) {
			//KxProductKeyBoard kb;
			productPtr = new KxProductKeyBoard();
		}else if (id == ProduceID::MouseProduce) {
			//KxProductMouse ms;
			productPtr = new KxProductMouse();
		}
		return productPtr;
	}
};

#endif