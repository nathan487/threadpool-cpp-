#include "threadpool.h"
#include <iostream>
#include <chrono>
#include <Windows.h>

class MyTask : public Task {

public:
	void run() {
		std::cout << std::this_thread::get_id() << " is running" << '\n';
		std::this_thread::sleep_for(std::chrono::seconds(5));
		std::cout << std::this_thread::get_id() << "end." << '\n';
	}

};

int main() {
	// 设置控制台输出编码为 UTF-8
	SetConsoleOutputCP(CP_UTF8);

	// 创建线程池
	ThreadPool pool;
	pool.start(4);
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	pool.submit(std::make_shared<MyTask>());
	getchar();
    return 0;
}
