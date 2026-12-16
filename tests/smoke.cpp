#include <cassert>
#include <string_view>

int main() {
    constexpr std::string_view target = "Saints Row IV: Re-Elected";
    constexpr std::string_view distribution = "Epic Games";
    static_assert(!target.empty());
    static_assert(!distribution.empty());
    assert(target.size() > 5);
    return 0;
}
