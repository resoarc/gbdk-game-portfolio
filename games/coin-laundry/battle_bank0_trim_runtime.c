#pragma bank 43

#include <gb/gb.h>
#include "battle_bank0_trim_runtime.h"
#include "battle_data.h"
#include "sprites.h"
#include "audio.h"

BANKREF(battle_bank0_trim_runtime_bank)

static char b0trim_enemy_name_lines[3][24];
static char b0trim_msg_buffer[40];

static void b0trim_copy_text(const char *src) {
    UINT8 i;
    i = 0u;
    if (src != 0) {
        while (src[i] != '\0' && i < (UINT8)(sizeof(b0trim_msg_buffer) - 1u)) {
            b0trim_msg_buffer[i] = src[i];
            i++;
        }
    }
    b0trim_msg_buffer[i] = '\0';
}

UINT16 battle_b0trim_attack_damage(UINT16 attack, UINT16 defense) BANKED {
    INT16 damage;

    damage = (INT16)(attack * 2u);
    damage -= (INT16)defense;
    if (damage < 1) return 1u;
    return (UINT16)damage;
}

void battle_b0trim_copy_enemy_line(UINT8 line, const char *name, UINT8 count) BANKED {
    UINT8 i;
    UINT8 max;

    if (line >= 3u) return;
    i = 0u;
    max = (count >= 2u) ? 20u : 23u;
    while (name != 0 && name[i] != '\0' && i < max) {
        b0trim_enemy_name_lines[line][i] = name[i];
        i++;
    }
    if (count >= 2u && i < 21u) {
        b0trim_enemy_name_lines[line][i++] = 'x';
        b0trim_enemy_name_lines[line][i++] = (char)('0' + count);
    }
    b0trim_enemy_name_lines[line][i] = '\0';
}

const char *battle_b0trim_enemy_line(UINT8 line) BANKED {
    if (line >= 3u) line = 0u;
    return b0trim_enemy_name_lines[line];
}

const char *battle_b0trim_text(UINT8 id) BANKED {
    switch (id) {
    case BATTLE_B0TRIM_MSG_SELECT_TARGET:
        b0trim_copy_text("あいてを えらぶ");
        break;
    case BATTLE_B0TRIM_MSG_MAGIC:
        b0trim_copy_text("まほう!");
        break;
    case BATTLE_B0TRIM_MSG_SKILL:
        b0trim_copy_text("とくぎ!");
        break;
    case BATTLE_B0TRIM_MSG_SPARK:
        b0trim_copy_text("ひらめいた!");
        break;
    case BATTLE_B0TRIM_MSG_ATTACK:
        b0trim_copy_text("こうげき!");
        break;
    case BATTLE_B0TRIM_MSG_HEAL:
        b0trim_copy_text("かいふく!");
        break;
    case BATTLE_B0TRIM_MSG_MAGIC_SPARK:
        b0trim_copy_text("まほうを ひらめいた!");
        break;
    case BATTLE_B0TRIM_MSG_ITEM_USED:
        b0trim_copy_text("どうぐを つかった!");
        break;
    case BATTLE_B0TRIM_MSG_ENEMY_ATTACK:
        b0trim_copy_text("まものの こうげき!");
        break;
    case BATTLE_B0TRIM_MSG_DEFEND:
        b0trim_copy_text("ぼうぎょ!");
        break;
    default:
        b0trim_msg_buffer[0] = '\0';
        break;
    }
    return b0trim_msg_buffer;
}

void battle_b0trim_target_bg_origin(UINT8 slot, UINT8 enemy_count, const UINT8 *size_kinds, UINT8 *col, UINT8 *row) BANKED {
    UINT8 size_kind;

    size_kind = size_kinds[slot];
    if (size_kind == BATTLE_ENEMY_SIZE_S) {
        *col = (UINT8)(2u + (UINT8)(slot % 3u) * 6u);
        *row = (slot < 3u) ? BATTLE_ENEMY_BG_Y : (UINT8)(BATTLE_ENEMY_BG_Y + 3u);
        return;
    }
    if (size_kind == BATTLE_ENEMY_SIZE_L) {
        *col = 4u;
        *row = BATTLE_ENEMY_BG_Y;
        return;
    }

    if (enemy_count <= 1u) {
        *col = 8u;
    } else if (enemy_count == 2u) {
        *col = (slot == 0u) ? 4u : 12u;
    } else {
        if (slot == 0u) *col = 1u;
        else if (slot == 1u) *col = 8u;
        else *col = 15u;
    }
    *row = BATTLE_ENEMY_BG_Y;
}

/* rpg800: choose the dedicated dragon track without growing fixed Bank 0. */
UINT8 battle_b0trim_music_track(UINT8 force_boss, UINT8 palette_set) BANKED {
    if (palette_set == BATTLE_PALSET_DRAGON_L) return AUDIO_TRACK_DRAGON;
    return force_boss ? AUDIO_TRACK_BOSS_L : AUDIO_TRACK_BATTLE;
}
