#include <iostream>
#include <vector>
using namespace std;

// 基础版本：标准冒泡排序
// void bubble_sort(vector<int> &nums) {
//   int n = nums.size();
//   // 最后一个元素不用冒泡
//   // 在【0，n-1-i】中持续对比，i之后的元素已经有序
//   for (int i = 0; i < n - 1; ++i) {
//     for (int j = 0; j < n - 1 - i; ++j) {
//       if (nums[j] > nums[j + 1]) {
//         swap(nums[j], nums[j + 1]);
//       }
//     }
//   }
// }


void bubble_sort(vector<int>& nums){
  int n = nums.size();
  for(int i = 0; i < n - 1; ++i){
    for(int j = 0; j < n - 1 - i; ++j){
      if(nums[j] > nums[j+1]){
        swap(nums[j], nums[j+1]);
      }
    }
  }
}


// 打印数组
void printArray(const vector<int> &nums) {
  for (int num : nums) {
    cout << num << " ";
  }
  cout << endl;
}

int main() {
  vector<int> nums = {32, 21, 89, 67, 82, 21, 7, 55, 43, 76, 3, 91};
  bubble_sort(nums);
  printArray(nums);

  return 0;
}

/*
最好情况：O(n) - 数组已排序，优化版本可以提前结束
平均情况：O(n²)
最坏情况：O(n²) - 逆序排列
*/
