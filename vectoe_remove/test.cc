#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm> // 包含 std::remove

void printVec(std::vector<int>& nums){
    for(int  num : nums){
        std::cout << num <<" ";
    }
    std::cout << std::endl;
}


int main(){

    std::vector<int> nums = {1,2,3,4,5,5,4,3,2,1,1,2,3,4,5,5,4,3,2,1};

    //删除指定元素
    int delelted = 5;

    // 错误写法：
    // for(auto it = nums.begin(); it != nums.end(); ++it){
    //     if(*it == delelted){
    //         nums.erase(it);
    //     }
    // }
    
    printVec(nums);

    auto it = nums.begin();
    while(it != nums.end()){
        if(*it == delelted){
            it = nums.erase(it);
        }else{
            ++it;
        }
    }
    
    printVec(nums);

    delelted = 4;
    auto new_end = std::remove(nums.begin(), nums.end(), delelted);
    nums.erase(new_end, nums.end());
    
    printVec(nums);

    auto new_end_2 = std::remove_if(nums.begin(), nums.end(), [](int num){
        return num == 3;
    });
    nums.erase(new_end_2, nums.end());
    
    printVec(nums);



    return 0;
}