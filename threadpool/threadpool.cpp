#include "threadpool.h"

//线程池方法实现
ThreadPool::ThreadPool(size_t initThreadNum , size_t maxThreadNum, size_t maxTaskNum , PoolMode mode )
	:initThreadNum_(initThreadNum), maxThreadNum_(maxThreadNum), maxTaskNum_(maxTaskNum), mode_(mode) ,taskNum_(0){

}

ThreadPool::~ThreadPool() {

}

void ThreadPool::setMode(PoolMode mode) {
	this->mode_ = mode;

}

void ThreadPool::start(size_t initThreadNum) {
	this->initThreadNum_ = initThreadNum;

	for (int i = 0; i < initThreadNum_; ++i) {
		threads_.emplace_back(new Thread(std::bind(&ThreadPool::threadFunc,this)));
	}

	for (int i = 0; i < initThreadNum_; ++i) {
		threads_[i]->start();
	}
}

bool ThreadPool::submit(std::shared_ptr<Task> task) {


	//获取锁
	std::unique_lock<std::mutex> lock(taskQueueMutex_);

	//线程通信，等待任务队列有空余
	//用户提交任务超过1s没有空余，提交失败
	
	 if( ! this->notFull_.wait_for(lock,std::chrono::seconds(1), [this]()->bool {return this->taskQueue_.size() < this->maxTaskNum_; })) {
		std::cerr << "Task submission failed: queue is full" << std::endl;
		return false;
	}
	//如果有空余，添加任务
	this->taskQueue_.emplace(task);
	++this->taskNum_;
	//通知线程池有任务了
	this->notEmpty_.notify_all();
	return true;
}

void ThreadPool::setMaxThreadNum(size_t maxThreadNum) {
	this->maxThreadNum_ = maxThreadNum;
}
void ThreadPool::threadFunc() {
	while (true) {
		//获取锁
		std::unique_lock<std::mutex> lock(taskQueueMutex_);

		//线程通信，等待任务队列非空
		std::cout << std::this_thread::get_id() << "尝试获取任务\n";
		this->notEmpty_.wait(lock, [this]()->bool {return this->taskQueue_.size() > 0; });
		//如果有任务，取出任务

		auto task = this->taskQueue_.front();
		this->taskQueue_.pop();
		--this->taskNum_;
		std::cout << std::this_thread::get_id() << "获取任务成功\n";

		this->notFull_.notify_all();//通知提交任务的线程,任务队列有空余容量了
		lock.unlock();
		//执行任务
		task->run();
	}
}

//线程方法实现
Thread::Thread(std::function<void()> func) : func_(func) {
	
}
Thread::~Thread() {}

void Thread::start() {//启动线程
	std::thread t(func_);
	t.detach();
}