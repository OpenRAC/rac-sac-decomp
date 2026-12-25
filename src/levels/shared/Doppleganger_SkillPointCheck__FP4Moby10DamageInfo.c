/* Doppleganger_SkillPointCheck__FP4Moby10DamageInfo -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the skill point is active, remembers that a player disguised as this
 * doppleganger struck it, and counts the kill that follows such a strike.
 */

typedef struct SkillPointTempData {
    char pad_00[0x9];
    unsigned char disguisedKills; /* 0x09 */
    char pad_0A[0x3];
    unsigned char timer; /* 0x0D */
} SkillPointTempData;

typedef struct PLAYER {
    char pad_0000[0x11E0];
    unsigned int disguise; /* 0x11E0 */
} PLAYER;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id; /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms; /* 0x04 */
} MobyType;

typedef struct DopplegangerState {
    char pad_00[0xD8];
    unsigned char hitByDisguise; /* 0xD8 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type; /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    DopplegangerState *state; /* 0x58 */
} Moby;

typedef struct DamageInfo {
    int kind; /* 0x00 */
} DamageInfo;

extern SkillPointTempData g_skillPointTempData;
extern PLAYER *g_pActivePlayer;

extern int HoloDisguise_IsSameTypeForm__FUiUi(unsigned int disguise, unsigned int form);

void Doppleganger_SkillPointCheck__FP4Moby10DamageInfo(Moby *self, DamageInfo damage)
{
    DopplegangerState *state = self->state;

    if ((unsigned int)(g_skillPointTempData.timer - 1) < 63) {
        if (damage.kind == 1) {
            if (g_pActivePlayer->disguise != 0) {
                unsigned char same = HoloDisguise_IsSameTypeForm__FUiUi(0, self->type->forms[self->form].id);

                if (same) {
                    state->hitByDisguise = 1;
                }
            }
        } else if (damage.kind == 3 && state->hitByDisguise) {
            g_skillPointTempData.disguisedKills++;
        } else {
            state->hitByDisguise = 0;
        }
    }
}
