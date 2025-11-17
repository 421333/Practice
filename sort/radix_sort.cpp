#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

/*
基数排序（Radix Sort）
思路：按位数排序，从最低位到最高位（或相反），每次使用稳定排序
核心：分配 + 收集，利用计数排序的稳定性
适用：整数、字符串等有位数概念的数据
*/

// 获取数字的第d位（从右往左，d从0开始）
int getDigit(int num, int d) {
    return (num / (int)pow(10, d)) % 10;
}

// 获取最大值的位数
int getMaxDigits(const vector<int>& nums) {
    int maxVal = *max_element(nums.begin(), nums.end());
    int digits = 0;
    while (maxVal > 0) {
        digits++;
        maxVal /= 10;
    }
    return digits;
}

// 对某一位进行计数排序
void counting_sort_by_digit(vector<int>& nums, int digit) {
    int n = nums.size();
    vector<int> output(n);
    vector<int> count(10, 0);  // 0-9的计数
    
    // 统计该位上每个数字出现的次数
    for (int num : nums) {
        int d = getDigit(num, digit);
        count[d]++;
    }
    
    // 累加计数
    for (int i = 1; i < 10; ++i) {
        count[i] += count[i - 1];
    }
    
    // 从后往前构建输出数组（保证稳定性）
    for (int i = n - 1; i >= 0; --i) {
        int d = getDigit(nums[i], digit);
        output[count[d] - 1] = nums[i];
        count[d]--;
    }
    
    // 复制回原数组
    nums = output;
}

// 基数排序（LSD - 最低位优先）
void radix_sort(vector<int>& nums) {
    if (nums.empty()) return;
    
    int maxDigits = getMaxDigits(nums);
    
    // 从最低位到最高位，依次进行计数排序
    for (int d = 0; d < maxDigits; ++d) {
        counting_sort_by_digit(nums, d);
    }
}

// 带演示的基数排序
void radix_sort_with_steps(vector<int> nums) {
    if (nums.empty()) return;
    
    cout << "初始数组: ";
    for (int num : nums) cout << num << " ";
    cout << endl << endl;
    
    int maxDigits = getMaxDigits(nums);
    cout << "最大位数: " << maxDigits << endl << endl;
    
    for (int d = 0; d < maxDigits; ++d) {
        cout << "=== 第 " << d + 1 << " 轮：按第 " << d << " 位排序 ===" << endl;
        
        cout << "当前各数字的第 " << d << " 位: ";
        for (int num : nums) {
            cout << getDigit(num, d) << " ";
        }
        cout << endl;
        
        counting_sort_by_digit(nums, d);
        
        cout << "排序后: ";
        for (int num : nums) cout << num << " ";
        cout << endl << endl;
    }
}

// 桶排序的辅助函数（用于演示）
void bucket_sort(vector<int>& nums) {
    if (nums.empty()) return;
    
    int n = nums.size();
    int maxVal = *max_element(nums.begin(), nums.end());
    int minVal = *min_element(nums.begin(), nums.end());
    int bucketCount = n;  // 桶的数量
    int range = maxVal - minVal + 1;
    
    // 创建桶
    vector<vector<int>> buckets(bucketCount);
    
    // 将元素分配到桶中
    for (int num : nums) {
        int idx = (num - minVal) * bucketCount / range;
        if (idx >= bucketCount) idx = bucketCount - 1;
        buckets[idx].push_back(num);
    }
    
    // 对每个桶内部排序
    nums.clear();
    for (auto& bucket : buckets) {
        sort(bucket.begin(), bucket.end());
        nums.insert(nums.end(), bucket.begin(), bucket.end());
    }
}

void printArray(const vector<int>& nums) {
    for (int num : nums) cout << num << " ";
    cout << endl;
}

int main() {
    cout << "=== 基数排序演示 ===" << endl << endl;
    
    vector<int> demo = {170, 45, 75, 90, 802, 24, 2, 66};
    radix_sort_with_steps(demo);
    
    cout << "=== 测试用例 ===" << endl << endl;
    
    // 测试1：基数排序
    vector<int> nums1 = {329, 457, 657, 839, 436, 720, 355};
    cout << "测试1 - 基数排序：" << endl;
    cout << "排序前: ";
    printArray(nums1);
    radix_sort(nums1);
    cout << "排序后: ";
    printArray(nums1);
    
    // 测试2：含不同位数
    vector<int> nums2 = {1, 200, 30, 4000, 50, 600};
    cout << "\n测试2 - 不同位数：" << endl;
    cout << "排序前: ";
    printArray(nums2);
    radix_sort(nums2);
    cout << "排序后: ";
    printArray(nums2);
    
    // 测试3：桶排序
    vector<int> nums3 = {42, 32, 33, 52, 37, 47, 51};
    cout << "\n测试3 - 桶排序：" << endl;
    cout << "排序前: ";
    printArray(nums3);
    bucket_sort(nums3);
    cout << "排序后: ";
    printArray(nums3);
    
    return 0;
}

/*
基数排序：

时间复杂度：O(d * (n + k))
- d是最大位数
- n是数组长度
- k是基数（十进制是10）

空间复杂度：O(n + k)

稳定性：稳定

优点：
1. 对于位数固定的数据，时间复杂度接近线性
2. 不需要比较操作
3. 稳定排序

缺点：
1. 只能排序整数（或能转换为整数的数据）
2. 位数d很大时，效率降低
3. 需要额外空间

适用场景：
1. 整数排序，特别是位数较少的情况
2. 字符串排序（按字符）
3. 日期、时间排序

---

桶排序（Bucket Sort）：

思路：将数据分配到有限数量的桶中，对每个桶单独排序

时间复杂度：
- 最好：O(n) - 数据均匀分布
- 平均：O(n + k)
- 最坏：O(n²) - 所有数据在一个桶中

空间复杂度：O(n + k)

适用场景：
- 数据均匀分布
- 浮点数排序
- 数据范围已知

---

排序算法选择建议：

1. 数据量小（< 50）：插入排序
2. 数据基本有序：插入排序
3. 需要稳定排序：归并排序
4. 一般情况：快速排序
5. 保证O(n log n)：堆排序、归并排序
6. 整数且范围小：计数排序
7. 整数且位数少：基数排序
8. 数据均匀分布：桶排序
*/

