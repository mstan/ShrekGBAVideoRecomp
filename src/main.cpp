#include "game_entry.h"
#ifndef GBARECOMP_BUILTIN_NAME
#define GBARECOMP_BUILTIN_NAME "Shrek Movie (USA)"
#endif

namespace {
void configure(gbarecomp::RunOptions& opts, bool mobile) {
    opts.present_in_place = false;
    opts.builtin_game_name = GBARECOMP_BUILTIN_NAME;
    opts.builtin_rom_sha1 = GBARECOMP_BUILTIN_SHA1;
    opts.builtin_rom_crc32 = GBARECOMP_BUILTIN_CRC32;
    opts.launcher_region = GBARECOMP_BUILTIN_REGION;
    opts.launcher_game_config = GBARECOMP_DEFAULT_GAME_CONFIG;
    opts.launcher_expose_widescreen = false;

    // Sharp integer prescaling is especially useful for GBA Video's already
    // heavily compressed bitmap frames. It is optional and can be toggled in
    // recomp-ui without changing emulation or the movie data.
    opts.launcher_expose_sharp_filter = true;
    opts.launcher_default_sharp_filter = true;
}

} // namespace

namespace gbarecomp {
GameEntry game_entry() { return {configure, nullptr}; }
}
