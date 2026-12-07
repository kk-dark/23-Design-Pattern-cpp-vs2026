// 22 模板方法（Template Method）——父类固定算法骨架，子类实现可变步骤。
// 场景：泡茶和冲咖啡都要烧水、冲泡、倒杯，但冲泡动作不同。
// 角色：Drink 是抽象类；make 是模板方法；Tea/Coffee 实现具体步骤。
// 核心：make 固定步骤顺序，并调用可重写的 brew。
// “模板方法”是一种设计模式，与 C++ 的 template 关键字没有必然关系。

#include <iostream>

class Drink {
public:
    virtual ~Drink() = default;
    void make() const { // 不设为 virtual：由父类集中定义流程。
        boilWater();
        brew();         // 变化点交给子类。
        pour();
    }
protected:
    virtual void brew() const = 0;
private:
    void boilWater() const { std::cout << "Boil water\n"; }
    void pour() const { std::cout << "Pour into cup\n"; }
};
class Tea : public Drink {
protected:
    void brew() const override { std::cout << "Brew tea\n"; }
};
class Coffee : public Drink {
protected:
    void brew() const override { std::cout << "Brew coffee\n"; }
};

int main() {
    Tea tea;
    Coffee coffee;
    tea.make();    // Boil water / Brew tea / Pour into cup。
    coffee.make(); // Boil water / Brew coffee / Pour into cup。
    // 模板方法靠继承改变步骤；策略通常靠组合替换整个算法。
}
