// 09 装饰器（Decorator）——保持接口不变，用逐层包装动态增加功能。
// 场景：普通咖啡可以加牛奶，也可以加糖，还可以同时添加。
// 角色：Coffee 是接口；PlainCoffee 是原对象；Milk/Sugar 是装饰器。
// 核心：装饰器既“是一个 Coffee”，又“拥有一个 Coffee”，因此可以叠加。

#include <iostream>
#include <memory>
#include <utility>

struct Coffee {
    virtual ~Coffee() = default;
    virtual int cost() const = 0;
};
struct PlainCoffee : Coffee {
    int cost() const override { return 10; }
};
class CoffeeDecorator : public Coffee {
protected:
    std::unique_ptr<Coffee> inner_;
public:
    explicit CoffeeDecorator(std::unique_ptr<Coffee> inner) : inner_(std::move(inner)) {}
};
class Milk : public CoffeeDecorator {
public:
    explicit Milk(std::unique_ptr<Coffee> inner) : CoffeeDecorator(std::move(inner)) {}
    int cost() const override { return inner_->cost() + 3; }
};
class Sugar : public CoffeeDecorator {
public:
    explicit Sugar(std::unique_ptr<Coffee> inner) : CoffeeDecorator(std::move(inner)) {}
    int cost() const override { return inner_->cost() + 2; }
};

int main() {
    std::unique_ptr<Coffee> coffee = std::make_unique<PlainCoffee>();
    coffee = std::make_unique<Milk>(std::move(coffee));  // 把原咖啡包在牛奶层里。
    coffee = std::make_unique<Sugar>(std::move(coffee)); // 再包一层糖。
    std::cout << "Cost: " << coffee->cost() << '\n'; // 输出：Cost: 15。
    // 调用顺序：Sugar -> Milk -> PlainCoffee，再逐层加价返回。
}
