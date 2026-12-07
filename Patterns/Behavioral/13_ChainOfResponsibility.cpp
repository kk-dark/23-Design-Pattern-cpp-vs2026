// 13 责任链（Chain of Responsibility）——请求沿链传递，直到有人处理。
// 场景：报销金额小的由组长批准，大的交经理，超出权限则拒绝。
// 角色：Approver 同时定义处理接口和后继连接；LimitApprover 按额度处理。
// 核心：自己能处理就结束，否则转交 next；发送者只需要知道链头。

#include <iostream>
#include <string>

class Approver {
    Approver* next_ = nullptr; // 借用后继，不负责销毁；链应无环。
public:
    virtual ~Approver() = default;
    void setNext(Approver& next) { next_ = &next; }
    virtual void approve(int amount) const {
        if (next_) { next_->approve(amount); }
        else { std::cout << "Rejected: " << amount << '\n'; }
    }
};
class LimitApprover : public Approver {
    std::string name_;
    int limit_;
public:
    LimitApprover(const std::string& name, int limit) : name_(name), limit_(limit) {}
    void approve(int amount) const override {
        if (amount <= limit_) {
            std::cout << name_ << " approved: " << amount << '\n';
        } else {
            Approver::approve(amount); // 调用基类，把请求交给下一个处理者。
        }
    }
};

int main() {
    LimitApprover leader("Leader", 100);
    LimitApprover manager("Manager", 1000);
    leader.setNext(manager); // 两个对象均在 main 内存活，引用不会悬空。
    leader.approve(50);   // Leader approved: 50。
    leader.approve(500);  // Manager approved: 500。
    leader.approve(2000); // Rejected: 2000。
}
