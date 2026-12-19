#pragma bank 9

#include "final_boss_balanced_pipe_organ_density_bgm.h"

#include <gb/gb.h>
#include <stdint.h>

#define FINAL_BOSS_BALANCED_PIPE_ORGAN_DENSITY_LEN 256u
#define FINAL_BOSS_BALANCED_PIPE_ORGAN_DENSITY_STEP_FRAMES 5u
#define FINAL_BOSS_BALANCED_BAR_STEPS 32u
#define FINAL_BOSS_BALANCED_SECOND_HALF_POS 128u

/*
 * Original final-boss BGM based on exact dadda / high strings / pipe organ base.
 *
 * Revision:
 * - keeps the sharper heavy bass from previous version.
 * - pipe organ density after bar 5 is reduced.
 * - bars 5-8 now stay around the same density as bars 3-4.
 * - drum-only part remains only in the first two bars.
 *
 * One bar is 32 steps:
 *   da-dda dadada da-dda dadada /
 *   da-dda dadada da-dda dadada
 *
 * This is an original composition.
 */

static const uint16_t pulse_freq_table[] = {
       0u,  263u,  363u,  547u,  631u,  786u,  856u,  923u, 1046u, 1102u,
    1812u, 1825u, 1837u, 1849u, 1860u, 1871u, 1881u, 1890u, 1899u, 1907u,
    1915u, 1923u, 1930u, 1936u, 1943u, 1954u,
};

static const uint16_t wave_freq_table[] = {
       0u, 1155u, 1205u, 1297u, 1339u, 1417u, 1452u, 1486u, 1547u, 1575u,
    1930u, 1936u, 1943u, 1949u, 1954u, 1959u, 1964u, 1969u, 1974u, 1978u,
    1982u, 1985u, 1989u, 1992u, 1995u, 2001u,
};

static const uint8_t balanced_organ_lead_seq[FINAL_BOSS_BALANCED_PIPE_ORGAN_DENSITY_LEN] = {
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     0,  0,  0,  0,  0,  0,  0,  0, 11,  0, 14, 17, 16,  0, 14, 13, 11, 10, 11,  0, 14, 13, 12, 11, 10,  0, 11, 14, 17, 16, 14, 13,
     0,  0,  0,  0,  0,  0,  0,  0, 12,  0, 16, 19, 18,  0, 16, 15, 14, 13, 14,  0, 17, 16, 15, 14, 12,  0, 14, 16, 19, 18, 16, 15,
     0,  0,  0,  0,  0,  0,  0,  0, 14,  0, 17, 21, 20,  0, 17, 16, 14, 13, 14,  0, 17, 16, 14, 13, 11,  0, 14, 17, 21, 20, 17, 16,
     0,  0,  0,  0,  0,  0,  0,  0, 17,  0, 16, 14, 13,  0, 14, 17, 19, 18, 16,  0, 15, 14, 13,  0, 14,  0, 17, 21, 20, 17, 16, 14,
     0,  0,  0,  0,  0,  0,  0,  0, 14,  0, 17, 21, 24,  0, 23, 21, 20, 21, 23,  0, 24, 23, 21, 20, 18,  0, 21, 24, 25, 24, 23, 21,
     0,  0,  0,  0,  0,  0,  0,  0, 15,  0, 18, 21, 23,  0, 24, 23, 21, 20, 21,  0, 23, 24, 25, 24, 23,  0, 21, 20, 18, 16, 15,  0,
};

static const uint8_t balanced_organ_chorus_seq[FINAL_BOSS_BALANCED_PIPE_ORGAN_DENSITY_LEN] = {
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,  0,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 18, 18, 18, 18, 18, 18, 18, 18, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 19, 19, 19, 19, 19, 19, 19, 19, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 21, 21, 21, 21, 21, 21, 21, 21, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 17, 17, 17, 17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18, 18,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 23, 23, 23, 23, 23, 23, 23, 23, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22,
     0,  0,  0,  0,  0,  0,  0,  0,  0,  0, 22, 22, 22, 22, 22, 22, 22, 22, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23,
};

static const uint8_t balanced_organ_bass_seq[FINAL_BOSS_BALANCED_PIPE_ORGAN_DENSITY_LEN] = {
     1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  3,  6,  3,  0,
     1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  3,  6,  3,  0,
     1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  1,  6,  6,  0,  1,  0,  6,  0,  3,  6,  3,  0,
     2,  0,  7,  0,  2,  7,  7,  0,  2,  0,  7,  0,  2,  7,  7,  0,  2,  0,  7,  0,  2,  7,  7,  0,  2,  0,  7,  0,  4,  7,  4,  0,
     3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  5,  8,  5,  0,
     3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  5,  8,  5,  0,
     3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  3,  8,  8,  0,  3,  0,  8,  0,  5,  8,  5,  0,
     4,  0,  9,  0,  4,  9,  9,  0,  4,  0,  9,  0,  4,  9,  9,  0,  4,  0,  9,  0,  4,  9,  9,  0,  4,  0,  9,  0,  6,  9,  6,  0,
};


static uint16_t song_pos = 0u;
static uint8_t song_tick = 0u;
static uint8_t song_playing = 0u;
static uint8_t ch3_loaded = 0u;
static uint8_t last_ch1_note = 255u;
static uint8_t last_ch2_note = 255u;

static void load_wave(void) {
    static const uint8_t wave_data[16] = {
        0xFFu,0xFEu,0xDCu,0xBAu,0x98u,0x76u,0x54u,0x32u,
        0x10u,0x01u,0x12u,0x34u,0x56u,0x78u,0x9Au,0xBCu
    };
    uint8_t i;
    NR30_REG = 0x00u;
    for (i = 0u; i != 16u; ++i) *((uint8_t *)0xFF30u + i) = wave_data[i];
    NR30_REG = 0x80u;
    ch3_loaded = 1u;
}

static void trigger_ch1_organ(uint16_t f, uint8_t section) {
    if (f == 0u) { NR12_REG = 0x00u; return; }
    NR10_REG = 0x00u;
    NR11_REG = 0x80u;
    NR12_REG = section ? 0xA2u : 0x92u;
    NR13_REG = (uint8_t)(f & 0xFFu);
    NR14_REG = (uint8_t)(0x80u | ((f >> 8u) & 0x07u));
}

static void trigger_ch2_strings(uint16_t f, uint8_t section) {
    if (f == 0u) { NR22_REG = 0x00u; return; }
    NR21_REG = 0xC0u;
    NR22_REG = section ? 0x52u : 0x42u;
    NR23_REG = (uint8_t)(f & 0xFFu);
    NR24_REG = (uint8_t)(0x80u | ((f >> 8u) & 0x07u));
}

static void set_ch3(uint16_t f, uint8_t retrigger, uint8_t section) {
    if (f == 0u) { NR30_REG = 0x00u; return; }
    if (!ch3_loaded) load_wave();
    NR31_REG = 0xC0u;
    NR32_REG = section ? 0x20u : 0x40u;
    NR33_REG = (uint8_t)(f & 0xFFu);
    NR34_REG = (uint8_t)((retrigger ? 0xC0u : 0x40u) | ((f >> 8u) & 0x07u));
}

static void trigger_heavy_drum(uint8_t kind, uint8_t section) {
    NR41_REG = 0x08u;

    if (kind == 4u) {
        NR42_REG = section ? 0x42u : 0x32u;
        NR43_REG = 0x22u;
    } else if (kind == 3u) {
        NR42_REG = section ? 0xA2u : 0x92u;
        NR43_REG = 0x33u;
    } else if (kind == 2u) {
        NR42_REG = section ? 0xA2u : 0x92u;
        NR43_REG = 0x43u;
    } else {
        NR42_REG = section ? 0xB1u : 0xA1u;
        NR43_REG = 0x53u;
    }

    NR44_REG = 0x80u;
}

static void play_step(uint16_t pos) {
    uint8_t beat = (uint8_t)(pos & 31u);
    uint8_t section = (pos >= FINAL_BOSS_BALANCED_SECOND_HALF_POS) ? 1u : 0u;
    uint8_t n1 = balanced_organ_lead_seq[pos];
    uint8_t n2 = balanced_organ_chorus_seq[pos];
    uint8_t retrigger_bass = 0u;

    if (n1 != last_ch1_note) {
        trigger_ch1_organ(pulse_freq_table[n1], section);
        last_ch1_note = n1;
    }
    if (n2 != last_ch2_note) {
        trigger_ch2_strings(pulse_freq_table[n2], section);
        last_ch2_note = n2;
    }

    if ((beat == 0u) || (beat == 2u) ||
        (beat == 4u) || (beat == 5u) || (beat == 6u) ||
        (beat == 8u) || (beat == 10u) ||
        (beat == 12u) || (beat == 13u) || (beat == 14u) ||
        (beat == 16u) || (beat == 18u) ||
        (beat == 20u) || (beat == 21u) || (beat == 22u) ||
        (beat == 24u) || (beat == 26u) ||
        (beat == 28u) || (beat == 29u) || (beat == 30u)) {
        retrigger_bass = 1u;
    }

    set_ch3(wave_freq_table[balanced_organ_bass_seq[pos]], retrigger_bass, section);

    if ((beat == 0u) || (beat == 4u) || (beat == 8u) || (beat == 12u) ||
        (beat == 16u) || (beat == 20u) || (beat == 24u) || (beat == 28u)) {
        trigger_heavy_drum(1u, section);
    } else if ((beat == 2u) ||
               (beat == 5u) || (beat == 6u) ||
               (beat == 10u) ||
               (beat == 13u) || (beat == 14u) ||
               (beat == 18u) ||
               (beat == 21u) || (beat == 22u) ||
               (beat == 26u) ||
               (beat == 29u) || (beat == 30u)) {
        trigger_heavy_drum(2u, section);
    } else if (section && ((beat == 1u) || (beat == 9u) || (beat == 17u) || (beat == 25u) || (beat == 31u))) {
        trigger_heavy_drum(4u, section);
    }
}

void final_boss_balanced_pipe_organ_density_bgm_init(void) BANKED {
    NR52_REG = 0x80u;
    NR50_REG = 0x77u;
    NR51_REG = 0xFFu;
    ch3_loaded = 0u;
    load_wave();
    song_pos = 0u;
    song_tick = 0u;
    song_playing = 1u;
    last_ch1_note = 255u;
    last_ch2_note = 255u;
    play_step(0u);
}

void final_boss_balanced_pipe_organ_density_bgm_update(void) BANKED {
    if (!song_playing) return;
    ++song_tick;
    if (song_tick >= FINAL_BOSS_BALANCED_PIPE_ORGAN_DENSITY_STEP_FRAMES) {
        song_tick = 0u;
        ++song_pos;
        if (song_pos >= FINAL_BOSS_BALANCED_PIPE_ORGAN_DENSITY_LEN) {
            song_pos = 0u;
            last_ch1_note = 255u;
            last_ch2_note = 255u;
        }
        play_step(song_pos);
    }
}

void final_boss_balanced_pipe_organ_density_bgm_stop(void) BANKED {
    song_playing = 0u;
    NR12_REG = 0x00u;
    NR22_REG = 0x00u;
    NR30_REG = 0x00u;
    NR42_REG = 0x00u;
}
