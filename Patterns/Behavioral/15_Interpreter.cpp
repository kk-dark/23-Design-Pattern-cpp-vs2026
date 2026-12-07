// 15 解释器（Interpreter）——把一种小语言的语法表示成对象，并逐层求值。
// 场景：解释只有数字和加法的表达式。
// 简化语法：表达式 = 数字 | 表达式 + 表达式。
// 角色：Expression 是语法节点；Number 是终结符；Add 是非终结符。
// 核心：Add 的解释结果 = 左子表达式结果 + 右子表达式结果。
// 此例手动构造语法树，不包含从字符串生成语法树的解析器。

#include <iostream>
#include <memory>
#include <utility>

struct Expression {
    virtual ~Expression() = default;
    virtual int interpret() const = 0;
};
class Number : public Expression {
    int value_;
public:
    explicit Number(int value) : value_(value) {}
    int interpret() const override { return value_; }
};
class Add : public Expression {
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;
public:
    Add(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {}
    int interpret() const override {
        return left_->interpret() + right_->interpret(); // 递归解释整棵树。
    }
};

int main() {
    // 树形结构是 Add(Number(1), Add(Number(2), Number(3)))。
    auto expression = std::make_unique<Add>(
        std::make_unique<Number>(1),
        std::make_unique<Add>(std::make_unique<Number>(2), std::make_unique<Number>(3)));
    std::cout << "1 + (2 + 3) = " << expression->interpret() << '\n'; // 结果为 6。
}
