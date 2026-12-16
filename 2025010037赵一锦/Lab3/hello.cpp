#include <iostream>

bool getDoubled(int value, int& result) {
    result = value * 2;
    return true;
}

int main() {
    bool isStudent = true;
    int input = 37;
    int output = 0;

    std::cout << "姓名: 赵一锦" << std::endl;
    std::cout << "学号: 2025010037" << std::endl;
    std::cout << "是否为学生: " << isStudent << std::endl;
    if (getDoubled(input, output)) {
        std::cout << input << " 的两倍是 " << output << std::endl;
    }
    return 0;
}
