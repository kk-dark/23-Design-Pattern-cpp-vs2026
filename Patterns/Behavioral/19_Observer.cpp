// 19 观察者（Observer）——一个对象变化时，通知所有订阅者。
// 场景：气象站温度变化，手机和电脑都要更新显示。
// 角色：WeatherStation 是被观察者；Observer 是观察者接口；Display 接收通知。
// 核心：被观察者维护订阅列表，变化后遍历调用 update，而不依赖具体显示器。
// 本例为同步通知；约定回调期间不修改订阅列表，订阅者销毁前必须取消订阅。

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Observer {
    virtual ~Observer() = default;
    virtual void update(int temperature) = 0;
};
class WeatherStation {
    std::vector<Observer*> observers_; // 仅借用，不拥有观察者。
public:
    void subscribe(Observer& observer) {
        if (std::find(observers_.begin(), observers_.end(), &observer) == observers_.end()) {
            observers_.push_back(&observer);
        }
    }
    void unsubscribe(Observer& observer) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), &observer), observers_.end());
    }
    void setTemperature(int temperature) {
        for (Observer* observer : observers_) { observer->update(temperature); }
    }
};
class Display : public Observer {
    std::string name_;
public:
    explicit Display(const std::string& name) : name_(name) {}
    void update(int temperature) override { std::cout << name_ << ": " << temperature << '\n'; }
};

int main() {
    WeatherStation station;
    Display phone("Phone");
    Display computer("Computer");
    station.subscribe(phone);
    station.subscribe(computer);
    station.setTemperature(25); // Phone: 25 / Computer: 25。
    station.unsubscribe(computer);
    station.setTemperature(26); // 只有 Phone: 26。
    station.unsubscribe(phone); // 在观察者销毁前解除借用关系。
}
