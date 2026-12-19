#pragma bank 30
#include "slow_vast_sorrow_to_hope_prelude_bgm.h"

#include <gb/gb.h>
#include <stdint.h>

#define SLOW_VAST_SORROW_TO_HOPE_PRELUDE_LEN 384u
#define SLOW_VAST_SORROW_TO_HOPE_PRELUDE_STEP_FRAMES 14u
#define SLOW_VAST_WIDE_HORIZON_POS 64u
#define SLOW_VAST_GRAND_THEME_POS 128u
#define SLOW_VAST_HIGH_SPACE_POS 192u
#define SLOW_VAST_HOPE_TRANSITION_POS 256u
#define SLOW_VAST_FINAL_HOPE_POS 320u

/*
 * Original slow vast sorrow-to-hope prelude BGM for Game Boy / GBDK.
 *
 * Direction:
 * - slower than previous prelude
 * - wider sense of space
 * - starts sad, solemn, and low
 * - gradually opens into hopeful D major
 * - grand melody, sparse harp/bell harmony, deep drone bass
 * - soft shimmer instead of drums
 *
 * This is an original composition.
 * It does not use melodies from any existing game music.
 */

static const uint16_t pulse_freq_table[] = {
       0u,   44u,  263u,  547u,  711u,  856u,  923u, 1046u, 1155u, 1253u,
    1452u, 1486u, 1547u, 1602u, 1650u, 1673u, 1714u, 1750u, 1767u, 1798u,
    1825u, 1849u, 1860u, 1871u, 1881u, 1899u, 1907u, 1915u, 1923u, 1930u,
    1936u, 1949u, 1954u, 1959u,
};

static const uint16_t wave_freq_table[] = {
       0u, 1046u, 1155u, 1297u, 1379u, 1452u, 1486u, 1547u, 1602u, 1650u,
    1750u, 1767u, 1798u, 1825u, 1849u, 1860u, 1881u, 1899u, 1907u, 1923u,
    1936u, 1949u, 1954u, 1959u, 1964u, 1974u, 1978u, 1982u, 1985u, 1989u,
    1992u, 1998u, 2001u, 2004u,
};

static const uint8_t slow_vast_lead_seq[SLOW_VAST_SORROW_TO_HOPE_PRELUDE_LEN] = {
    13, 13, 13, 13, 13, 13, 13, 13, 15, 15, 15, 15, 14, 13, 10,  0, 10, 10, 10, 10, 12, 13, 15,  0, 14, 14, 14, 14, 13, 12, 10,  0,
    11, 11, 11, 11, 11, 11,  0, 12, 13, 13, 13, 13, 15, 14, 13,  0, 10, 10, 10, 10, 13, 13, 13, 13, 15, 15, 15, 15, 14, 13, 10,  0,
    13, 13, 13, 13, 15, 17, 19,  0, 18, 18, 18, 18, 18, 18, 17, 16, 16, 16, 16, 16, 17, 18, 20,  0, 19, 19, 19, 19, 18, 17, 16,  0,
    15, 15, 15, 15, 17, 17, 17, 17, 20, 20, 20, 20, 19, 18, 17,  0, 14, 14, 14, 14, 16, 16, 16, 16, 17, 17, 17, 17, 18, 17, 20,  0,
    20, 20, 20, 20, 20, 20,  0, 22, 25, 25, 25, 25, 24, 22, 21,  0, 18, 18, 18, 18, 20, 22, 25,  0, 24, 24, 24, 24, 22, 21, 20,  0,
    19, 19, 19, 19, 21, 21, 21, 21, 24, 24, 24, 24, 22, 21, 20,  0, 17, 17, 17, 17, 19, 19, 19, 19, 21, 21, 21, 21, 22, 21, 25,  0,
    20, 20, 20, 20, 22, 25, 30,  0, 28, 28, 28, 28, 26, 25, 24,  0, 22, 22, 22, 22, 24, 25, 28,  0, 30, 30, 30, 30, 28, 25, 22,  0,
    26, 26, 26, 26, 25, 25, 25, 25, 24, 24, 24, 24, 22, 21, 20,  0, 25, 25, 25, 25, 28, 30, 31,  0, 30, 30, 30, 30, 28, 26, 25,  0,
    20, 20, 20, 20, 23, 25, 30,  0, 29, 29, 29, 29, 27, 25, 24,  0, 24, 24, 24, 24, 25, 27, 30,  0, 31, 31, 31, 31, 30, 29, 27,  0,
    25, 25, 25, 25, 29, 29, 29, 29, 31, 31, 31, 31, 30, 29, 27,  0, 23, 23, 23, 23, 25, 25, 25, 25, 30, 30, 30, 30, 29, 27, 25,  0,
    30, 30, 30, 30, 30, 30,  0, 29, 27, 27, 27, 27, 25, 27, 30,  0, 31, 31, 31, 31, 33, 31, 30,  0, 29, 29, 29, 29, 27, 25, 23,  0,
    25, 25, 25, 25, 27, 29, 30,  0, 31, 31, 31, 31, 30, 29, 27,  0, 30, 30, 30, 30, 30, 30, 30, 30, 25, 25, 25, 25, 30, 30, 30, 30,
};

static const uint8_t slow_vast_harmony_seq[SLOW_VAST_SORROW_TO_HOPE_PRELUDE_LEN] = {
    13,  0,  0, 17,  0,  0, 20,  0, 17,  0,  0, 13,  0, 17,  0,  0, 15,  0,  0, 19,  0,  0, 22,  0, 19,  0,  0, 15,  0, 19,  0,  0,
    11,  0,  0, 15,  0,  0, 18,  0, 15,  0,  0, 11,  0, 15,  0,  0, 13,  0,  0, 17,  0,  0, 20,  0, 17,  0,  0, 13,  0, 17,  0,  0,
    13,  0,  0, 17,  0,  0, 20,  0, 17,  0,  0, 13,  0, 17,  0,  0, 16,  0,  0, 20,  0,  0, 24,  0, 20,  0,  0, 16,  0, 20,  0,  0,
    15,  0,  0, 19,  0,  0, 22,  0, 19,  0,  0, 15,  0, 19,  0,  0, 17,  0,  0, 21,  0,  0, 25,  0, 21,  0,  0, 17,  0, 21,  0,  0,
    20,  0, 25,  0, 30,  0, 25,  0, 32,  0, 30,  0, 25,  0,  0,  0, 18,  0, 22,  0, 26,  0, 22,  0, 30,  0, 26,  0, 22,  0,  0,  0,
    19,  0, 24,  0, 28,  0, 24,  0, 31,  0, 28,  0, 24,  0,  0,  0, 17,  0, 21,  0, 25,  0, 21,  0, 28,  0, 25,  0, 21,  0,  0,  0,
    20,  0, 25,  0, 30,  0, 25,  0, 32,  0, 30,  0, 25,  0,  0,  0, 22,  0, 28,  0, 32,  0, 28,  0, 25,  0, 32,  0, 28,  0,  0,  0,
    18,  0, 22,  0, 26,  0, 22,  0, 30,  0, 26,  0, 22,  0,  0,  0, 17,  0, 21,  0, 25,  0, 21,  0, 28,  0, 25,  0, 21,  0,  0,  0,
    20,  0, 25, 30,  0, 33,  0, 30, 25,  0, 20,  0, 25, 30,  0,  0, 16,  0, 20, 24,  0, 27,  0, 24, 20,  0, 16,  0, 20, 24,  0,  0,
    17,  0, 21, 25,  0, 29,  0, 25, 21,  0, 17,  0, 21, 25,  0,  0, 20,  0, 25, 30,  0, 33,  0, 30, 25,  0, 20,  0, 25, 30,  0,  0,
    20,  0, 25, 30,  0, 33,  0, 30, 25,  0, 20,  0, 25, 30,  0,  0, 21,  0, 27, 31,  0, 33,  0, 31, 27,  0, 21,  0, 27, 31,  0,  0,
    17,  0, 21, 25,  0, 29,  0, 25, 21,  0, 17,  0, 21, 25,  0,  0, 20,  0, 25, 30,  0, 33,  0, 30, 25,  0, 20,  0, 25, 30,  0,  0,
};

static const uint8_t slow_vast_bass_seq[SLOW_VAST_SORROW_TO_HOPE_PRELUDE_LEN] = {
     2,  0,  0,  0,  5,  0,  0,  0,  2,  0,  0,  0,  5,  0,  2,  0,  3,  0,  0,  0,  7,  0,  0,  0,  3,  0,  0,  0,  7,  0,  3,  0,
     6,  0,  0,  0,  3,  0,  0,  0,  6,  0,  0,  0,  3,  0,  6,  0,  2,  0,  0,  0,  5,  0,  0,  0,  2,  0,  0,  0,  5,  0,  2,  0,
     2,  0,  0,  0,  5,  0,  0,  0,  2,  0,  0,  0,  5,  0,  2,  0,  4,  0,  0,  0,  8,  0,  0,  0,  4,  0,  0,  0,  8,  0,  4,  0,
     3,  0,  0,  0,  7,  0,  0,  0,  3,  0,  0,  0,  7,  0,  3,  0,  5,  0,  0,  0,  9,  0,  0,  0,  5,  0,  0,  0,  9,  0,  5,  0,
     2,  0,  0,  0,  5,  0,  0,  0,  2,  0,  0,  0,  5,  0,  2,  0,  6,  0,  0,  0,  3,  0,  0,  0,  6,  0,  0,  0,  3,  0,  6,  0,
     1,  0,  0,  0,  4,  0,  0,  0,  1,  0,  0,  0,  4,  0,  1,  0,  5,  0,  0,  0,  9,  0,  0,  0,  5,  0,  0,  0,  9,  0,  5,  0,
     2,  0,  0,  0,  5,  0,  0,  0,  2,  0,  0,  0,  5,  0,  2,  0,  3,  0,  0,  0,  7,  0,  0,  0,  3,  0,  0,  0,  7,  0,  3,  0,
     6,  0,  0,  0,  3,  0,  0,  0,  6,  0,  0,  0,  3,  0,  6,  0,  5,  0,  0,  0,  9,  0,  0,  0,  5,  0,  0,  0,  9,  0,  5,  0,
     2,  0,  0,  5,  0,  0,  2,  0,  5,  0,  0,  2,  0,  5,  2,  0,  4,  0,  0,  8,  0,  0,  4,  0,  8,  0,  0,  4,  0,  8,  4,  0,
     5,  0,  0,  9,  0,  0,  5,  0,  9,  0,  0,  5,  0,  9,  5,  0,  2,  0,  0,  5,  0,  0,  2,  0,  5,  0,  0,  2,  0,  5,  2,  0,
     2,  0,  0,  5,  0,  0,  2,  0,  5,  0,  0,  2,  0,  5,  2,  0,  4,  0,  0,  8,  0,  0,  4,  0,  8,  0,  0,  4,  0,  8,  4,  0,
     5,  0,  0,  9,  0,  0,  5,  0,  9,  0,  0,  5,  0,  9,  5,  0,  2,  0,  0,  5,  0,  0,  2,  0,  5,  0,  0,  2,  0,  5,  2,  0,
};


static uint16_t song_pos = 0u;
static uint8_t song_tick = 0u;
static uint8_t song_playing = 0u;
static uint8_t ch3_loaded = 0u;
static uint8_t last_lead_note = 255u;
static uint8_t last_harmony_note = 255u;

static void load_wave(void) {
    static const uint8_t wave_data[16] = {
        0x8Bu,0xBDu,0xEFu,0xFEu,0xDBu,0x86u,0x31u,0x00u,
        0x00u,0x13u,0x68u,0xBDu,0xFFu,0xECu,0x97u,0x42u
    };
    uint8_t i;
    NR30_REG = 0x00u;
    for (i = 0u; i != 16u; ++i) {
        *((uint8_t *)0xFF30u + i) = wave_data[i];
    }
    NR30_REG = 0x80u;
    ch3_loaded = 1u;
}

static void trigger_ch1(uint16_t f, uint8_t section) {
    if (f == 0u) { NR12_REG = 0x00u; return; }
    NR10_REG = 0x00u;
    NR11_REG = 0x80u;
    NR12_REG = (section < 2u) ? 0x54u : ((section >= 4u) ? 0x74u : 0x64u);
    NR13_REG = (uint8_t)(f & 0xFFu);
    NR14_REG = (uint8_t)(0x80u | ((f >> 8u) & 0x07u));
}

static void trigger_ch2(uint16_t f, uint8_t section) {
    if (f == 0u) { NR22_REG = 0x00u; return; }
    NR21_REG = 0x40u;
    NR22_REG = (section >= 4u) ? 0x53u : 0x42u;
    NR23_REG = (uint8_t)(f & 0xFFu);
    NR24_REG = (uint8_t)(0x80u | ((f >> 8u) & 0x07u));
}

static void set_ch3(uint16_t f, uint8_t retrigger) {
    if (f == 0u) { NR30_REG = 0x00u; return; }
    if (!ch3_loaded) load_wave();
    NR31_REG = 0xFFu;
    NR32_REG = 0x60u;
    NR33_REG = (uint8_t)(f & 0xFFu);
    NR34_REG = (uint8_t)((retrigger ? 0x80u : 0x00u) | ((f >> 8u) & 0x07u));
}

static void trigger_shimmer(uint8_t strong) {
    NR41_REG = 0x18u;
    NR42_REG = strong ? 0x21u : 0x11u;
    NR43_REG = strong ? 0x67u : 0x77u;
    NR44_REG = 0x80u;
}

static void play_step(uint16_t pos) {
    uint8_t beat = (uint8_t)(pos & 15u);
    uint8_t section = 0u;
    uint8_t lead_note = slow_vast_lead_seq[pos];
    uint8_t harmony_note = slow_vast_harmony_seq[pos];

    if ((pos >= SLOW_VAST_WIDE_HORIZON_POS) && (pos < SLOW_VAST_GRAND_THEME_POS)) section = 1u;
    else if ((pos >= SLOW_VAST_GRAND_THEME_POS) && (pos < SLOW_VAST_HIGH_SPACE_POS)) section = 2u;
    else if ((pos >= SLOW_VAST_HIGH_SPACE_POS) && (pos < SLOW_VAST_HOPE_TRANSITION_POS)) section = 3u;
    else if ((pos >= SLOW_VAST_HOPE_TRANSITION_POS) && (pos < SLOW_VAST_FINAL_HOPE_POS)) section = 4u;
    else if (pos >= SLOW_VAST_FINAL_HOPE_POS) section = 5u;

    if (lead_note != last_lead_note) {
        trigger_ch1(pulse_freq_table[lead_note], section);
        last_lead_note = lead_note;
    }
    if (harmony_note != last_harmony_note) {
        trigger_ch2(pulse_freq_table[harmony_note], section);
        last_harmony_note = harmony_note;
    }

    set_ch3(wave_freq_table[slow_vast_bass_seq[pos]], ((beat == 0u) || (beat == 8u) || ((section >= 4u) && ((beat == 4u) || (beat == 12u)))));

    if ((beat == 0u) || (beat == 8u)) trigger_shimmer(1u);
    else if ((beat == 6u) || (beat == 14u)) trigger_shimmer(0u);
}

static void slow_vast_sorrow_to_hope_prelude_bgm_init_local(void) {
    NR52_REG = 0x80u;
    NR50_REG = 0x77u;
    NR51_REG = 0xFFu;
    ch3_loaded = 0u;
    load_wave();
    song_pos = 0u;
    song_tick = 0u;
    song_playing = 1u;
    last_lead_note = 255u;
    last_harmony_note = 255u;
    play_step(0u);
}

static void slow_vast_sorrow_to_hope_prelude_bgm_update_local(void) {
    if (!song_playing) return;
    ++song_tick;
    if (song_tick >= SLOW_VAST_SORROW_TO_HOPE_PRELUDE_STEP_FRAMES) {
        song_tick = 0u;
        ++song_pos;
        if (song_pos >= SLOW_VAST_SORROW_TO_HOPE_PRELUDE_LEN) {
            song_pos = 0u;
            last_lead_note = 255u;
            last_harmony_note = 255u;
        }
        play_step(song_pos);
    }
}

static void slow_vast_sorrow_to_hope_prelude_bgm_stop_local(void) {
    song_playing = 0u;
    NR12_REG = 0x00u;
    NR22_REG = 0x00u;
    NR30_REG = 0x00u;
    NR42_REG = 0x00u;
}


/*
 * round41.14.2:
 * Single BANKED entry point.  Having init/update/stop all public BANKED
 * functions cost multiple HOME far-call trampolines and pushed Bank0 over by
 * one byte.  This keeps only one public far-call target.
 */
void slow_vast_sorrow_to_hope_prelude_bgm_control(UINT8 cmd) BANKED {
    if (cmd == SLOW_VAST_PRELUDE_CMD_INIT) {
        slow_vast_sorrow_to_hope_prelude_bgm_init_local();
        return;
    }
    if (cmd == SLOW_VAST_PRELUDE_CMD_UPDATE) {
        slow_vast_sorrow_to_hope_prelude_bgm_update_local();
        return;
    }
    slow_vast_sorrow_to_hope_prelude_bgm_stop_local();
}
