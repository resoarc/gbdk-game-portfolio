#pragma bank 60

#include <gb/gb.h>
#include <gb/hardware.h>
#include "puzzle_audio_runtime.h"

/* V017: music data/tempo are taken from the user-supplied puzzle_bgm_v002.c.
 * The original 108 BPM, 256-step CH1-CH4 arrangement is preserved.
 * Gameplay SFX temporarily steal CH4 (and CH1 for chain chimes), then the
 * sequencer restores those channels without blocking the game loop. */
#define HOLD 0u
#define REST 255u
#define STEPS 256u
#define TEMPO_ADD 216u
#define TEMPO_LIMIT 3584u

#define PUZZLE_SFX_NONE      0u
#define PUZZLE_SFX_PICK      1u
#define PUZZLE_SFX_SLIDE     2u
#define PUZZLE_SFX_DROP      3u
#define PUZZLE_SFX_LAND      4u
#define PUZZLE_SFX_LINE1     5u
#define PUZZLE_SFX_LINE2     6u
#define PUZZLE_SFX_LINE3     7u
#define PUZZLE_SFX_LINE4     8u
#define PUZZLE_SFX_RISE      9u
#define PUZZLE_SFX_GAMEOVER 10u

/* Keep the V016 WRAM symbol set stable. puzzle_bgm_tick is the low byte of
 * the tempo accumulator and puzzle_wave_loaded is reused as its high byte;
 * the uploaded song has exactly 256 steps, so puzzle_bgm_pos wraps naturally. */
static UINT8 puzzle_bgm_pos;
static UINT8 puzzle_bgm_tick;
static UINT8 puzzle_bgm_playing;
static UINT8 puzzle_wave_loaded;
static UINT8 puzzle_sfx_kind;
static UINT8 puzzle_sfx_tick;

static const UINT8 wave_pattern[16] = {
    0x01u,0x12u,0x34u,0x56u,0x78u,0x9Au,0xBCu,0xDEu,
    0xEDu,0xCBu,0xA9u,0x87u,0x65u,0x43u,0x21u,0x10u
};


static const UINT16 pulse_period[] = {
    0u, 547u, 711u, 856u, 986u, 1046u, 1155u, 1253u,
    1714u, 1732u, 1750u, 1783u, 1798u, 1825u, 1849u, 1860u,
    1881u, 1890u, 1899u, 1915u, 1923u, 1936u, 1949u, 1964u,
};

static const UINT16 wave_period[] = {
    0u, 1297u, 1379u, 1452u, 1517u, 1547u, 1602u, 1650u,
    1881u, 1890u, 1899u, 1915u, 1923u, 1936u, 1949u, 1954u,
    1964u, 1969u, 1974u, 1982u, 1985u, 1992u, 1998u, 2006u,
};

static const UINT8 song_ch1[] = {
    14u, 0u, 18u, 19u, 20u, 19u, 18u, 255u, 18u, 0u, 20u, 18u, 18u, 14u, 15u, 255u,
    16u, 0u, 19u, 20u, 22u, 21u, 19u, 255u, 13u, 0u, 16u, 18u, 19u, 18u, 16u, 255u,
    15u, 0u, 18u, 20u, 18u, 16u, 15u, 255u, 14u, 0u, 18u, 20u, 20u, 18u, 14u, 255u,
    15u, 0u, 18u, 20u, 22u, 20u, 18u, 255u, 14u, 0u, 17u, 19u, 21u, 19u, 17u, 255u,
    14u, 18u, 20u, 19u, 18u, 0u, 14u, 255u, 20u, 18u, 15u, 18u, 20u, 0u, 18u, 255u,
    19u, 16u, 14u, 16u, 19u, 0u, 22u, 255u, 21u, 19u, 16u, 18u, 19u, 0u, 16u, 255u,
    18u, 15u, 13u, 15u, 18u, 0u, 20u, 255u, 14u, 18u, 20u, 22u, 20u, 0u, 18u, 255u,
    18u, 20u, 22u, 20u, 17u, 19u, 21u, 19u, 20u, 19u, 18u, 14u, 18u, 0u, 255u, 255u,
    22u, 0u, 23u, 22u, 22u, 19u, 16u, 255u, 21u, 0u, 19u, 16u, 13u, 16u, 19u, 255u,
    20u, 0u, 22u, 20u, 20u, 18u, 16u, 255u, 19u, 0u, 16u, 14u, 16u, 19u, 21u, 255u,
    18u, 0u, 20u, 22u, 20u, 18u, 15u, 255u, 16u, 0u, 20u, 22u, 23u, 22u, 20u, 255u,
    15u, 0u, 18u, 20u, 21u, 20u, 18u, 255u, 14u, 0u, 17u, 19u, 21u, 22u, 19u, 255u,
    14u, 0u, 18u, 20u, 19u, 18u, 14u, 255u, 18u, 0u, 20u, 22u, 20u, 18u, 15u, 255u,
    16u, 0u, 19u, 22u, 22u, 19u, 16u, 255u, 13u, 0u, 16u, 19u, 19u, 16u, 13u, 255u,
    15u, 0u, 18u, 20u, 18u, 15u, 13u, 255u, 14u, 0u, 18u, 20u, 20u, 18u, 14u, 255u,
    18u, 20u, 22u, 20u, 17u, 19u, 21u, 19u, 20u, 0u, 18u, 14u, 18u, 0u, 255u, 255u,
};

static const UINT8 song_ch2[] = {
    255u, 255u, 255u, 14u, 255u, 14u, 255u, 255u, 255u, 255u, 255u, 12u, 255u, 10u, 255u, 255u,
    255u, 255u, 255u, 14u, 255u, 11u, 255u, 255u, 255u, 255u, 255u, 13u, 255u, 13u, 255u, 255u,
    255u, 255u, 255u, 10u, 255u, 12u, 255u, 255u, 255u, 255u, 255u, 14u, 255u, 12u, 255u, 255u,
    255u, 255u, 255u, 14u, 255u, 14u, 255u, 255u, 255u, 255u, 255u, 14u, 255u, 14u, 255u, 255u,
    255u, 12u, 255u, 14u, 255u, 255u, 255u, 255u, 255u, 12u, 255u, 12u, 255u, 255u, 255u, 255u,
    255u, 12u, 255u, 12u, 255u, 255u, 255u, 255u, 255u, 14u, 255u, 13u, 255u, 255u, 255u, 255u,
    255u, 10u, 255u, 10u, 255u, 255u, 255u, 255u, 255u, 12u, 255u, 12u, 255u, 255u, 255u, 255u,
    255u, 14u, 255u, 14u, 255u, 14u, 255u, 255u, 255u, 14u, 255u, 10u, 255u, 255u, 255u, 255u,
    255u, 255u, 255u, 12u, 255u, 14u, 255u, 255u, 255u, 255u, 255u, 11u, 255u, 11u, 255u, 255u,
    255u, 255u, 255u, 14u, 255u, 12u, 255u, 255u, 255u, 255u, 255u, 8u, 255u, 14u, 255u, 255u,
    255u, 255u, 255u, 12u, 255u, 12u, 255u, 255u, 255u, 255u, 255u, 12u, 255u, 12u, 255u, 255u,
    255u, 255u, 255u, 10u, 255u, 10u, 255u, 255u, 255u, 255u, 255u, 14u, 255u, 9u, 255u, 255u,
    255u, 255u, 255u, 14u, 255u, 12u, 255u, 255u, 255u, 255u, 255u, 12u, 255u, 12u, 255u, 255u,
    255u, 255u, 255u, 12u, 255u, 14u, 255u, 255u, 255u, 255u, 255u, 14u, 255u, 11u, 255u, 255u,
    255u, 255u, 255u, 10u, 255u, 10u, 255u, 255u, 255u, 255u, 255u, 14u, 255u, 12u, 255u, 255u,
    255u, 14u, 255u, 14u, 255u, 14u, 255u, 255u, 255u, 255u, 255u, 10u, 255u, 255u, 255u, 255u,
};

static const UINT8 song_ch3[] = {
    3u, 0u, 0u, 0u, 3u, 0u, 0u, 0u, 1u, 0u, 0u, 0u, 1u, 0u, 0u, 0u,
    5u, 0u, 0u, 0u, 5u, 0u, 0u, 0u, 2u, 0u, 0u, 0u, 6u, 0u, 0u, 0u,
    6u, 0u, 0u, 0u, 6u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 7u, 0u, 0u, 0u,
    1u, 0u, 0u, 0u, 1u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 4u, 0u, 0u, 0u,
    3u, 0u, 0u, 0u, 3u, 0u, 0u, 0u, 1u, 0u, 0u, 0u, 1u, 0u, 0u, 0u,
    5u, 0u, 0u, 0u, 5u, 0u, 0u, 0u, 2u, 0u, 0u, 0u, 6u, 0u, 0u, 0u,
    6u, 0u, 0u, 0u, 6u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 7u, 0u, 0u, 0u,
    1u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 3u, 0u, 0u, 0u, 7u, 0u, 0u, 0u,
    5u, 0u, 0u, 0u, 5u, 0u, 0u, 0u, 4u, 0u, 0u, 0u, 4u, 0u, 0u, 0u,
    3u, 0u, 0u, 0u, 3u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 4u, 0u, 0u, 0u,
    1u, 0u, 0u, 0u, 1u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 7u, 0u, 0u, 0u,
    6u, 0u, 0u, 0u, 6u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 4u, 0u, 0u, 0u,
    3u, 0u, 0u, 0u, 3u, 0u, 0u, 0u, 1u, 0u, 0u, 0u, 1u, 0u, 0u, 0u,
    5u, 0u, 0u, 0u, 5u, 0u, 0u, 0u, 2u, 0u, 0u, 0u, 6u, 0u, 0u, 0u,
    6u, 0u, 0u, 0u, 6u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 7u, 0u, 0u, 0u,
    1u, 0u, 0u, 0u, 7u, 0u, 0u, 0u, 3u, 0u, 0u, 0u, 7u, 0u, 0u, 0u,
};

static const UINT8 song_ch4[] = {
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 3u, 4u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 4u, 4u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 3u, 4u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 4u, 4u,
    1u, 0u, 3u, 0u, 2u, 0u, 3u, 0u, 1u, 0u, 3u, 0u, 2u, 0u, 3u, 0u,
    1u, 0u, 3u, 0u, 2u, 0u, 3u, 0u, 1u, 0u, 0u, 3u, 2u, 0u, 3u, 4u,
    1u, 0u, 3u, 0u, 2u, 0u, 3u, 0u, 1u, 0u, 3u, 0u, 2u, 0u, 3u, 0u,
    1u, 0u, 3u, 0u, 2u, 0u, 3u, 0u, 1u, 0u, 0u, 3u, 2u, 0u, 4u, 4u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 3u, 4u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u,
    1u, 0u, 0u, 3u, 2u, 0u, 0u, 3u, 1u, 0u, 0u, 3u, 2u, 0u, 4u, 4u,
};



static void bgm_off1(void) { NR12_REG = 0x00u; }
static void bgm_off2(void) { NR22_REG = 0x00u; }
static void bgm_off3(void) { NR32_REG = 0x00u; }
static void bgm_off4(void) { NR42_REG = 0x00u; }

static UINT8 puzzle_sfx_owns_ch1(void) {
    return (UINT8)(puzzle_sfx_kind >= PUZZLE_SFX_LINE1 && puzzle_sfx_kind <= PUZZLE_SFX_LINE4);
}

static void bgm_p1(UINT8 id) {
    UINT16 p;
    if (id == HOLD) return;
    if (id == REST) { bgm_off1(); return; }
    p = pulse_period[id];
    NR10_REG = 0x00u;
    NR11_REG = 0x40u;
    NR12_REG = 0x82u;
    NR13_REG = (UINT8)p;
    NR14_REG = (UINT8)(0x80u | ((p >> 8u) & 7u));
}

static void bgm_p2(UINT8 id) {
    UINT16 p;
    if (id == HOLD) return;
    if (id == REST) { bgm_off2(); return; }
    p = pulse_period[id];
    NR21_REG = 0x00u;
    NR22_REG = 0x42u;
    NR23_REG = (UINT8)p;
    NR24_REG = (UINT8)(0x80u | ((p >> 8u) & 7u));
}

static void bgm_p3(UINT8 id) {
    UINT16 p;
    if (id == HOLD) return;
    if (id == REST) { bgm_off3(); return; }
    p = wave_period[id];
    NR30_REG = 0x80u;
    NR31_REG = 0x00u;
    NR32_REG = 0x60u;
    NR33_REG = (UINT8)p;
    NR34_REG = (UINT8)(0x80u | ((p >> 8u) & 7u));
}

static void bgm_p4(UINT8 hit) {
    if (hit == 0u) { bgm_off4(); return; }
    NR41_REG = 0x00u;
    switch (hit) {
        case 1u: NR42_REG = 0x52u; NR43_REG = 0x54u; break;
        case 2u: NR42_REG = 0x42u; NR43_REG = 0x35u; break;
        case 3u: NR42_REG = 0x22u; NR43_REG = 0x17u; break;
        default: NR42_REG = 0x42u; NR43_REG = 0x27u; break;
    }
    NR44_REG = 0x80u;
}

static void puzzle_audio_music_step(UINT16 s) {
    if (!puzzle_sfx_owns_ch1()) bgm_p1(song_ch1[s]);
    bgm_p2(song_ch2[s]);
    bgm_p3(song_ch3[s]);
    if (puzzle_sfx_kind == PUZZLE_SFX_NONE) bgm_p4(song_ch4[s]);
}

static void puzzle_audio_restore_stolen_channels(UINT8 old_kind) {
    if (!puzzle_bgm_playing) return;
    if (old_kind >= PUZZLE_SFX_LINE1 && old_kind <= PUZZLE_SFX_LINE4) bgm_p1(song_ch1[puzzle_bgm_pos]);
    bgm_p4(song_ch4[puzzle_bgm_pos]);
}

static void puzzle_audio_noise(UINT8 envelope, UINT8 polynomial) {
    NR41_REG = 0x00u;
    NR42_REG = envelope;
    NR43_REG = polynomial;
    NR44_REG = 0x80u;
}

static void puzzle_audio_set_sfx(UINT8 kind) {
    /* Repeated DAS movement can request SLIDE every two frames. Do not restart
     * an already-fresh click; this avoids needless APU writes while holding. */
    if (kind == PUZZLE_SFX_SLIDE && puzzle_sfx_kind == PUZZLE_SFX_SLIDE && puzzle_sfx_tick < 2u) return;
    puzzle_sfx_kind = kind;
    puzzle_sfx_tick = 0u;
}

static void puzzle_audio_update_sfx(void) {
    UINT8 old_kind;

    if (puzzle_sfx_kind == PUZZLE_SFX_NONE) return;
    old_kind = puzzle_sfx_kind;

    if (puzzle_sfx_kind == PUZZLE_SFX_PICK) {
        if (puzzle_sfx_tick == 0u) puzzle_audio_noise(0x91u, 0x24u);
        if (puzzle_sfx_tick >= 3u) puzzle_sfx_kind = PUZZLE_SFX_NONE;
    } else if (puzzle_sfx_kind == PUZZLE_SFX_SLIDE) {
        if (puzzle_sfx_tick == 0u) puzzle_audio_noise(0x71u, 0x35u);
        if (puzzle_sfx_tick >= 2u) puzzle_sfx_kind = PUZZLE_SFX_NONE;
    } else if (puzzle_sfx_kind == PUZZLE_SFX_DROP) {
        if (puzzle_sfx_tick == 0u) puzzle_audio_noise(0xA2u, 0x45u);
        if (puzzle_sfx_tick == 3u) puzzle_audio_noise(0x82u, 0x54u);
        if (puzzle_sfx_tick >= 7u) puzzle_sfx_kind = PUZZLE_SFX_NONE;
    } else if (puzzle_sfx_kind == PUZZLE_SFX_LAND) {
        if (puzzle_sfx_tick == 0u) puzzle_audio_noise(0xC2u, 0x64u);
        if (puzzle_sfx_tick == 2u) puzzle_audio_noise(0x72u, 0x73u);
        if (puzzle_sfx_tick >= 6u) puzzle_sfx_kind = PUZZLE_SFX_NONE;
    } else if (puzzle_sfx_kind >= PUZZLE_SFX_LINE1 && puzzle_sfx_kind <= PUZZLE_SFX_LINE4) {
        UINT8 level;
        UINT8 note;
        UINT8 shift;

        level = (UINT8)(puzzle_sfx_kind - PUZZLE_SFX_LINE1 + 1u);
        shift = (UINT8)(4u - level);
        if (puzzle_sfx_tick == 0u) {
            note = (UINT8)(12u + level * 2u);
            if (note > 23u) note = 23u;
            bgm_p1(note);
            puzzle_audio_noise(0xF1u, (UINT8)((shift << 4u) | 0x03u));
        }
        if (puzzle_sfx_tick == 2u) {
            note = (UINT8)(14u + level * 2u);
            if (note > 23u) note = 23u;
            bgm_p1(note);
            if (shift > 0u) shift--;
            puzzle_audio_noise(0xD1u, (UINT8)((shift << 4u) | 0x02u));
        }
        if (puzzle_sfx_tick == 4u) {
            note = (UINT8)(16u + level * 2u);
            if (note > 23u) note = 23u;
            bgm_p1(note);
            puzzle_audio_noise(0xB1u, 0x01u);
        }
        if (puzzle_sfx_tick >= 6u) puzzle_sfx_kind = PUZZLE_SFX_NONE;
    } else if (puzzle_sfx_kind == PUZZLE_SFX_RISE) {
        if (puzzle_sfx_tick == 0u) puzzle_audio_noise(0xB2u, 0x66u);
        if (puzzle_sfx_tick == 3u) puzzle_audio_noise(0x82u, 0x55u);
        if (puzzle_sfx_tick >= 6u) puzzle_sfx_kind = PUZZLE_SFX_NONE;
    } else if (puzzle_sfx_kind == PUZZLE_SFX_GAMEOVER) {
        if (puzzle_sfx_tick == 0u) puzzle_audio_noise(0xF3u, 0x35u);
        if (puzzle_sfx_tick == 4u) puzzle_audio_noise(0xD3u, 0x46u);
        if (puzzle_sfx_tick == 8u) puzzle_audio_noise(0xB3u, 0x57u);
        if (puzzle_sfx_tick == 12u) puzzle_audio_noise(0x93u, 0x68u);
        if (puzzle_sfx_tick >= 17u) puzzle_sfx_kind = PUZZLE_SFX_NONE;
    }

    puzzle_sfx_tick++;
    if (old_kind != PUZZLE_SFX_NONE && puzzle_sfx_kind == PUZZLE_SFX_NONE) {
        puzzle_audio_restore_stolen_channels(old_kind);
    }
}

void puzzle_audio_start(void) BANKED {
    UINT8 i;
    NR52_REG = 0x80u;
    NR50_REG = 0x55u;
    NR51_REG = 0xFFu;
    NR30_REG = 0x00u;
    for (i = 0u; i < 16u; i++) AUD3WAVE[i] = wave_pattern[i];
    NR30_REG = 0x80u;
    puzzle_bgm_tick = 0u;
    puzzle_wave_loaded = 0u;
    puzzle_bgm_pos = 0u;
    puzzle_bgm_playing = 1u;
    puzzle_sfx_kind = PUZZLE_SFX_NONE;
    puzzle_sfx_tick = 0u;
    puzzle_audio_music_step(0u);
}

void puzzle_audio_stop(void) BANKED {
    puzzle_bgm_playing = 0u;
    puzzle_sfx_kind = PUZZLE_SFX_NONE;
    bgm_off1();
    bgm_off2();
    bgm_off3();
    bgm_off4();
}

void puzzle_audio_update(void) BANKED {
    UINT16 acc;

    if (puzzle_bgm_playing) {
        acc = (UINT16)(((UINT16)puzzle_wave_loaded << 8u) | puzzle_bgm_tick);
        acc = (UINT16)(acc + TEMPO_ADD);
        if (acc >= TEMPO_LIMIT) {
            acc = (UINT16)(acc - TEMPO_LIMIT);
            puzzle_bgm_pos++;
            puzzle_audio_music_step(puzzle_bgm_pos);
        }
        puzzle_bgm_tick = (UINT8)acc;
        puzzle_wave_loaded = (UINT8)(acc >> 8u);
    }
    puzzle_audio_update_sfx();
}

void puzzle_audio_sfx_pick(void) BANKED { puzzle_audio_set_sfx(PUZZLE_SFX_PICK); }
void puzzle_audio_sfx_slide(void) BANKED { puzzle_audio_set_sfx(PUZZLE_SFX_SLIDE); }
void puzzle_audio_sfx_drop(void) BANKED { puzzle_audio_set_sfx(PUZZLE_SFX_DROP); }
void puzzle_audio_sfx_land(void) BANKED { puzzle_audio_set_sfx(PUZZLE_SFX_LAND); }
void puzzle_audio_sfx_line(UINT8 chain) BANKED {
    UINT8 level;
    level = (chain > 4u) ? 4u : chain;
    if (level == 0u) level = 1u;
    puzzle_audio_set_sfx((UINT8)(PUZZLE_SFX_LINE1 + level - 1u));
}
void puzzle_audio_sfx_rise(void) BANKED { puzzle_audio_set_sfx(PUZZLE_SFX_RISE); }

void puzzle_audio_game_over(void) BANKED {
    puzzle_bgm_playing = 0u;
    bgm_off1();
    bgm_off2();
    bgm_off3();
    puzzle_audio_set_sfx(PUZZLE_SFX_GAMEOVER);
}
