#pragma bank 13
#include "sunset_strings_adventure_field_bgm.h"

#include <gb/gb.h>
#include <stdint.h>

/*
 * rpg801: original "Kindred Horizon" field theme.
 *
 * The uploaded MIDI was used only for broad mood, tempo and orchestral arc.
 * Melody pitches/rhythm, E-minor/G-major chord progression, arpeggio shape,
 * bass line, percussion and 32-bar loop are newly composed for this project.
 *
 * 125 BPM, 4/4, 32 bars, about 61.4 seconds per loop.
 * CH1 lead, CH2 arpeggio/counterline, CH3 bass, CH4 soft travel drums.
 */
#define KINDRED_FIELD_LEN 512u
#define KINDRED_FIELD_TOTAL_BARS 32u
#define KINDRED_NOTE_COUNT 54u
#define KINDRED_REST 0u
#define KINDRED_HOLD 255u

static const uint16_t kindred_freq[KINDRED_NOTE_COUNT] = {
       0u,   44u,  157u,  263u,  363u,  457u,  547u,  631u,  711u,  786u,  856u,  923u,
     986u, 1046u, 1102u, 1155u, 1205u, 1253u, 1297u, 1339u, 1379u, 1417u, 1452u, 1486u,
    1517u, 1547u, 1575u, 1602u, 1627u, 1650u, 1673u, 1694u, 1714u, 1732u, 1750u, 1767u,
    1783u, 1798u, 1812u, 1825u, 1837u, 1849u, 1860u, 1871u, 1881u, 1890u, 1899u, 1907u,
    1915u, 1923u, 1930u, 1936u, 1943u, 1949u,
};

static const uint8_t kindred_lead[KINDRED_FIELD_LEN] = {
     29u, 255u, 255u, 255u,  36u, 255u,  32u, 255u,  31u, 255u,  29u, 255u,  27u, 255u,  24u, 255u,  25u, 255u,  29u, 255u,  32u, 255u,  36u, 255u,
     34u, 255u,  32u, 255u,  29u, 255u,  27u, 255u,  24u, 255u,  27u, 255u,  32u, 255u,  34u, 255u,  36u, 255u,  39u, 255u,  37u, 255u,  34u, 255u,
     31u, 255u,  34u, 255u,  39u, 255u,  37u, 255u,  34u, 255u,  31u, 255u,  29u, 255u,  28u, 255u,  29u, 255u,  32u, 255u,  36u, 255u,  41u, 255u,
     39u, 255u,  36u, 255u,  32u, 255u,  31u, 255u,  32u, 255u,  36u, 255u,  39u, 255u,  44u, 255u,  43u, 255u,  41u, 255u,  39u, 255u,  36u, 255u,
     41u, 255u,  39u, 255u,  36u, 255u,  34u, 255u,  32u, 255u,  34u, 255u,  36u, 255u,  39u, 255u,  43u, 255u,  41u, 255u,  39u, 255u,  34u, 255u,
     36u, 255u,  37u, 255u,  39u, 255u,  43u, 255u,  44u, 255u, 255u, 255u,  39u, 255u,  36u, 255u,  34u, 255u,  32u, 255u,  36u, 255u,  39u, 255u,
     43u, 255u,  39u, 255u,  34u, 255u,  31u, 255u,  29u, 255u,  31u, 255u,  34u, 255u,  39u, 255u,  41u, 255u,  36u, 255u,  32u, 255u,  29u, 255u,
     32u, 255u,  36u, 255u,  39u, 255u,  41u, 255u,  39u, 255u,  34u, 255u,  31u, 255u,  27u, 255u,  29u, 255u,  31u, 255u,  34u, 255u,  36u, 255u,
     37u, 255u,  41u, 255u,  44u, 255u,  48u, 255u,  46u, 255u,  44u, 255u,  41u, 255u,  39u, 255u,  36u, 255u,  39u, 255u,  41u, 255u,  44u, 255u,
     43u, 255u,  41u, 255u,  39u, 255u,  36u, 255u,  34u, 255u,  37u, 255u,  41u, 255u,  46u, 255u,  44u, 255u,  41u, 255u,  37u, 255u,  36u, 255u,
     31u, 255u,  36u, 255u,  40u, 255u,  43u, 255u,  41u, 255u,  40u, 255u,  36u, 255u,  31u, 255u,  36u, 255u,  41u, 255u,  44u, 255u,  48u, 255u,
     46u, 255u,  44u, 255u,  41u, 255u,  36u, 255u,  37u, 255u,  41u, 255u,  46u, 255u,  44u, 255u,  41u, 255u,  37u, 255u,  36u, 255u,  32u, 255u,
     39u, 255u,  44u, 255u,  48u, 255u,  46u, 255u,  44u, 255u,  39u, 255u,  36u, 255u,  34u, 255u,  34u, 255u,  39u, 255u,  43u, 255u,  46u, 255u,
     44u, 255u,  43u, 255u,  39u, 255u,  34u, 255u,  41u, 255u,  44u, 255u,  48u, 255u,  53u, 255u,  51u, 255u,  48u, 255u,  44u, 255u,  43u, 255u,
     46u, 255u,  44u, 255u,  41u, 255u,  37u, 255u,  39u, 255u,  41u, 255u,  44u, 255u,  46u, 255u,  48u, 255u,  44u, 255u,  39u, 255u,  36u, 255u,
     39u, 255u,  44u, 255u,  46u, 255u,  48u, 255u,  43u, 255u,  40u, 255u,  36u, 255u,  31u, 255u,  34u, 255u,  36u, 255u,  40u, 255u,  43u, 255u,
     41u, 255u, 255u, 255u,  36u, 255u,  32u, 255u,  29u, 255u,  32u, 255u,  36u, 255u,  39u, 255u,  37u, 255u, 255u, 255u,  32u, 255u,  29u, 255u,
     27u, 255u,  29u, 255u,  32u, 255u,  36u, 255u,  34u, 255u,  37u, 255u,  41u, 255u,  44u, 255u,  43u, 255u,  41u, 255u,  37u, 255u,  34u, 255u,
     36u, 255u,  40u, 255u,  43u, 255u,  46u, 255u,  44u, 255u,  43u, 255u,  40u, 255u,  36u, 255u,  44u, 255u,  48u, 255u,  53u, 255u,  51u, 255u,
     48u, 255u,  44u, 255u,  41u, 255u,  39u, 255u,  46u, 255u,  41u, 255u,  37u, 255u,  34u, 255u,  37u, 255u,  41u, 255u,  44u, 255u,  46u, 255u,
     43u, 255u,  46u, 255u,  51u, 255u,  49u, 255u,  46u, 255u,  43u, 255u,  41u, 255u,  39u, 255u,  36u, 255u,  40u, 255u,  43u, 255u,  48u, 255u,
     46u, 255u,  43u, 255u,  40u, 255u,  41u, 255u,
};

static const uint8_t kindred_harmony[KINDRED_FIELD_LEN] = {
     29u, 255u, 255u, 255u,  36u, 255u, 255u, 255u,  32u, 255u, 255u, 255u,  41u, 255u, 255u, 255u,  25u, 255u, 255u, 255u,  32u, 255u, 255u, 255u,
     29u, 255u, 255u, 255u,  36u, 255u, 255u, 255u,  20u, 255u, 255u, 255u,  27u, 255u, 255u, 255u,  24u, 255u, 255u, 255u,  32u, 255u, 255u, 255u,
     27u, 255u, 255u, 255u,  34u, 255u, 255u, 255u,  31u, 255u, 255u, 255u,  39u, 255u, 255u, 255u,  29u, 255u,  36u, 255u,  32u, 255u,  41u, 255u,
     32u, 255u,  36u, 255u,  29u, 255u,  36u, 255u,  20u, 255u,  27u, 255u,  24u, 255u,  32u, 255u,  24u, 255u,  27u, 255u,  20u, 255u,  27u, 255u,
     25u, 255u,  32u, 255u,  29u, 255u,  37u, 255u,  29u, 255u,  32u, 255u,  25u, 255u,  32u, 255u,  27u, 255u,  34u, 255u,  31u, 255u,  39u, 255u,
     31u, 255u,  34u, 255u,  27u, 255u,  34u, 255u,  20u, 255u,  27u, 255u,  24u, 255u,  32u, 255u,  24u, 255u,  27u, 255u,  20u, 255u,  27u, 255u,
     27u, 255u,  34u, 255u,  31u, 255u,  39u, 255u,  31u, 255u,  34u, 255u,  27u, 255u,  34u, 255u,  29u, 255u,  36u, 255u,  32u, 255u,  41u, 255u,
     32u, 255u,  36u, 255u,  29u, 255u,  36u, 255u,  27u, 255u,  34u, 255u,  31u, 255u,  39u, 255u,  31u, 255u,  34u, 255u,  27u, 255u,  34u, 255u,
     25u, 255u,  29u, 255u,  32u, 255u,  36u, 255u,  32u, 255u,  29u, 255u,  36u, 255u,  32u, 255u,  29u, 255u,  32u, 255u,  36u, 255u,  41u, 255u,
     36u, 255u,  32u, 255u,  41u, 255u,  36u, 255u,  22u, 255u,  25u, 255u,  29u, 255u,  34u, 255u,  29u, 255u,  25u, 255u,  34u, 255u,  29u, 255u,
     24u, 255u,  28u, 255u,  31u, 255u,  34u, 255u,  31u, 255u,  28u, 255u,  34u, 255u,  31u, 255u,  29u, 255u,  36u, 255u,  32u, 255u,  41u, 255u,
     32u, 255u,  36u, 255u,  41u, 255u,  36u, 255u,  25u, 255u,  32u, 255u,  29u, 255u,  37u, 255u,  29u, 255u,  32u, 255u,  37u, 255u,  32u, 255u,
     20u, 255u,  27u, 255u,  24u, 255u,  32u, 255u,  24u, 255u,  27u, 255u,  32u, 255u,  27u, 255u,  27u, 255u,  34u, 255u,  31u, 255u,  39u, 255u,
     31u, 255u,  34u, 255u,  39u, 255u,  34u, 255u,  29u, 255u,  36u, 255u,  32u, 255u,  41u, 255u,  32u, 255u,  36u, 255u,  41u, 255u,  36u, 255u,
     22u, 255u,  29u, 255u,  25u, 255u,  34u, 255u,  25u, 255u,  29u, 255u,  34u, 255u,  29u, 255u,  24u, 255u,  32u, 255u,  27u, 255u,  36u, 255u,
     27u, 255u,  32u, 255u,  36u, 255u,  32u, 255u,  24u, 255u,  31u, 255u,  28u, 255u,  34u, 255u,  28u, 255u,  31u, 255u,  34u, 255u,  31u, 255u,
     29u, 255u, 255u, 255u,  36u, 255u, 255u, 255u,  32u, 255u, 255u, 255u,  41u, 255u, 255u, 255u,  25u, 255u, 255u, 255u,  32u, 255u, 255u, 255u,
     29u, 255u, 255u, 255u,  36u, 255u, 255u, 255u,  22u, 255u, 255u, 255u,  29u, 255u, 255u, 255u,  25u, 255u, 255u, 255u,  34u, 255u, 255u, 255u,
     24u, 255u, 255u, 255u,  31u, 255u, 255u, 255u,  28u, 255u, 255u, 255u,  34u, 255u, 255u, 255u,  20u, 255u,  27u, 255u,  24u, 255u,  32u, 255u,
     24u, 255u,  27u, 255u,  32u, 255u,  27u, 255u,  22u, 255u,  29u, 255u,  25u, 255u,  34u, 255u,  25u, 255u,  29u, 255u,  34u, 255u,  29u, 255u,
     27u, 255u,  34u, 255u,  31u, 255u,  39u, 255u,  31u, 255u,  34u, 255u,  39u, 255u,  34u, 255u,  24u, 255u,  31u, 255u,  28u, 255u,  34u, 255u,
     28u, 255u,  31u, 255u,  34u, 255u,  31u, 255u,
};

static const uint8_t kindred_harmony_style[KINDRED_FIELD_LEN] = {
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,
      2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,
      2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   2u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,
      1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   1u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
      3u,   3u,   3u,   3u,   3u,   3u,   3u,   3u,
};

static const uint8_t kindred_bass[KINDRED_FIELD_LEN] = {
      5u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,  12u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,   1u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,
      8u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,   8u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,  15u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,
      3u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,  10u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,   5u, 255u, 255u, 255u,  12u, 255u, 255u, 255u,
     17u, 255u, 255u, 255u,  12u, 255u, 255u, 255u,   8u, 255u, 255u, 255u,  15u, 255u, 255u, 255u,  20u, 255u, 255u, 255u,  15u, 255u, 255u, 255u,
      1u, 255u, 255u, 255u,   8u, 255u, 255u, 255u,  13u, 255u, 255u, 255u,   8u, 255u, 255u, 255u,   3u, 255u, 255u, 255u,  10u, 255u, 255u, 255u,
     15u, 255u, 255u, 255u,  10u, 255u, 255u, 255u,   8u, 255u, 255u, 255u,  15u, 255u, 255u, 255u,  20u, 255u, 255u, 255u,  15u, 255u, 255u, 255u,
      3u, 255u, 255u, 255u,  10u, 255u, 255u, 255u,  15u, 255u, 255u, 255u,  10u, 255u, 255u, 255u,   5u, 255u, 255u, 255u,  12u, 255u, 255u, 255u,
     17u, 255u, 255u, 255u,  12u, 255u, 255u, 255u,   3u, 255u, 255u, 255u,  10u, 255u, 255u, 255u,  15u, 255u, 255u, 255u,  10u, 255u, 255u, 255u,
      1u, 255u,   8u, 255u,   5u, 255u,   8u, 255u,  13u, 255u,   8u, 255u,   5u, 255u,   8u, 255u,   5u, 255u,  12u, 255u,   8u, 255u,  12u, 255u,
     17u, 255u,  12u, 255u,   8u, 255u,  12u, 255u,  10u, 255u,  17u, 255u,  13u, 255u,  17u, 255u,  22u, 255u,  17u, 255u,  13u, 255u,  17u, 255u,
     12u, 255u,  19u, 255u,  16u, 255u,  19u, 255u,  24u, 255u,  19u, 255u,  16u, 255u,  19u, 255u,   5u, 255u,  12u, 255u,   8u, 255u,  12u, 255u,
     17u, 255u,  12u, 255u,   8u, 255u,  12u, 255u,   1u, 255u,   8u, 255u,   5u, 255u,   8u, 255u,  13u, 255u,   8u, 255u,   5u, 255u,   8u, 255u,
      8u, 255u,  15u, 255u,  12u, 255u,  15u, 255u,  20u, 255u,  15u, 255u,  12u, 255u,  15u, 255u,   3u, 255u,  10u, 255u,   7u, 255u,  10u, 255u,
     15u, 255u,  10u, 255u,   7u, 255u,  10u, 255u,   5u, 255u,  12u, 255u,   8u, 255u,  12u, 255u,  17u, 255u,  12u, 255u,   8u, 255u,  12u, 255u,
     10u, 255u,  17u, 255u,  13u, 255u,  17u, 255u,  22u, 255u,  17u, 255u,  13u, 255u,  17u, 255u,  12u, 255u,  20u, 255u,  15u, 255u,  20u, 255u,
     24u, 255u,  20u, 255u,  15u, 255u,  20u, 255u,  12u, 255u,  19u, 255u,  16u, 255u,  19u, 255u,  24u, 255u,  19u, 255u,  16u, 255u,  19u, 255u,
      5u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,  12u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,   1u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,
      8u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,  10u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,  17u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,
     12u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,  19u, 255u, 255u, 255u, 255u, 255u, 255u, 255u,   8u, 255u,  15u, 255u,  12u, 255u,  15u, 255u,
     20u, 255u,  15u, 255u,  12u, 255u,  15u, 255u,  10u, 255u,  17u, 255u,  13u, 255u,  17u, 255u,  22u, 255u,  17u, 255u,  13u, 255u,  17u, 255u,
      3u, 255u,  10u, 255u,   7u, 255u,  10u, 255u,  15u, 255u,  10u, 255u,   7u, 255u,  10u, 255u,  12u, 255u,  19u, 255u,  16u, 255u,  19u, 255u,
     24u, 255u,  19u, 255u,  16u, 255u,  19u, 255u,
};

static const uint8_t kindred_drums[KINDRED_FIELD_LEN] = {
      2u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   3u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   2u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,
      3u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   2u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   3u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,
      2u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   3u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   1u,   0u,
      2u,   0u,   1u,   2u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   2u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   2u,   3u,   0u,   1u,   0u,
      2u,   0u,   1u,   2u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   2u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   2u,   3u,   0u,   1u,   0u,
      2u,   0u,   1u,   2u,   3u,   0u,   1u,   0u,   2u,   0u,   1u,   2u,   3u,   1u,   3u,   4u,   4u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   4u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   1u,   3u,   4u,
      2u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   3u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   2u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,
      3u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   2u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   3u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,
      2u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   3u,   0u,   0u,   0u,   0u,   0u,   1u,   0u,   4u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,
      2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,   2u,   0u,   1u,   0u,   3u,   0u,   2u,   0u,
      2u,   0u,   1u,   0u,   3u,   1u,   3u,   4u,
};

static uint16_t kindred_pos;
static uint8_t kindred_tick;
static uint8_t kindred_duration_phase;
static uint8_t kindred_playing;
static uint8_t kindred_wave_loaded;
static uint8_t kindred_lead_active;
static uint8_t kindred_harmony_active;
static uint8_t kindred_bass_active;

static void kindred_load_wave(void) {
    static const uint8_t wave_data[16] = {
        0x89u,0xBCu,0xEFu,0xFEu,0xDBu,0x97u,0x53u,0x21u,
        0x12u,0x35u,0x79u,0xBDu,0xEFu,0xDCu,0x98u,0x54u
    };
    uint8_t i;
    NR30_REG = 0x00u;
    for (i = 0u; i != 16u; ++i) *((uint8_t *)0xFF30u + i) = wave_data[i];
    NR30_REG = 0x80u;
    kindred_wave_loaded = 1u;
}

static void kindred_lead_event(uint8_t event) {
    uint16_t f;
    if (event == KINDRED_HOLD) return;
    if (event == KINDRED_REST) { NR12_REG = 0x00u; kindred_lead_active = 0u; return; }
    f = kindred_freq[event];
    NR10_REG = 0x00u;
    NR11_REG = 0x80u;
    NR12_REG = 0x97u;
    NR13_REG = (uint8_t)(f & 0xFFu);
    NR14_REG = (uint8_t)(0x80u | ((f >> 8u) & 0x07u));
    kindred_lead_active = 1u;
}

static void kindred_harmony_event(uint8_t event, uint8_t style) {
    uint16_t f;
    if (event == KINDRED_HOLD) return;
    if (event == KINDRED_REST) { NR22_REG = 0x00u; kindred_harmony_active = 0u; return; }
    f = kindred_freq[event];
    NR21_REG = (style == 1u) ? 0x40u : ((style == 2u) ? 0x80u : 0xC0u);
    NR22_REG = (style == 1u) ? 0x54u : ((style == 2u) ? 0x64u : 0x73u);
    NR23_REG = (uint8_t)(f & 0xFFu);
    NR24_REG = (uint8_t)(0x80u | ((f >> 8u) & 0x07u));
    kindred_harmony_active = 1u;
}

static void kindred_bass_event(uint8_t event) {
    uint16_t f;
    if (event == KINDRED_HOLD) return;
    if (event == KINDRED_REST) { NR30_REG = 0x00u; kindred_bass_active = 0u; return; }
    if (!kindred_wave_loaded) kindred_load_wave();
    f = kindred_freq[event];
    NR30_REG = 0x80u;
    NR31_REG = 0xFFu;
    NR32_REG = 0x40u;
    NR33_REG = (uint8_t)(f & 0xFFu);
    NR34_REG = (uint8_t)(0x80u | ((f >> 8u) & 0x07u));
    kindred_bass_active = 1u;
}

static void kindred_drum_event(uint8_t event) {
    if (event == 0u) return;
    NR41_REG = 0x20u;
    if (event == 1u) { NR42_REG = 0x31u; NR43_REG = 0x25u; }
    else if (event == 2u) { NR42_REG = 0x73u; NR43_REG = 0x57u; }
    else if (event == 3u) { NR42_REG = 0x64u; NR43_REG = 0x36u; }
    else { NR42_REG = 0x82u; NR43_REG = 0x15u; }
    NR44_REG = 0x80u;
}

static void kindred_play_step(uint16_t pos) {
    kindred_lead_event(kindred_lead[pos]);
    kindred_harmony_event(kindred_harmony[pos], kindred_harmony_style[pos]);
    kindred_bass_event(kindred_bass[pos]);
    kindred_drum_event(kindred_drums[pos]);
}

void sunset_strings_adventure_field_bgm_init(void) BANKED {
    NR52_REG = 0x80u;
    NR50_REG = 0x66u;
    NR51_REG = 0xFFu;
    kindred_wave_loaded = 0u;
    kindred_load_wave();
    kindred_pos = 0u;
    kindred_tick = 0u;
    kindred_duration_phase = 0u;
    kindred_playing = 1u;
    kindred_lead_active = 0u;
    kindred_harmony_active = 0u;
    kindred_bass_active = 0u;
    kindred_play_step(0u);
}

void sunset_strings_adventure_field_bgm_update(void) BANKED {
    uint8_t frames;
    if (!kindred_playing) return;
    frames = (kindred_duration_phase == 4u) ? 8u : 7u;
    ++kindred_tick;
    if (kindred_tick < frames) return;
    kindred_tick = 0u;
    ++kindred_duration_phase;
    if (kindred_duration_phase >= 5u) kindred_duration_phase = 0u;
    ++kindred_pos;
    if (kindred_pos >= KINDRED_FIELD_LEN) kindred_pos = 0u;
    kindred_play_step(kindred_pos);
}

void sunset_strings_adventure_field_bgm_stop(void) BANKED {
    kindred_playing = 0u;
    kindred_lead_active = 0u;
    kindred_harmony_active = 0u;
    kindred_bass_active = 0u;
    NR12_REG = 0x00u;
    NR22_REG = 0x00u;
    NR30_REG = 0x00u;
    NR42_REG = 0x00u;
}
