// 04 建造者（Builder）——把复杂对象的构造拆成若干步骤。
// 场景：同样是做套餐，可以按不同步骤组合出不同结果。
// 角色：Meal 是产品；MealBuilder 负责组装；Director 保存常用组装流程。
// 核心：组装过程与最终产品分离，调用者不必一次传入大量构造参数。
// 为突出核心，这里只有一个具体建造者；需要多种表示时可再抽出建造者接口。

#include <iostream>
#include <string>

struct Meal {
    std::string food;
    std::string drink;
    void show() const { std::cout << food << " + " << drink << '\n'; }
};

class MealBuilder {
    Meal meal_;
public:
    void reset() { meal_ = Meal{}; } // 重用建造者前清空上一次的产品。
    void addFood(const std::string& food) { meal_.food = food; }
    void addDrink(const std::string& drink) { meal_.drink = drink; }
    Meal build() const { return meal_; } // 按值返回独立产品。
};

struct Director {
    static Meal makeBreakfast(MealBuilder& builder) {
        builder.reset();
        builder.addFood("Bread");
        builder.addDrink("Milk");
        return builder.build();
    }
};

int main() {
    MealBuilder builder;
    Meal breakfast = Director::makeBreakfast(builder); // 复用固定流程。
    breakfast.show(); // 输出：Bread + Milk。

    builder.reset(); // 也可以不经过 Director，自己决定组装步骤。
    builder.addFood("Rice");
    builder.addDrink("Tea");
    builder.build().show(); // 输出：Rice + Tea。
}
