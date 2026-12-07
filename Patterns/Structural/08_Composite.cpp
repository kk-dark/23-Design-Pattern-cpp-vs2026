// 08 组合（Composite）——用同一接口处理单个对象和对象集合。
// 场景：文件有大小，文件夹也有大小（所有子项大小之和）。
// 角色：Node 是共同接口；File 是叶子；Folder 是可包含子节点的组合。
// 核心：Folder 内部保存 Node，因此子节点既可以是文件，也可以是文件夹。

#include <iostream>
#include <memory>
#include <utility>
#include <vector>

struct Node {
    virtual ~Node() = default;
    virtual int size() const = 0;
};
class File : public Node {
    int bytes_;
public:
    explicit File(int bytes) : bytes_(bytes) {}
    int size() const override { return bytes_; }
};
class Folder : public Node {
    std::vector<std::unique_ptr<Node>> children_; // 文件夹独占拥有子节点。
public:
    void add(std::unique_ptr<Node> child) {
        children_.push_back(std::move(child)); // 转移所有权，不复制节点。
    }
    int size() const override {
        int total = 0;
        for (const auto& child : children_) {
            total += child->size(); // 多态调用；子文件夹会继续递归。
        }
        return total;
    }
};

int main() {
    auto subfolder = std::make_unique<Folder>();
    subfolder->add(std::make_unique<File>(20));
    Folder root;
    root.add(std::make_unique<File>(10));
    root.add(std::move(subfolder));
    const Node& node = root;
    std::cout << "Total: " << node.size() << '\n'; // 输出：Total: 30。
}
