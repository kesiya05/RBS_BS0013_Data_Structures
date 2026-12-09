#include <array>
#include <cstdint>
#include <iostream>
int main(){
    std::array<std::uint8_t,4> page{};
    constexpr std::uint32_t value=0x12345678u;
    for(unsigned i=0;i<4;++i) page[i]=static_cast<std::uint8_t>(value>>(8*i));
    std::uint32_t decoded=0;
    for(unsigned i=0;i<4;++i) decoded|=std::uint32_t(page[i])<<(8*i);
    std::cout << std::hex << decoded << '\n';
    return decoded==value?0:1;
}
