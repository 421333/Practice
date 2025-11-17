#include <iostream>
#include <vector>
using namespace std;

/*
插入排序（Insertion Sort）
思路：将数组分为已排序和未排序两部分，每次从未排序部分取一个元素插入到已排序部分的正确位置
类比：像整理扑克牌，每次抓一张牌插入到手中已排序的牌中
*/

void insertion_sort(vector<int>& nums) {
    int n = nums.size();
    
    // 外层循环：i表示当前要插入的元素索引
    // 从1开始，因为索引0的元素可以看作已排序
    for (int i = 1; i < n; ++i) {
        
        // key：当前要插入的元素值
        int key = nums[i];
        
        // j：已排序区域的最后一个元素索引
        int j = i - 1;
        
        // 内层循环：在已排序区域找到key的插入位置
        // 条件1：j >= 0，确保不越界
        // 条件2：nums[j] > key，如果已排序区的元素大于key，需要右移
        while (j >= 0 && nums[j] > key) {
            nums[j + 1] = nums[j];  // 将大元素右移一位
            j--;  // 继续向左比较
        }
        
        // 循环结束时，j+1就是key应该插入的位置
        nums[j + 1] = key;
    }
} 


void insert_sort(vector<int>& nums){
    int n = nums.size();
    for(int i = 1; i < n; ++i){
        int key = nums[i];
        int j = i - 1;
        while(j >= 0 && nums[j] >= key){
            nums[j] = nums[j+1];
            j--;
        }

        nums[j+1] = key;
    }
}




void printArray(const vector<int>& nums) {
    for (int num : nums) cout << num << " ";
    cout << endl;
}

int main() {
    
    
    vector<int> nums1 = {64, 34, 25, 12, 22, 11, 90};
    insert_sort(nums1);
    printArray(nums1);
    
    return 0;
}

/*
时间复杂度：
- 最好情况：O(n) - 数组已排序，每个元素只需比较一次
- 平均情况：O(n²)
- 最坏情况：O(n²) - 数组逆序

空间复杂度：O(1) - 原地排序

稳定性：稳定

优点：
1. 对于小规模数据或基本有序的数据效率高
2. 稳定排序
3. 原地排序，不需要额外空间

适用场景：
- 数据量较小
- 数组基本有序
*/

