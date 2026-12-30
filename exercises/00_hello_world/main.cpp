#include "../exercise.h"

// READ: std streams <https://zh.cppreference.com/w/cpp/io/c/std_streams>
// READ: 流修饰符 <https://zh.cppreference.com/w/cpp/io/manip>
// READ: format in cxx20 <https://zh.cppreference.com/w/cpp/utility/format/format>

int main(int argc, char **argv) {
    // TODO: 在控制台输出 "Hello, InfiniTensor!" 并换行
    float pi = -3.14159265358979323846;
    std::cout << "Pi is " << pi << std::endl;
    std::cout << (int)'w' << std::endl;
    std::cout << "Hello, InfiniTensor!" << std::endl;
    std::cerr << "Hello, InfiniTensor!" << std::endl;
    std::clog << "Hello, InfiniTensor!" << std::endl;
    return 0;
}
