#include <iostream>
#include <vector>
using namespace std;

/*
归并排序（Merge Sort）
思路：分治法，将数组分成两半，递归排序，然后合并两个有序数组
核心：分治 + 合并
*/

// 合并两个有序数组
void merge(vector<int>& nums, int left, int mid, int right) {
    vector<int> temp(right - left + 1);  // 临时数组
    int i = left;      // 左半部分起始位置
    int j = mid + 1;   // 右半部分起始位置
    int k = 0;         // 临时数组索引
    
    // 比较左右两部分，将较小的元素放入临时数组
    while (i <= mid && j <= right) {
        if (nums[i] <= nums[j]) {
            temp[k++] = nums[i++];
        } else {
            temp[k++] = nums[j++];
        }
    }
    
    // 处理剩余元素
    while (i <= mid) {
        temp[k++] = nums[i++];
    }
    while (j <= right) {
        temp[k++] = nums[j++];
    }
    
    // 将临时数组复制回原数组
    for (int p = 0; p < k; ++p) {
        nums[left + p] = temp[p];
    }
}

// 归并排序主函数
void merge_sort(vector<int>& nums, int left, int right) {
    if (left >= right) return;  // 递归终止条件
    
    int mid = left + (right - left) / 2;  // 防止溢出
    
    // 递归排序左右两部分
    merge_sort(nums, left, mid);
    merge_sort(nums, mid + 1, right);
    
    // 合并两个有序数组
    merge(nums, left, mid, right);
}

// 对外接口
void merge_sort(vector<int>& nums) {
    if (nums.empty()) return;
    merge_sort(nums, 0, nums.size() - 1);
}

// 迭代版本的归并排序（自底向上）
void merge_sort_iterative(vector<int>& nums) {
    int n = nums.size();
    if (n <= 1) return;
    
    // 子数组大小从1开始，每次翻倍
    for (int size = 1; size < n; size *= 2) {
        // 对每对相邻的子数组进行合并
        for (int left = 0; left < n - size; left += 2 * size) {
            int mid = left + size - 1;
            int right = min(left + 2 * size - 1, n - 1);
            merge(nums, left, mid, right);
        }
    }
}

void printArray(const vector<int>& nums) {
    for (int num : nums) cout << num << " ";
    cout << endl;
}

int main() {
    cout << "=== 归并排序测试 ===" << endl << endl;
    
    // 测试1：递归版本
    vector<int> nums1 = {38, 27, 43, 3, 9, 82, 10};
    cout << "测试1 - 递归版本：" << endl;
    cout << "排序前: ";
    printArray(nums1);
    merge_sort(nums1);
    cout << "排序后: ";
    printArray(nums1);
    
    // 测试2：迭代版本
    vector<int> nums2 = {64, 34, 25, 12, 22, 11, 90};
    cout << "\n测试2 - 迭代版本：" << endl;
    cout << "排序前: ";
    printArray(nums2);
    merge_sort_iterative(nums2);
    cout << "排序后: ";
    printArray(nums2);
    
    // 测试3：含重复元素
    vector<int> nums3 = {5, 2, 8, 2, 9, 1, 5, 5};
    cout << "\n测试3 - 含重复元素：" << endl;
    cout << "排序前: ";
    printArray(nums3);
    merge_sort(nums3);
    cout << "排序后: ";
    printArray(nums3);
    
    // 测试4：大数组
    vector<int> nums4 = {100, 50, 75, 25, 80, 60, 90, 10, 40, 30};
    cout << "\n测试4 - 大数组：" << endl;
    cout << "排序前: ";
    printArray(nums4);
    merge_sort(nums4);
    cout << "排序后: ";
    printArray(nums4);
    
    return 0;
}

/*
时间复杂度：
- 最好情况：O(n log n)
- 平均情况：O(n log n)
- 最坏情况：O(n log n)

空间复杂度：O(n) - 需要额外的临时数组

稳定性：稳定（相同元素保持原有顺序）

优点：
1. 时间复杂度稳定，不受数据分布影响
2. 稳定排序
3. 适合外部排序（大数据量）

缺点：
1. 需要O(n)额外空间
2. 对于小数组，性能不如插入排序

应用场景：
- 需要稳定排序
- 链表排序（不需要额外空间）
- 外部排序（数据量大于内存）
- 求逆序对个数

优化：
1. 小数组使用插入排序
2. 检查数组是否已排序（左半部分最大值 <= 右半部分最小值）
*/

