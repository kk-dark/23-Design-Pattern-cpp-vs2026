// 17 中介者（Mediator）——让对象通过一个协调者合作，而不是彼此直接依赖。
// 场景：点击登录按钮后，界面显示欢迎文本。
// 角色：Button/Label 是同事对象；Dialog 是中介者，负责组件间的协作。
// 核心：Button 只通知中介者，不持有 Label；协作规则集中在 Dialog。
// 与外观的区别：这里组件会主动通知中介者，由中介者协调其他组件。

#include <iostream>
#include <string>

struct Mediator {
    virtual ~Mediator() = default;
    virtual void notify(const std::string& event) = 0;
};
class Button {
    Mediator& mediator_;
public:
    explicit Button(Mediator& mediator) : mediator_(mediator) {}
    void click() { mediator_.notify("login"); }
};
struct Label {
    void setText(const std::string& text) { std::cout << text << '\n'; }
};
class Dialog : public Mediator {
    Label label_;
    Button button_;
public:
    Dialog() : button_(*this) {} // 这里只保存引用，不在构造过程中发送事件。
    void clickLogin() { button_.click(); }
    void notify(const std::string& event) override {
        if (event == "login") { label_.setText("Welcome!"); }
    }
    // 内部组件引用自身，禁止复制，以免复制后还指向原 Dialog。
    Dialog(const Dialog&) = delete;
    Dialog& operator=(const Dialog&) = delete;
};

int main() {
    Dialog dialog;
    dialog.clickLogin(); // Button -> Dialog -> Label，输出 Welcome!。
}
