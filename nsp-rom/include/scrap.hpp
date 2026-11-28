#pragma once
#include <string>

enum SOURCE : unsigned short
{
    NWSPEDIA = 1,
    NSWITCHROMS = 1,
    UNKNOWN = 0
};

struct Url
{
    static constexpr auto NWSPEDIA = "https://nswpedia.io/";
    static constexpr auto NSWITCHROMS = "https://nswitchroms.net/";
};

namespace Web
{

auto GetHtml( SOURCE src, const std::string& search ) -> std::string;
auto GetIndex( SOURCE src ) -> std::string; // get the main page
auto writte_cache( SOURCE src, const std::string& search ) -> std::string;
auto search() -> void;

} // namespace Web
