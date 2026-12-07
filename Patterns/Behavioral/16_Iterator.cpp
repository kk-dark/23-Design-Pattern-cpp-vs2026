// 16 迭代器（Iterator）——在不暴露容器内部表示的前提下逐个访问元素。
// 场景：书架内部使用 vector，但使用者只想按顺序取书名。
// 角色：Bookshelf 是聚合对象；Iterator 保存遍历位置；main 消费元素。
// 核心：数据保存在容器中，遍历进度保存在独立的迭代器中。
// 这里手写迭代器用于教学；实际 C++ 项目通常直接使用标准库迭代器。

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class Bookshelf {
    std::vector<std::string> books_{"C++", "Design Patterns"};
public:
    class Iterator {
        const Bookshelf& shelf_;
        std::size_t position_ = 0; // 每个迭代器都有自己的游标。
    public:
        explicit Iterator(const Bookshelf& shelf) : shelf_(shelf) {}
        bool hasNext() const { return position_ < shelf_.books_.size(); }
        const std::string& next() {
            const auto& book = shelf_.books_.at(position_); // 越界时抛异常。
            ++position_;
            return book;
        }
    };
    Iterator iterator() const { return Iterator(*this); }
};

int main() {
    Bookshelf shelf; // 必须比借用它的迭代器活得更久。
    auto iterator = shelf.iterator();
    while (iterator.hasNext()) {
        std::cout << iterator.next() << '\n'; // 依次输出 C++、Design Patterns。
    }
    auto another = shelf.iterator();
    std::cout << "Again: " << another.next() << '\n'; // 独立游标，从 C++ 开始。
}
