#include "../exercise.h"
#include <string>

// READ: 字符串 <https://zh.cppreference.com/w/cpp/string/basic_string>
// decltype 是 C++11 引入的类型推导说明符，它的核心作用是在编译期推导并获取一个表达式的“声明类型”，这个类型可以被直接用于声明变量、作为模板参数或进行类型检查。
// "Hello"s 使用了 std::string_literals 命名空间中的 operator""s 字面量后缀，因此表达式结果为std::string类型，而不是 const char* 类型。
// C++ 标准规定，普通字符串字面量的类型是 const char*

int main(int argc, char **argv) {
    // READ: 字符串字面量 <https://zh.cppreference.com/w/cpp/string/basic_string/operator%22%22s>
    using namespace std::string_literals;
    auto hello = "Hello"s;
    auto world = "world";
    // READ: `decltype` 表达式 <https://zh.cppreference.com/w/cpp/language/decltype>
    // READ: `std::is_same_v` 元编程判别 <https://zh.cppreference.com/w/cpp/types/is_same>
    ASSERT((std::is_same_v<decltype(hello), std::string>), "Fill in the missing type.");
    ASSERT((std::is_same_v<decltype(world), const char*>), "Fill in the missing type.");
    // TODO: 将 `?` 替换为正确的字符串
    ASSERT(hello + ", " + world + '!' == "Hello, world!", "Fill in the missing string.");
    return 0;
}
