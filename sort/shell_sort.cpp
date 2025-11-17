#include <iostream>
#include <vector>
using namespace std;

/*
希尔排序（Shell Sort）
思路：是插入排序的改进版本，先将数组分组进行插入排序，逐步缩小间隔
核心：分组 + 插入排序
别名：缩小增量排序
*/

void shell_sort(vector<int>& nums) {
    int n = nums.size();
    
    // gap是间隔，从n/2开始，每次减半
    for (int gap = n / 2; gap > 0; gap /= 2) {
        // 对每组进行插入排序
        for (int i = gap; i < n; ++i) {
            int temp = nums[i];
            int j = i;
            
            // 在当前组内进行插入排序
            while (j >= gap && nums[j - gap] > temp) {
                nums[j] = nums[j - gap];
                j -= gap;
            }
            nums[j] = temp;
        }
    }
}

// Knuth增量序列：gap = gap/3 + 1
void shell_sort_knuth(vector<int>& nums) {
    int n = nums.size();
    
    // 计算初始gap（使用Knuth增量序列）
    int gap = 1;
    while (gap < n / 3) {
        gap = gap * 3 + 1;  // 1, 4, 13, 40, 121, ...
    }
    
    while (gap >= 1) {
        for (int i = gap; i < n; ++i) {
            int temp = nums[i];
            int j = i;
            
            while (j >= gap && nums[j - gap] > temp) {
                nums[j] = nums[j - gap];
                j -= gap;
            }
            nums[j] = temp;
        }
        gap /= 3;
    }
}

// 带演示的希尔排序
void shell_sort_with_steps(vector<int> nums) {
    int n = nums.size();
    cout << "初始数组: ";
    for (int num : nums) cout << num << " ";
    cout << endl << endl;
    
    int round = 1;
    for (int gap = n / 2; gap > 0; gap /= 2) {
        cout << "=== 第 " << round++ << " 轮，间隔 gap = " << gap << " ===" << endl;
        
        for (int i = gap; i < n; ++i) {
            int temp = nums[i];
            int j = i;
            
            while (j >= gap && nums[j - gap] > temp) {
                nums[j] = nums[j - gap];
                j -= gap;
            }
            
            if (j != i) {
                nums[j] = temp;
                cout << "  将 " << temp << " 插入到位置 " << j << ": ";
                for (int num : nums) cout << num << " ";
                cout << endl;
            }
        }
        
        cout << "本轮结果: ";
        for (int num : nums) cout << num << " ";
        cout << endl << endl;
    }
}

void printArray(const vector<int>& nums) {
    for (int num : nums) cout << num << " ";
    cout << endl;
}

int main() {
    cout << "=== 希尔排序演示 ===" << endl << endl;
    
    vector<int> demo = {12, 34, 54, 2, 3};
    shell_sort_with_steps(demo);
    
    cout << "=== 测试用例 ===" << endl << endl;
    
    // 测试1：标准希尔排序
    vector<int> nums1 = {64, 34, 25, 12, 22, 11, 90};
    cout << "测试1 - 标准希尔排序：" << endl;
    cout << "排序前: ";
    printArray(nums1);
    shell_sort(nums1);
    cout << "排序后: ";
    printArray(nums1);
    
    // 测试2：Knuth增量序列
    vector<int> nums2 = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    cout << "\n测试2 - Knuth增量序列：" << endl;
    cout << "排序前: ";
    printArray(nums2);
    shell_sort_knuth(nums2);
    cout << "排序后: ";
    printArray(nums2);
    
    return 0;
}

/*
时间复杂度：
- 最好情况：O(n log n) 或 O(n log²n)（取决于增量序列）
- 平均情况：取决于增量序列
  - Shell增量（n/2, n/4, ..., 1）：O(n²)
  - Knuth增量（1, 4, 13, 40, ...）：O(n^(3/2))
  - Sedgewick增量：O(n^(4/3))
- 最坏情况：O(n²)

空间复杂度：O(1) - 原地排序

稳定性：不稳定

核心思想：
- 先让距离远的元素进行交换，可以快速减少大量的逆序对
- 随着gap逐渐减小，数组逐渐接近有序
- 最后gap=1时，就是普通插入排序，但此时数组已基本有序

增量序列的选择很重要：
1. Shell序列：n/2, n/4, ..., 1（最差O(n²)）
2. Knuth序列：1, 4, 13, 40, 121, ...（h = 3h + 1）
3. Sedgewick序列：1, 5, 19, 41, 109, ...

优点：
1. 比简单排序（冒泡、选择、插入）快得多
2. 代码简单，容易实现
3. 原地排序，不需要额外空间
4. 对中等规模数组性能较好

缺点：
1. 不稳定排序
2. 时间复杂度分析复杂，取决于增量序列
3. 对于大规模数据，快排和归并更优

应用场景：
- 中等规模数组（几千到几万）
- 对代码简洁性有要求
- 不需要稳定排序的场景
*/

