#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>
int main(){
    constexpr std::size_t n=1u<<20;
    std::vector<std::uint32_t> data(n), order(n);
    std::iota(data.begin(),data.end(),0u);
    std::iota(order.begin(),order.end(),0u);
    auto shuffled=order; std::mt19937 rng(42); std::shuffle(shuffled.begin(),shuffled.end(),rng);
    auto run=[&](const auto& indices, const char* label){
        auto start=std::chrono::steady_clock::now(); std::uint64_t sum=0;
        for(auto i:indices) sum+=data[i];
        auto ns=std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-start).count();
        std::cout << label << ": " << sum << " in " << ns << " ns\n";
        return sum;
    };
    for(int trial=0;trial<4;++trial){
        auto a=run(trial%2?shuffled:order,trial%2?"shuffled":"sequential");
        auto b=run(trial%2?order:shuffled,trial%2?"sequential":"shuffled");
        if(a!=b) return 1;
    }
}
