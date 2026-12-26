/*
 * Copyright (c) 2019-2026 Kim Jørgensen
 *
 * This software is provided 'as-is', without any express or implied
 * warranty.  In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
 */

static u8 no_sd_basic(OPTIONS_STATE *state, OPTIONS_ELEMENT *element, u8 flags)
{
    dat_file.boot_type = DAT_BASIC;
    return CMD_WAIT_SYNC;
}

static u8 no_sd_dir(void *state)
{
    OPTIONS_STATE *options = build_options("No SD card",
        "Insert a FAT formatted SD card");
    options_add_text_block(options, "or send a PRG via USB");
    options_add_text_element(options, no_sd_basic, "Start BASIC");

    return handle_options();
}

static u8 no_sd_dir_up(void *state, bool root)
{
    return no_sd_dir(state);
}

// The options menu is active as soon as no_sd_dir has been called, so the
// remaining functions are never used
static const MENU no_sd_menu = {
    .dir = no_sd_dir,
    .dir_up = no_sd_dir_up
};

static bool no_sd_card_found(void)
{
    if (sd_card_mounted || !timer_elapsed())
    {
        return false;
    }

    bool found = mount_sd_card();
    timer_start_ms(750);
    return found;
}
