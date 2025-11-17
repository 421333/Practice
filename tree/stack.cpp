#include <iostream>
#include <stack>
#include <vector>
#include <algorithm>

using namespace std;

const int NULL_NODE = -1;

struct TreeNode{
    TreeNode* left_;
    TreeNode* right_;
    int val_;
    TreeNode():left_(nullptr),right_(nullptr),val_(0){};
    TreeNode(int val, TreeNode* left = nullptr, TreeNode* right = nullptr):left_(left),right_(right),val_(val){};
};


TreeNode* buildTree(vector<int>& nums,int index){
    if(index >= nums.size()) return nullptr;
    if(nums[index] == NULL_NODE) return nullptr;
    TreeNode* node = new TreeNode(nums[index]);
    node->left_ = buildTree(nums, 2*index + 1);
    node->right_ = buildTree(nums, 2*index + 2);
    return node;
}

void printVec(vector<int>& nums){
    for(int num : nums){
        cout << num <<" ";
    }
    cout << endl;
}


int main(){

    vector<int> nums = {1,2,3,4,5,NULL_NODE,NULL_NODE};    

    TreeNode* root = buildTree(nums, 0);

    vector<int> ans;
    stack<TreeNode*> st;

    // if(root) st.push(root);
    // while(!st.empty()){
    //     TreeNode* node = st.top();
    //     st.pop();
    //     ans.push_back(node->val_); //根 右 左  先处理后放入的right_

    //     if(node->left_){
    //         st.push(node->left_);  //左
    //     }
    //     if(node->right_){
    //         st.push(node->right_);  //右
    //     }

    //     // 先压入右子节点，后压入左子节点   根 左 右  不reverse 先序遍历

    // }
    // reverse(ans.begin(), ans.end());  //左右根  

    TreeNode* cur = root;
    while(cur != nullptr && !st.empty()){
        if(cur!=nullptr){
            st.push(cur);
            cur = cur->left_;
        }else{
            cur = st.top();
            st.pop();
            ans.push_back(cur->val_);

            cur = cur->right_;
        }
    }


    printVec(ans);

    return 0;
}