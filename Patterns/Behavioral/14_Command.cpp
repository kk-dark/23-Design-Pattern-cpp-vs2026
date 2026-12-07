// 14 命令（Command）——把一次操作封装成对象。
// 场景：按钮不应该知道自己控制的是灯还是其他设备。
// 角色：Light 是接收者；TurnOnCommand 是命令；Button 是调用者。
// 核心：按钮只执行 Command::execute；具体命令把请求转给接收者。
// 封装后还可扩展排队、记录、撤销；这些不是本例理解核心所必需的。

#include <iostream>

struct Light {
    void on() { std::cout << "Light on\n"; }
};
struct Command {
    virtual ~Command() = default;
    virtual void execute() = 0;
};
class TurnOnCommand : public Command {
    Light& light_;
public:
    explicit TurnOnCommand(Light& light) : light_(light) {}
    void execute() override { light_.on(); }
};
class Button {
    Command& command_; // 按钮只认识命令接口，不认识 Light。
public:
    explicit Button(Command& command) : command_(command) {}
    void click() { command_.execute(); }
};

int main() {
    Light light;
    TurnOnCommand command(light);
    Button button(command);
    button.click(); // 输出：Light on。
    // 构造顺序保证 light 比 command 长寿，command 比 button 长寿。
}
