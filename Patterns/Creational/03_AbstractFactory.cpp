// 03 抽象工厂（Abstract Factory）——创建一整套相互匹配的产品。
// 场景：浅色主题和深色主题都有按钮、复选框，不能混搭。
// 角色：ThemeFactory 是抽象工厂；两个主题工厂生产各自的一组产品。
// 核心：使用者只接收一个工厂，按钮与复选框自然来自同一个产品族。
// 工厂方法关注一个创建点；抽象工厂关注多种产品之间的配套关系。

#include <iostream>
#include <memory>

struct Button {
    virtual ~Button() = default;
    virtual void draw() const = 0;
};
struct Checkbox {
    virtual ~Checkbox() = default;
    virtual void draw() const = 0;
};
struct LightButton : Button {
    void draw() const override { std::cout << "Light button\n"; }
};
struct DarkButton : Button {
    void draw() const override { std::cout << "Dark button\n"; }
};
struct LightCheckbox : Checkbox {
    void draw() const override { std::cout << "Light checkbox\n"; }
};
struct DarkCheckbox : Checkbox {
    void draw() const override { std::cout << "Dark checkbox\n"; }
};
struct ThemeFactory {
    virtual ~ThemeFactory() = default;
    virtual std::unique_ptr<Button> createButton() const = 0;
    virtual std::unique_ptr<Checkbox> createCheckbox() const = 0;
};
struct LightFactory : ThemeFactory {
    std::unique_ptr<Button> createButton() const override { return std::make_unique<LightButton>(); }
    std::unique_ptr<Checkbox> createCheckbox() const override { return std::make_unique<LightCheckbox>(); }
};
struct DarkFactory : ThemeFactory {
    std::unique_ptr<Button> createButton() const override { return std::make_unique<DarkButton>(); }
    std::unique_ptr<Checkbox> createCheckbox() const override { return std::make_unique<DarkCheckbox>(); }
};

void drawScreen(const ThemeFactory& factory) {
    auto button = factory.createButton();
    auto checkbox = factory.createCheckbox();
    button->draw(); // 此处完全不需要知道当前是哪一种主题。
    checkbox->draw();
}

int main() {
    LightFactory light;
    DarkFactory dark;
    drawScreen(light); // 输出：Light button / Light checkbox。
    drawScreen(dark);  // 输出：Dark button / Dark checkbox。
}
