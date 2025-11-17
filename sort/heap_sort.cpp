#include <iostream>
#include <vector>
using namespace std;

/*
堆排序（Heap Sort）
思路：利用堆这种数据结构，先建立最大堆，然后依次取出堆顶元素（最大值）
核心：堆的性质 - 父节点 >= 子节点（最大堆）
*/

// 调整堆，使以i为根的子树满足最大堆性质
void heapify(vector<int>& nums, int n, int i) {
    int largest = i;        // 假设父节点最大
    int left = 2 * i + 1;   // 左子节点
    int right = 2 * i + 2;  // 右子节点
    
    // 找出父节点和左右子节点中的最大值
    if (left < n && nums[left] > nums[largest]) {
        largest = left;
    }
    if (right < n && nums[right] > nums[largest]) {
        largest = right;
    }
    
    // 如果最大值不是父节点，交换并递归调整
    if (largest != i) {
        swap(nums[i], nums[largest]);
        heapify(nums, n, largest);  // 递归调整受影响的子树
    }
}

// 堆排序主函数
void heap_sort(vector<int>& nums) {
    int n = nums.size();
    
    // 1. 建立最大堆（从最后一个非叶子节点开始，自底向上）
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(nums, n, i);
    }
    
    // 2. 依次取出堆顶元素（最大值），放到数组末尾
    for (int i = n - 1; i > 0; --i) {
        swap(nums[0], nums[i]);  // 将堆顶（最大值）与末尾交换
        heapify(nums, i, 0);      // 调整剩余元素为最大堆
    }
}

// 带演示的堆排序
void heap_sort_with_steps(vector<int> nums) {
    int n = nums.size();
    
    cout << "初始数组: ";
    for (int num : nums) cout << num << " ";
    cout << endl << endl;
    
    // 建堆
    cout << "=== 建立最大堆 ===" << endl;
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(nums, n, i);
        cout << "调整节点 " << i << " 后: ";
        for (int num : nums) cout << num << " ";
        cout << endl;
    }
    
    cout << "\n=== 排序过程 ===" << endl;
    // 排序
    for (int i = n - 1; i > 0; --i) {
        cout << "第 " << n - i << " 轮：将堆顶 " << nums[0] 
             << " 与位置 " << i << " 的 " << nums[i] << " 交换" << endl;
        swap(nums[0], nums[i]);
        heapify(nums, i, 0);
        cout << "结果: ";
        for (int j = 0; j < i; ++j) cout << nums[j] << " ";
        cout << "| ";
        for (int j = i; j < n; ++j) cout << nums[j] << " ";
        cout << endl << endl;
    }
}

void printArray(const vector<int>& nums) {
    for (int num : nums) cout << num << " ";
    cout << endl;
}

int main() {
    cout << "=== 堆排序演示 ===" << endl << endl;
    
    vector<int> demo = {12, 11, 13, 5, 6, 7};
    heap_sort_with_steps(demo);
    
    cout << "=== 测试用例 ===" << endl << endl;
    
    // 测试1
    vector<int> nums1 = {64, 34, 25, 12, 22, 11, 90};
    cout << "测试1：" << endl;
    cout << "排序前: ";
    printArray(nums1);
    heap_sort(nums1);
    cout << "排序后: ";
    printArray(nums1);
    
    // 测试2
    vector<int> nums2 = {4, 10, 3, 5, 1};
    cout << "\n测试2：" << endl;
    cout << "排序前: ";
    printArray(nums2);
    heap_sort(nums2);
    cout << "排序后: ";
    printArray(nums2);
    
    return 0;
}

/*
时间复杂度：
- 最好情况：O(n log n)
- 平均情况：O(n log n)
- 最坏情况：O(n log n)

空间复杂度：O(1) - 原地排序

稳定性：不稳定

堆的性质：
- 完全二叉树
- 父节点 >= 子节点（最大堆）或 <= 子节点（最小堆）
- 父节点索引 i，左子节点 2i+1，右子节点 2i+2
- 最后一个非叶子节点索引：n/2 - 1

优点：
1. 时间复杂度稳定 O(n log n)
2. 原地排序，空间复杂度 O(1)
3. 不会出现快排的最坏情况

缺点：
1. 不稳定排序
2. 常数因子较大，实际性能不如快排

应用场景：
- Top K 问题
- 优先队列
- 需要保证时间复杂度上界
*/

