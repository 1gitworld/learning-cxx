#include "../exercise.h"
#include <cstring>
#include <memory>
#include <string>
#include <vector>

// READ: `std::unique_ptr` <https://zh.cppreference.com/w/cpp/memory/unique_ptr>

std::vector<std::string> RECORDS;

class Resource {
    std::string _records;

public:
    void record(char record) {
        _records.push_back(record);
    }

    ~Resource() {
        RECORDS.push_back(_records);
    }
};

using Unique = std::unique_ptr<Resource>;
Unique reset(Unique ptr) {
    if (ptr) ptr->record('r');
    return std::make_unique<Resource>();
}
Unique drop(Unique ptr) {
    if (ptr) ptr->record('d');
    return nullptr;
}
Unique forward(Unique ptr) {
    if (ptr) ptr->record('f');
    return ptr;
}

int main(int argc, char **argv) {
    std::vector<std::string> problems[3];

    // reset(nullptr) 使用std::make_unique<Resource>()先创建一个Resource对象，然后返回一个Unique指针，指向这个新创建的Resource对象。
    // forward(ptr) 将ptr指针传递给forward函数，forward函数会记录一个字符'f'，然后返回ptr指针本身。
    // drop(ptr) 将ptr指针传递给drop函数，drop函数会记录一个字符'd'，然后返回一个空指针(nullptr)，表示释放了Resource对象的所有权。
    // 'fd'
    drop(forward(reset(nullptr)));
    problems[0] = std::move(RECORDS);

    // 第一个reset(nullptr) 创建一个新的Resource对象，并返回一个Unique指针指向它。
    // 第二个reset(...) 创建另一个新的Resource对象，并返回一个Unique指针指向它，同时释放第一个Resource对象的所有权。
    // 外层 drop 的参数 R2 先析构，内层 reset 的参数 R1 后析构
    // 先 push "d"，再 push "ffr"
    forward(drop(reset(forward(forward(reset(nullptr))))));
    problems[1] = std::move(RECORDS);

    // 'fdffrdrd'
    drop(drop(reset(drop(reset(reset(nullptr))))));
    problems[2] = std::move(RECORDS);

    // ---- 不要修改以上代码 ----
    for (std::size_t j = 0; j < problems[1].size(); ++j) {
        std::cout << problems[1][j] << '\n';
    }
    

    std::vector<const char *> answers[]{
        {"fd"},
        // TODO: 分析 problems[1] 中资源的生命周期，将记录填入 `std::vector`
        // NOTICE: 此题结果依赖对象析构逻辑，平台相关，提交时以 CI 实际运行平台为准
        {"d", "ffr"},
        {"d", "d", "r"},
    };

    // ---- 不要修改以下代码 ----

    for (auto i = 0; i < 3; ++i) {
        ASSERT(problems[i].size() == answers[i].size(), "wrong size");
        for (auto j = 0; j < problems[i].size(); ++j) {
            ASSERT(std::strcmp(problems[i][j].c_str(), answers[i][j]) == 0, "wrong location");
        }
    }

    return 0;
}
