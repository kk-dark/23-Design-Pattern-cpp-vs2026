// 20 状态（State）——把各状态下的行为分到状态对象中。
// 场景：同样按一次开关，关灯状态会开灯，开灯状态会关灯。
// 角色：Lamp 是上下文；State 是状态接口；OnState/OffState 是具体状态。
// 核心：Lamp 将请求委托给当前状态，具体状态决定行为及下一状态。
// 与策略的区别：状态表示对象所处阶段，且通常具有状态转换关系。

#include <iostream>

class Lamp; // 提前声明，允许 State 接收 Lamp 引用。
struct State {
    virtual ~State() = default;
    virtual void press(Lamp& lamp) const = 0;
};
class Lamp {
    const State* state_; // 借用状态；本例全局只读状态覆盖灯的整个生命周期。
public:
    explicit Lamp(const State& initial) : state_(&initial) {}
    void setState(const State& state) { state_ = &state; }
    void press() { state_->press(*this); }
};
class OnState : public State {
    const State& off_;
public:
    explicit OnState(const State& off) : off_(off) {}
    void press(Lamp& lamp) const override {
        std::cout << "Turn off\n";
        lamp.setState(off_);
    }
};
class OffState : public State {
public:
    void press(Lamp& lamp) const override; // 等到 on 状态可用时再实现。
};

// 两个只读状态共享同一个转换图，没有为每次转换分配内存。
const OffState offState;
const OnState onState(offState);

void OffState::press(Lamp& lamp) const {
    std::cout << "Turn on\n";
    lamp.setState(onState);
}

int main() {
    Lamp lamp(offState);
    lamp.press(); // Turn on：关 -> 开。
    lamp.press(); // Turn off：开 -> 关。
    lamp.press(); // Turn on：关 -> 开。
}
