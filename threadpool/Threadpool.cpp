#include <cstdlib>
#include <ctime>
#include <iostream>
#include <thread>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <vector>
#include <functional>

class ThreadPool{
public:
    using Task = std::function<void()>;

    ThreadPool(int threadNum)
        :m_stop(false),m_threadNum(threadNum)
    {   
        for(int i = 0; i < m_threadNum; ++i){
            m_workers.push_back(std::thread([this](){
                while (true) {
                    Task task;
                    {
                        std::unique_lock<std::mutex> lock(m_mtx);
                        // 线程池没有停止，但是任务队列为空了，线程等待；
                        // 线程池停止的情况下，线程应该退出循环
                        // 使用lambda表达式作为唤醒条件：队列非空 或 线程池停止
                        m_cond.wait(lock, [this](){
                            return !m_taskQueue.empty() || m_stop;
                        });
                        if(m_stop && m_taskQueue.empty()){
                            return;
                        }
                        if(!m_taskQueue.empty()){
                            task = std::move(m_taskQueue.front());
                            m_taskQueue.pop();
                        }
                    }
                    if(task){
                        task();
                    }
                }
            }));
        }
    }

    template<class FUNC, class... Args>
    void enqueue(FUNC&& function, Args&&... args){
        Task task = std::bind(std::forward<FUNC>(function), std::forward<Args>(args)...);
        {
            if(m_stop){
                return;
            }
            std::lock_guard<std::mutex> lock(m_mtx);
            m_taskQueue.push(std::move(task));
        }
        m_cond.notify_one();
    }

    ~ThreadPool(){
        {
            std::lock_guard<std::mutex> lock(m_mtx);
            m_stop = true;
        }
        m_cond.notify_all();

        for(auto& t : m_workers){
            t.join();
        }
    }

private:
    std::vector<std::thread> m_workers;
    std::queue<Task> m_taskQueue;
    std::condition_variable m_cond;
    std::mutex m_mtx;
    bool m_stop;
    int m_threadNum;
};


int partition(std::vector<int>& nums, int left, int right){
    int pivot = nums[left];  // 保存基准值
    while(left < right){
        // 从右向左找第一个小于pivot的元素
        while(left < right && nums[right] >= pivot){
            right--;
        }
        if(left < right){
            nums[left] = nums[right];  // 放到左边
            left++;
        }
        // 从左向右找第一个大于pivot的元素
        while(left < right && nums[left] <= pivot){
            left++;
        }
        if(left < right){
            nums[right] = nums[left];  // 放到右边
            right--;
        }
    }
    // 循环结束后，left和right相遇，将pivot放到最终位置
    nums[left] = pivot;
    return left;
}

void quick_sort(std::vector<int>& nums, int left, int right){
    if(left < right){  // 递归终止条件
        int mid = partition(nums, left, right);
        quick_sort(nums, left, mid - 1);   // 递归排序左半部分
        quick_sort(nums, mid + 1, right);  // 递归排序右半部分
    }
}


void quick_sort(std::vector<int>& nums){
    int n = nums.size();
    quick_sort(nums, 0, n -1);
}



int main(){
    ThreadPool pool(4);

    // ========== 正确示例1：排序单个数组 ==========
    std::cout << "示例1：排序单个数组\n";
    srand(time(0));
    std::vector<int> nums;
    for(int i = 0; i < 20; ++i){
        nums.push_back(rand() % 100);
    }
    
    std::cout << "排序前: ";
    for(int x : nums) std::cout << x << " ";
    std::cout << std::endl;
    
    // ✓ 正确：只提交一个排序任务
    pool.enqueue([&nums](){
        std::cout << "开始排序...\n";
        quick_sort(nums);
        std::cout << "排序完成!\n";
    });
    
    // 等待任务完成
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    std::cout << "排序后: ";
    for(int x : nums) std::cout << x << " ";
    std::cout << "\n\n";
    
    // ========== 正确示例2：多个任务，每个任务处理不同的数据 ==========
    std::cout << "示例2：多任务处理不同数据\n";
    std::vector<std::vector<int>> arrays(5);
    
    // 生成5个不同的数组
    for(int i = 0; i < 5; ++i){
        for(int j = 0; j < 10; ++j){
            arrays[i].push_back(rand() % 100);
        }
        std::cout << "数组" << i << " 排序前: ";
        for(int x : arrays[i]) std::cout << x << " ";
        std::cout << std::endl;
    }
    
    // ✓ 正确：每个任务处理不同的数组
    for(int i = 0; i < 5; ++i){
        pool.enqueue([&arrays, i](){
            std::cout << "线程开始排序数组" << i << "\n";
            quick_sort(arrays[i]);
        });
    }
    
    // 等待所有任务完成
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    
    std::cout << "\n排序后:\n";
    for(int i = 0; i < 5; ++i){
        std::cout << "数组" << i << ": ";
        for(int x : arrays[i]) std::cout << x << " ";
        std::cout << std::endl;
    }
    
    std::cout << "\n程序结束，线程池析构将等待所有线程完成\n";
    return 0;
}
