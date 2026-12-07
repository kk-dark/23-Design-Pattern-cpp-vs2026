// 18 备忘录（Memento）——保存对象状态，以后恢复，同时不暴露内部细节。
// 场景：编辑文本前保存一次快照，修改后可撤销。
// 角色：Editor 是原发器；Snapshot 是备忘录；main 是保存快照的管理者。
// 核心：只有 Editor 能读写 Snapshot 的内部状态，管理者只负责保存和交回。

#include <iostream>
#include <string>

class Editor {
    std::string text_;
public:
    class Snapshot {
        friend class Editor; // 授权 Editor 读取快照，外部仍不能访问 text_。
        std::string text_;
        explicit Snapshot(const std::string& text) : text_(text) {}
    public:
        Snapshot(const Snapshot&) = default;
        Snapshot& operator=(const Snapshot&) = default;
    };

    void write(const std::string& text) { text_ = text; }
    Snapshot save() const { return Snapshot(text_); } // 保存一份独立的值拷贝。
    void restore(const Snapshot& snapshot) { text_ = snapshot.text_; }
    void show() const { std::cout << text_ << '\n'; }
};

int main() {
    Editor editor;
    editor.write("Version 1");
    auto backup = editor.save(); // main 能保存快照，但不能读取其私有内容。
    editor.write("Version 2");
    editor.show(); // Version 2。
    editor.restore(backup);
    editor.show(); // Version 1。
}
