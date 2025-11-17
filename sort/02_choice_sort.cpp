#include <iostream>
#include <vector>
using namespace std;

// 选择排序：每次从未排序部分选择最小值，放到已排序部分末尾
// void selection_sort(vector<int>& nums) {
//     int n = nums.size();
    
//     // 最后一次不用选择
//     // 外层循环：控制已排序部分的边界（0 到 i-1 为已排序）
//     for (int i = 0; i < n - 1; ++i) {
//         // 最小值放到最左边
//         int minIndex = i;  // 假设当前位置是最小值
        
//         // 内层循环：在未排序部分 [i, n-1] 中找最小值的索引
//         // 在【i+1， n-1】中对比，记录最小值的索引，本轮对比结束，交换nums[i],nums[minindex]
//         for (int j = i + 1; j < n; ++j) {
//             if (nums[j] < nums[minIndex]) {
//                 minIndex = j;  // 更新最小值索引
//             }
//         }
        
//         // 将找到的最小值与第 i 个位置交换
//         if (minIndex != i) {
//             swap(nums[i], nums[minIndex]);
//         }
//     }
// }

void select_sort(vector<int>& nums){
    int n = nums.size();
    for(int i = 0; i < n - 1; ++i){
        int minindex = i;
        // [i+1, n]
        for(int j = i + 1; j < n; ++j){
            if(nums[j] < nums[minindex]){
                minindex = j;
            }
        }
        if(i != minindex){
            swap(nums[i], nums[minindex]);
        }
    }
}



// 打印数组
void printArray(const vector<int>& nums) {
    for (int num : nums) {
        cout << num << " ";
    }
    cout << endl;
}

int main() {
   
    // 测试1：随机数组
    vector<int> nums1 = {32, 21, 89, 67, 82, 21, 7, 55, 43, 76, 3, 91};
    select_sort(nums1);
    printArray(nums1);

    return 0;
}

/*
选择排序时间复杂度分析：
- 最好情况：O(n²) - 即使数组已排序，仍需遍历查找最小值
- 平均情况：O(n²)
- 最坏情况：O(n²) - 逆序排列

空间复杂度：O(1) - 原地排序

特点：
1. 交换次数最多 n-1 次（每轮最多1次）
2. 不稳定排序（相同元素相对位置可能改变）
3. 简单直观，适合小规模数据
*/ 
