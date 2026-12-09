#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    const std::vector<int> a{1,3,5,7,9,11,13,15};
    const int key=14;
    int linear=0, binary=0;
    auto less_linear=[&](int x,int y){++linear;return x<y;};
    auto less_binary=[&](int x,int y){++binary;return x<y;};
    auto x=std::find_if(a.begin(),a.end(),[&](int v){return !less_linear(v,key);});
    auto y=std::lower_bound(a.begin(),a.end(),key,less_binary);
    if(x!=y || x==a.end()) return 1;
    std::cout << "candidate=" << *x << ", linear=" << linear << ", binary=" << binary << '\n';
}
