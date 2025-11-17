#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
计数排序（Counting Sort）
思路：统计每个元素出现的次数，然后按顺序输出
核心：用空间换时间，适合数据范围不大的整数排序
限制：只能排序非负整数（或可以映射到非负整数的数据）
*/

void counting_sort(vector<int>& nums) {
    if (nums.empty()) return;
    
    // 找出数组中的最大值和最小值
    int maxVal = *max_element(nums.begin(), nums.end());
    int minVal = *min_element(nums.begin(), nums.end());
    int range = maxVal - minVal + 1;
    
    // 创建计数数组
    vector<int> count(range, 0);
    
    // 统计每个元素出现的次数
    for (int num : nums) {
        count[num - minVal]++;
    }
    
    // 累加计数（可选，用于稳定排序）
    for (int i = 1; i < range; ++i) {
        count[i] += count[i - 1];
    }
    
    // 根据计数数组重建有序数组
    vector<int> output(nums.size());
    for (int i = nums.size() - 1; i >= 0; --i) {
        int idx = nums[i] - minVal;
        output[count[idx] - 1] = nums[i];
        count[idx]--;
    }
    
    // 复制回原数组
    nums = output;
}

// 简化版本（不保证稳定性，但更简洁）
void counting_sort_simple(vector<int>& nums) {
    if (nums.empty()) return;
    
    int maxVal = *max_element(nums.begin(), nums.end());
    int minVal = *min_element(nums.begin(), nums.end());
    int range = maxVal - minVal + 1;
    
    vector<int> count(range, 0);
    
    // 统计次数
    for (int num : nums) {
        count[num - minVal]++;
    }
    
    // 重建数组
    int idx = 0;
    for (int i = 0; i < range; ++i) {
        while (count[i]-- > 0) {
            nums[idx++] = i + minVal;
        }
    }
}

// 带演示的计数排序
void counting_sort_with_steps(vector<int> nums) {
    if (nums.empty()) return;
    
    cout << "初始数组: ";
    for (int num : nums) cout << num << " ";
    cout << endl << endl;
    
    int maxVal = *max_element(nums.begin(), nums.end());
    int minVal = *min_element(nums.begin(), nums.end());
    int range = maxVal - minVal + 1;
    
    cout << "最小值: " << minVal << ", 最大值: " << maxVal 
         << ", 范围: " << range << endl << endl;
    
    vector<int> count(range, 0);
    
    // 统计
    cout << "=== 统计每个元素出现次数 ===" << endl;
    for (int num : nums) {
        count[num - minVal]++;
    }
    
    cout << "计数数组: ";
    for (int i = 0; i < range; ++i) {
        if (count[i] > 0) {
            cout << "值" << (i + minVal) << ":" << count[i] << "次  ";
        }
    }
    cout << endl << endl;
    
    // 重建
    cout << "=== 根据计数重建数组 ===" << endl;
    int idx = 0;
    for (int i = 0; i < range; ++i) {
        int val = i + minVal;
        while (count[i]-- > 0) {
            nums[idx++] = val;
        }
    }
    
    cout << "排序后: ";
    for (int num : nums) cout << num << " ";
    cout << endl;
}

void printArray(const vector<int>& nums) {
    for (int num : nums) cout << num << " ";
    cout << endl;
}

int main() {
    cout << "=== 计数排序演示 ===" << endl << endl;
    
    vector<int> demo = {4, 2, 2, 8, 3, 3, 1};
    counting_sort_with_steps(demo);
    
    cout << "\n=== 测试用例 ===" << endl << endl;
    
    // 测试1：小范围数据
    vector<int> nums1 = {64, 34, 25, 12, 22, 11, 90};
    cout << "测试1 - 小范围数据：" << endl;
    cout << "排序前: ";
    printArray(nums1);
    counting_sort(nums1);
    cout << "排序后: ";
    printArray(nums1);
    
    // 测试2：含重复元素
    vector<int> nums2 = {5, 2, 8, 2, 9, 1, 5, 5};
    cout << "\n测试2 - 含重复元素：" << endl;
    cout << "排序前: ";
    printArray(nums2);
    counting_sort_simple(nums2);
    cout << "排序后: ";
    printArray(nums2);
    
    // 测试3：年龄排序（实际应用）
    vector<int> ages = {23, 18, 25, 18, 30, 22, 18, 25};
    cout << "\n测试3 - 年龄排序：" << endl;
    cout << "排序前: ";
    printArray(ages);
    counting_sort(ages);
    cout << "排序后: ";
    printArray(ages);
    
    return 0;
}

/*
时间复杂度：O(n + k)
- n是数组长度
- k是数据范围（max - min + 1）

空间复杂度：O(k) - 需要额外的计数数组

稳定性：稳定（使用累加计数的版本）

优点：
1. 时间复杂度是线性的O(n + k)
2. 稳定排序（正确实现时）
3. 对于范围较小的整数非常高效

缺点：
1. 只能排序整数或能映射到整数的数据
2. 数据范围k很大时，空间和时间开销大
3. 不适合浮点数排序

适用场景：
1. 数据范围较小（k不是很大）
2. 整数排序
3. 年龄、分数、等级等有限范围的数据
4. 作为基数排序的子过程

实际应用：
- 考试成绩排序（0-100分）
- 年龄排序（0-150岁）
- 字符排序（ASCII 0-255）
- 基数排序的一部分

优化：
1. 如果数据分布稀疏，使用哈希表代替数组
2. 对于负数，使用偏移量（减去最小值）
*/

