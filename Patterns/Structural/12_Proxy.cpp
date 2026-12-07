// 12 代理（Proxy）——用替身控制对真实对象的访问。
// 场景：图片加载昂贵，希望第一次显示时才真正加载。
// 角色：Image 是共同接口；RealImage 是真实对象；ImageProxy 是代理。
// 核心：使用者调用相同接口，代理在转发前决定是否创建真实对象。
// 此处是虚拟代理（延迟加载）；代理也常用于权限检查、远程访问等。

#include <iostream>
#include <memory>
#include <string>

struct Image {
    virtual ~Image() = default;
    virtual void display() = 0;
};
class RealImage : public Image {
    std::string filename_;
public:
    explicit RealImage(const std::string& filename) : filename_(filename) {
        std::cout << "Loading " << filename_ << '\n'; // 用输出模拟昂贵操作。
    }
    void display() override { std::cout << "Display " << filename_ << '\n'; }
};
class ImageProxy : public Image {
    std::string filename_;
    std::unique_ptr<RealImage> real_; // 起初为空，暂时不加载。
public:
    explicit ImageProxy(const std::string& filename) : filename_(filename) {}
    void display() override {
        if (!real_) { real_ = std::make_unique<RealImage>(filename_); }
        real_->display();
    }
};

int main() {
    ImageProxy proxy("photo.png"); // 此时不会输出 Loading。
    Image& image = proxy;
    image.display(); // Loading photo.png / Display photo.png。
    image.display(); // 仅输出 Display photo.png，真实对象被复用。
}
