// 21 策略（Strategy）——把可互换的算法封装起来，运行时选择使用哪一个。
// 场景：结账时可用原价算法，也可用半价算法。
// 角色：Pricing 是策略接口；Normal/HalfPrice 是算法；Checkout 是上下文。
// 核心：Checkout 委托策略计算价格，替换策略即可替换算法。
// 与状态的区别：这里由使用者选择算法，策略之间不会主动切换。

#include <iostream>

struct Pricing {
    virtual ~Pricing() = default;
    virtual int calculate(int price) const = 0;
};
struct Normal : Pricing {
    int calculate(int price) const override { return price; }
};
struct HalfPrice : Pricing {
    int calculate(int price) const override { return price / 2; }
};
class Checkout {
    const Pricing* pricing_; // 借用策略，策略必须比使用它的 Checkout 活得更久。
public:
    explicit Checkout(const Pricing& pricing) : pricing_(&pricing) {}
    void setPricing(const Pricing& pricing) { pricing_ = &pricing; }
    int total(int price) const { return pricing_->calculate(price); }
};

int main() {
    Normal normal;
    HalfPrice discount;
    Checkout checkout(normal);
    std::cout << checkout.total(100) << '\n'; // 输出 100。
    checkout.setPricing(discount);
    std::cout << checkout.total(100) << '\n'; // 输出 50。
    // 使用整数只为简化示例；真实金额计算还应明确单位及舍入规则。
}
