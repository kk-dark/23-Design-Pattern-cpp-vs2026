// 01 单例模式（Singleton）——让一个类只有一个实例，并提供访问入口。
// 场景：程序各处需要使用同一份设置。
// 角色：Settings 既管理唯一实例，又保存设置；main 是使用者。
// 核心：构造函数私有 + 禁止复制 + 函数内 static 实例。
// 注意：C++11 起局部 static 的初始化是线程安全的，成员读写并不自动线程安全。
// 不要为了“访问方便”到处使用单例：隐式共享状态会增加测试难度。

#include <iostream>

class Settings {
public:
    static Settings& instance() {
        static Settings settings; // 第一次调用时创建，此后返回同一个对象。
        return settings;
    }

    Settings(const Settings&) = delete;            // 不允许复制出第二份。
    Settings& operator=(const Settings&) = delete;

    int volume = 50;

private:
    Settings() = default; // 外部不能直接 Settings s;。
};

int main() {
    Settings& first = Settings::instance();
    Settings& second = Settings::instance();
    first.volume = 80;
    std::cout << "Same instance: " << std::boolalpha << (&first == &second) << '\n';
    std::cout << "Volume: " << second.volume << '\n';
    // 输出：Same instance: true / Volume: 80。
}
