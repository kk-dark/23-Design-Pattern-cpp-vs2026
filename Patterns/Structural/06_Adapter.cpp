// 06 适配器（Adapter）——把已有接口转换成使用者期望的接口。
// 场景：播放器需要 play()，旧设备却只提供 playFile()。
// 角色：Player 是目标接口；OldPlayer 是已有类；PlayerAdapter 做转换。
// 核心：适配器实现新接口，内部委托给旧对象；无需修改旧设备代码。

#include <iostream>
#include <string>

class OldPlayer {
public:
    void playFile(const std::string& filename) const {
        std::cout << "Old player: " << filename << '\n';
    }
};
struct Player {
    virtual ~Player() = default;
    virtual void play(const std::string& filename) const = 0;
};
class PlayerAdapter : public Player {
    const OldPlayer& old_; // 借用旧对象：旧对象必须比适配器活得更久。
public:
    explicit PlayerAdapter(const OldPlayer& old) : old_(old) {}
    void play(const std::string& filename) const override {
        old_.playFile(filename); // 真正的接口转换发生在这里。
    }
};

int main() {
    OldPlayer old;
    PlayerAdapter adapter(old);
    const Player& player = adapter;
    player.play("song.mp3"); // 输出：Old player: song.mp3。
}
