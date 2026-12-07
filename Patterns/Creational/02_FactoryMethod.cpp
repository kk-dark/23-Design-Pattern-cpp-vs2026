// 02 工厂方法（Factory Method）——父类定义创建接口，子类决定创建哪种产品。
// 场景：运输流程相同，但陆运需要卡车，海运需要轮船。
// 角色：Transport 是产品；Truck/Ship 是具体产品；Logistics 是创建者。
// 核心：planDelivery 调用可被子类重写的 createTransport。
// 与简单工厂的区别：这里靠子类重写创建行为，而非一个 switch 集中判断类型。

#include <iostream>
#include <memory>

struct Transport {
    virtual ~Transport() = default; // 通过基类指针销毁时，正确调用子类析构。
    virtual void deliver() const = 0;
};
struct Truck : Transport {
    void deliver() const override { std::cout << "Deliver by truck\n"; }
};
struct Ship : Transport {
    void deliver() const override { std::cout << "Deliver by ship\n"; }
};

class Logistics {
public:
    virtual ~Logistics() = default;
    void planDelivery() const {
        auto transport = createTransport(); // 父类流程不依赖具体产品类型。
        transport->deliver();
    }
protected:
    virtual std::unique_ptr<Transport> createTransport() const = 0;
};
struct RoadLogistics : Logistics {
    std::unique_ptr<Transport> createTransport() const override {
        return std::make_unique<Truck>();
    }
};
struct SeaLogistics : Logistics {
    std::unique_ptr<Transport> createTransport() const override {
        return std::make_unique<Ship>();
    }
};

int main() {
    RoadLogistics road;
    SeaLogistics sea;
    road.planDelivery(); // 输出：Deliver by truck。
    sea.planDelivery();  // 输出：Deliver by ship。
    // unique_ptr 表示独占所有权，离开作用域自动释放产品，不需要手动 delete。
}
