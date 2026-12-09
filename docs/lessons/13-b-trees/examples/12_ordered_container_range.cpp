#include <iostream>
#include <set>
#include <unordered_set>
int main(){
    std::set<int> ordered{2,4,6,8,10,12};
    std::unordered_set<int> hashed(ordered.begin(),ordered.end());
    int a=0,b=0;
    for(auto it=ordered.lower_bound(4);it!=ordered.upper_bound(10);++it){std::cout<<*it<<' ';++a;}
    for(int v:hashed) if(v>=4 && v<=10) ++b;
    std::cout<<"\ncounts: "<<a<<", "<<b<<'\n';
    return a==b?0:1;
}
