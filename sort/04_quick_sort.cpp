#include <algorithm>
#include <ctime>
#include <iostream>
#include <vector>
using namespace std;

/*
快速排序（Quick Sort）
思路：选择一个基准元素，将数组分为小于和大于基准的两部分，递归排序
核心：分治法 + 双指针
*/

// // 分区函数：将数组分为小于pivot和大于pivot两部分
// int partition(vector<int>& nums, int left, int right) {
//     int pivot = nums[right];  // 选择最右边的元素作为基准
//     int i = left - 1;  // i指向小于pivot的区域的最后一个元素
    
//     for (int j = left; j < right; ++j) {
//         if (nums[j] <= pivot) {
//             i++;
//             swap(nums[i], nums[j]);
//         }
//     }
    
//     swap(nums[i + 1], nums[right]);  // 将pivot放到正确位置
//     return i + 1;  // 返回pivot的位置
// }


// // 快速排序主函数
// void quick_sort(vector<int>& nums, int left, int right) {
//     if (left < right) {
//         // 分区，获取基准元素的正确位置
//         int pivotIndex = partition(nums, left, right);
        
//         // 递归排序左右两部分
//         quick_sort(nums, left, pivotIndex - 1);
//         quick_sort(nums, pivotIndex + 1, right);
//     }
// }

// // 对外接口
// void quick_sort(vector<int>& nums) {
//     if (nums.empty()) return;
//     quick_sort(nums, 0, nums.size() - 1);
// }

int partition(vector<int>& nums, int left, int right){
    int pivot = nums[left];
    while(left < right){
        while(left < right && nums[right] > pivot){
            right--;
        }
        if(left < right){
            nums[left] = nums[right];
            left++;
        }
        while (left < right && nums[left] < pivot) {
            left++;
        }
        if(left < right){
            nums[right] = nums[left];
            right--;
        }
    }
    nums[left] = pivot;
    return left;

}

void quick_sort(vector<int>& nums, int left, int right){
    if(left >= right) return;
    int pivot = partition(nums, left, right);
    quick_sort(nums, left, pivot);
    quick_sort(nums, pivot + 1, right);
}


void quick_sort(vector<int>& nums){
    return quick_sort(nums, 0, nums.size() - 1);
}



void printArray(const vector<int>& nums) {
    for (int num : nums) cout << num << " ";
    cout << endl;
}

int main() {
    
    // 测试1：随机数组
    vector<int> nums1 = {64, 34, 25, 12, 22, 11, 90};
    
    quick_sort(nums1);
    printArray(nums1);
    
    
    return 0;
}

/*
时间复杂度：
- 最好情况：O(n log n) - 每次分区都平衡
- 平均情况：O(n log n)
- 最坏情况：O(n²) - 数组已排序或逆序（选择最值作为pivot）

空间复杂度：O(log n) - 递归调用栈

稳定性：不稳定

优点：
1. 平均性能优秀，实际应用中最快的排序算法之一
2. 原地排序（除递归栈外）
3. 缓存友好

优化技巧：
1. 随机选择pivot或三数取中
2. 三路快排处理大量重复元素
3. 小数组使用插入排序
4. 尾递归优化

应用：
- STL的sort()算法（结合快排、堆排序、插入排序的混合排序）
*/

