// 23 访问者（Visitor）——把针对一组不同元素的操作集中到另一个对象中。
// 场景：购物车有书和水果，希望统一打印两类商品的价格。
// 角色：Item 是元素接口；Book/Fruit 是具体元素；Visitor 定义各种访问操作。
// 核心：item.accept(visitor) -> visitor.visit(具体元素)，完成两次分派。
// 好处：增加新操作时可新增访问者；代价：增加元素种类要修改所有访问者。

#include <iostream>

class Book;
class Fruit;
struct Visitor {
    virtual ~Visitor() = default;
    virtual void visit(const Book& book) = 0;
    virtual void visit(const Fruit& fruit) = 0;
};
struct Item {
    virtual ~Item() = default;
    virtual void accept(Visitor& visitor) const = 0;
};
class Book : public Item {
public:
    int price = 30;
    void accept(Visitor& visitor) const override {
        visitor.visit(*this); // 此处 *this 的静态类型是 Book，选择 Book 重载。
    }
};
class Fruit : public Item {
public:
    int weight = 2;
    int pricePerKg = 5;
    void accept(Visitor& visitor) const override {
        visitor.visit(*this); // 此处选择 Fruit 重载。
    }
};
struct PricePrinter : Visitor {
    void visit(const Book& book) override { std::cout << "Book: " << book.price << '\n'; }
    void visit(const Fruit& fruit) override {
        std::cout << "Fruit: " << fruit.weight * fruit.pricePerKg << '\n';
    }
};

int main() {
    Book book;
    Fruit fruit;
    const Item* cart[] = {&book, &fruit}; // 借用商品，不负责销毁。
    PricePrinter printer;
    for (const Item* item : cart) {
        item->accept(printer); // 先按元素类型分派，再按访问者类型分派。
    }
    // 输出：Book: 30 / Fruit: 10。
}
