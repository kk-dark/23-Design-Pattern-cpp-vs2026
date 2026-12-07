// 11 享元（Flyweight）——让大量对象共享相同且不变的数据。
// 场景：森林有很多棵树，同种树的名称相同，但位置各不相同。
// 角色：TreeType 是共享的内部状态；坐标是外部状态；工厂负责复用。
// 核心：工厂按名称返回同一个 TreeType，绘制时再传入每棵树的坐标。
// 真实项目中共享的常是纹理等大资源；此处用字符串缩小例子。

#include <iostream>
#include <map>
#include <memory>
#include <string>

class TreeType {
    std::string name_; // 内部状态：创建后不再修改，可安全地被多棵树共享。
public:
    explicit TreeType(const std::string& name) : name_(name) {}
    void draw(int x, int y) const {
        std::cout << name_ << " at (" << x << ", " << y << ")\n";
    }
};
class TreeFactory {
    std::map<std::string, std::shared_ptr<const TreeType>> types_;
public:
    std::shared_ptr<const TreeType> get(const std::string& name) {
        auto& type = types_[name];
        if (!type) { type = std::make_shared<TreeType>(name); }
        return type; // shared_ptr 让工厂和使用者共同维持共享对象的生命周期。
    }
};
struct Tree {
    int x;
    int y;
    std::shared_ptr<const TreeType> type;
    void draw() const { type->draw(x, y); }
};

int main() {
    TreeFactory factory;
    Tree first{1, 2, factory.get("Oak")};
    Tree second{3, 4, factory.get("Oak")};
    first.draw();  // Oak at (1, 2)。
    second.draw(); // Oak at (3, 4)。
    std::cout << "Shared type: " << std::boolalpha << (first.type == second.type) << '\n';
    // 输出 true：两棵树位置不同，但共享同一个 TreeType。
}
