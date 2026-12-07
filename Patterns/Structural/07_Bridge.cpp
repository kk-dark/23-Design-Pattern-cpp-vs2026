// 07 桥接（Bridge）——把两个独立变化的维度分开，再用组合连接。
// 场景：遥控器有普通/高级两种，设备有电视/收音机两种。
// 角色：Remote 是抽象侧；Device 是实现侧；Remote 持有 Device 引用。
// 核心：遥控器种类与设备种类独立扩展，不必为每一种组合创建子类。
// 与适配器的区别：桥接从设计阶段分离维度，适配器用来兼容已有接口。

#include <iostream>

struct Device {
    virtual ~Device() = default;
    virtual void on() = 0;
    virtual void setVolume(int volume) = 0;
};
struct TV : Device {
    void on() override { std::cout << "TV on\n"; }
    void setVolume(int volume) override { std::cout << "TV volume: " << volume << '\n'; }
};
struct Radio : Device {
    void on() override { std::cout << "Radio on\n"; }
    void setVolume(int volume) override { std::cout << "Radio volume: " << volume << '\n'; }
};
class Remote {
protected:
    Device& device_; // 桥梁：设备由外部拥有，必须比遥控器活得更久。
public:
    explicit Remote(Device& device) : device_(device) {}
    virtual ~Remote() = default;
    void turnOn() { device_.on(); }
};
class AdvancedRemote : public Remote {
public:
    explicit AdvancedRemote(Device& device) : Remote(device) {}
    void mute() { device_.setVolume(0); } // 新功能对所有 Device 都适用。
};

int main() {
    TV tv;
    Radio radio;
    Remote basic(tv);
    AdvancedRemote advanced(radio);
    basic.turnOn();    // TV on。
    advanced.turnOn(); // Radio on。
    advanced.mute();   // Radio volume: 0。
}
