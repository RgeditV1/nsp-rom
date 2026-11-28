#pragma once
#include "scrap.hpp"
#include <cstddef>
#include <string>
#include <unordered_set>

struct Game;

namespace Download
{

enum STATUS : unsigned short
{
    DOWNLOADING = 1,
    START = 1,
    PAUSE = 1, // Reserved to Gui
    STOP = 1,  // Reserved to Gui
    QUEU = 1,  // Reserved to Gui
    NONE = 0
};

// strict file supported
enum FILETYPE : unsigned short
{
    NSP = 1,
    XCI = 1,
    UPDATE = 1,
    DLC = 1,
    UNKNOWN = 0
};

auto start_download( const Game& game, const std::string& source = Url::NWSPEDIA ) -> void;
auto pause_download( const Game& game ) -> void;
auto stop_download( const Game& game ) -> void;
auto add_to_queu( const Game& game ) -> void;
auto show_game_info( const Game& game ) -> void;

} // namespace Download

using namespace Download;

struct Game
{
    std::string name = "N/A";
    std::string description = "N/A";
    std::unordered_set<std::string> tags;
    std::string url = "N/A";
    std::size_t size = 0UL;
    FILETYPE ftipe = FILETYPE::UNKNOWN;
    SOURCE source = SOURCE::UNKNOWN;
    STATUS status = STATUS::NONE;
};
