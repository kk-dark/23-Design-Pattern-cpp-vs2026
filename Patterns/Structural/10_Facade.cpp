// 10 外观（Facade）——为一组复杂子系统提供简单入口。
// 场景：看电影要先开投影，再开音响，最后播放影片。
// 角色：三个设备是子系统；HomeTheater 是外观；main 是使用者。
// 核心：把常见操作流程封装起来，让使用者只调用 watchMovie。
// 外观不禁止直接使用子系统，只是提供更方便的入口。

#include <iostream>

struct Projector {
    void on() const { std::cout << "Projector on\n"; }
};
struct Speaker {
    void on() const { std::cout << "Speaker on\n"; }
};
struct MoviePlayer {
    void play() const { std::cout << "Movie playing\n"; }
};
class HomeTheater {
    Projector projector_;
    Speaker speaker_;
    MoviePlayer player_;
public:
    void watchMovie() const {
        projector_.on();
        speaker_.on();
        player_.play();
    }
};

int main() {
    HomeTheater theater;
    theater.watchMovie();
    // 依次输出：Projector on / Speaker on / Movie playing。
}
