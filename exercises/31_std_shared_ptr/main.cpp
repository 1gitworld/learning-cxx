#include "../exercise.h"
#include <memory>

// READ: `std::shared_ptr` <https://zh.cppreference.com/w/cpp/memory/shared_ptr>
// READ: `std::weak_ptr` <https://zh.cppreference.com/w/cpp/memory/weak_ptr>

// TODO: 将下列 `?` 替换为正确的值
int main(int argc, char **argv) {
    auto shared = std::make_shared<int>(10);
    std::shared_ptr<int> ptrs[]{shared, shared, shared};

    std::weak_ptr<int> observer = shared;
    // shared 和 ptrs[0]、ptrs[1]、ptrs[2] 共同拥有对象，共 4 个 shared_ptr。
    ASSERT(observer.use_count() == 4, "");

    ptrs[0].reset();
    // ptrs[0].reset()：释放 ptrs[0] 的所有权，计数从 4 降为 3。
    ASSERT(observer.use_count() == 3, "");

    ptrs[1] = nullptr;
    // ptrs[1] = nullptr;：ptrs[1] 不再拥有对象，计数从 3 降为 2。
    ASSERT(observer.use_count() == 2, "");

    ptrs[2] = std::make_shared<int>(*shared);
    // ptrs[2] = std::make_shared<int>(*shared);：ptrs[2] 现在指向一个新的对象，原来的对象计数从 2 降为 1。
    // 只是值相同，但是地址不一致。
    ASSERT(observer.use_count() == 1, "");

    ptrs[0] = shared;
    ptrs[1] = shared;
    ptrs[2] = std::move(shared);
    // 所有权从 shared 转移到 ptrs[2]
    ASSERT(observer.use_count() == 3, "");

    std::ignore = std::move(ptrs[0]); // -1
    ptrs[1] = std::move(ptrs[1]); // 不变
    ptrs[1] = std::move(ptrs[2]); // 不变
    // ptrs[1] 拥有两份所有权
    ASSERT(observer.use_count() == 2, "");

    shared = observer.lock();
    // 对象仍存活（ptrs[1] 持有），lock() 成功，返回一个 shared_ptr 并增加强引用计数
    ASSERT(observer.use_count() == 3, "");

    shared = nullptr;
    for (auto &ptr : ptrs) ptr = nullptr;
    ASSERT(observer.use_count() == 0, "");

    shared = observer.lock();
    // 对象已销毁，lock() 返回空 shared_ptr，强引用计数仍为 0
    ASSERT(observer.use_count() == 0, "");

    return 0;
}
