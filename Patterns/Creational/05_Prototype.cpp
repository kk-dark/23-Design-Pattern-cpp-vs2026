// 05 原型（Prototype）——通过复制已有对象创建新对象。
// 场景：已经设置好一个圆，希望复制后只修改半径。
// 角色：Shape 声明 clone；Circle 实现自身复制；使用者只依赖 Shape。
// 核心：通过虚函数 clone 复制真实的派生类型，避免对象切片。
// 本例只有值成员，默认复制即可；拥有指针资源时需明确是否做深拷贝。

#include <iostream>
#include <memory>

struct Shape {
    virtual ~Shape() = default;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual void resize(int size) = 0;
    virtual void draw() const = 0;
};
class Circle : public Shape {
    int radius_;
public:
    explicit Circle(int radius) : radius_(radius) {}
    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Circle>(*this); // 复制当前 Circle 的内容。
    }
    void resize(int size) override { radius_ = size; }
    void draw() const override { std::cout << "Radius: " << radius_ << '\n'; }
};

int main() {
    Circle original(10);
    const Shape& prototype = original;
    auto copy = prototype.clone(); // 不需要知道 prototype 实际是 Circle。
    copy->resize(20);
    original.draw(); // 输出：Radius: 10，原对象不受影响。
    copy->draw();    // 输出：Radius: 20。
}
