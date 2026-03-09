#ifndef THREADPOOL_H 
#define THREADPOOL_H
#include<vector>
#include<queue>
#include<memory>
#include<atomic>
#include<mutex>
#include<functional>
#include<thread>
#include<iostream>
//线程池模式
enum class PoolMode
{
	Fixed,
	Cached
};

//任务类型
class Task {
private:

public:
	virtual void run() = 0;

};

//线程类型
class Thread {
private:

	std::function<void()> func_;//线程函数
public :
	void start();
	Thread(std::function<void()>);
	~Thread();
};


/*
example:
ThreadPool pool;
pool.start(4);
class MyTask : public Task {

public:
	void run (){
	任务代码

	}

};

pool.submit(std::make_shared<MyTask>());


*/

//线程池类型
class ThreadPool {
private:
	std::vector<std::unique_ptr<Thread>> threads_;//线程列表
	size_t initThreadNum_;//初始线程数量
	size_t maxThreadNum_;//最大线程数量 cached模式下有效

	size_t maxTaskNum_;//最大任务数量
	std::atomic_uint taskNum_;//当前任务数量
	std::queue<std::shared_ptr<Task>> taskQueue_;//任务队列 
	std::mutex taskQueueMutex_;//任务队列互斥锁

	std::condition_variable notEmpty_;//任务队列非空条件变量
	std::condition_variable notFull_;//任务队列非满条件变量
	PoolMode mode_;//线程池模式

	void threadFunc(); //线程函数
public:
	ThreadPool(size_t initThreadNum = 4, size_t maxThreadNum = 8, size_t maxTaskNum = 4, PoolMode mode = PoolMode::Fixed);
	ThreadPool(const ThreadPool&) = delete;
	ThreadPool& operator=(const ThreadPool&) = delete;
	~ThreadPool();

	
	void setMaxThreadNum(size_t maxThreadNum);
	//开始工作
	void start(size_t InitThreadNum);
	//设置线程池模式
	void setMode(PoolMode mode);
	//提交任务
	bool submit(std::shared_ptr<Task> task);


};


#endif
