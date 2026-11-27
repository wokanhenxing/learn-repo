#include <iostream>
#include <vector>
int lower_Bound(std::vector<int>& nums, int x) {
    int l = 0, r = nums.size() - 1;
    while(l <= r) {
        int m = l + (r - l) / 2;
        if(nums[m] < x) {
            l = m + 1;
        } else {
            r = m - 1;
        }
    }
    return l;
}
int main(int argc, char const *argv[]) {
    std::vector<int> nums = {1, 3, 5, 7, 9, 11, 12, 15, 18, 20, 21, 23};
    int x = 3;
    std::cout << "x: " << x << " 二分搜索的结果：i = " << lower_Bound(nums, x) << " nums[i] = " << nums[lower_Bound(nums, x)] << std::endl;
    x = 6;
    std::cout << "x: " << x << " 二分搜索的结果：i = " << lower_Bound(nums, x) << " nums[i] = " << nums[lower_Bound(nums, x)] << std::endl;
    x = 11;
    std::cout << "x: " << x << " 二分搜索的结果：i = " << lower_Bound(nums, x) << " nums[i] = " << nums[lower_Bound(nums, x)] << std::endl;
    x = 15;
    std::cout << "x: " << x << " 二分搜索的结果：i = " << lower_Bound(nums, x) << " nums[i] = " << nums[lower_Bound(nums, x)] << std::endl;
    return 0;
}
