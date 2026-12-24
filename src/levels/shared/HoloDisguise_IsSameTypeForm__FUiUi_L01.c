/* HoloDisguise_IsSameTypeForm__FUiUi -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the active player's disguise passes for the given object type and
 * form; a zero type or form matches anything, but not both.
 */

typedef struct TypeForm {
    unsigned int type;             /* 0x0 */
    unsigned int form;             /* 0x4 */
} TypeForm;

typedef struct DisguiseInfo {
    TypeForm matches[4];           /* 0x00 */
} DisguiseInfo;

typedef struct DisguiseState {
    DisguiseInfo *info;            /* 0x00 */
} DisguiseState;

typedef struct Moby {
    char pad_00[0x58];
    DisguiseState *state;          /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_0000[0x11E0];
    Moby *holoDisguise;            /* 0x11E0 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

int HoloDisguise_IsSameTypeForm__FUiUi(unsigned int type, unsigned int form)
{
    Moby *disguise;
    DisguiseState *state;
    unsigned int i;

    if (type == 0 && form == 0) {
        return 0;
    }
    disguise = g_pActivePlayer->holoDisguise;
    if (disguise != 0) {
        state = disguise->state;
        for (i = 0; i < 4; i++) {
            if ((type == 0 || state->info->matches[i].type == type) &&
                (form == 0 || state->info->matches[i].form == form)) {
                return 1;
            }
        }
    }
    return 0;
}
