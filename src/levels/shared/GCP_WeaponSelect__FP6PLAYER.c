/* GCP_WeaponSelect__FP6PLAYER -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When one of the tested buttons is pressed and either the current state
 * allows firing or the player's flag at 0xAED is set, sets the weapon to 0x15.
 */

struct PLAYER;
struct GCP_State;

typedef struct GCP_StateVtbl {
    char pad_00[0x38];
    short canFireDelta;     /* 0x38 */
    short canFireIndex;     /* 0x3A */
    int (*canFire)(void *self, struct PLAYER *player);  /* 0x3C */
} GCP_StateVtbl;

typedef struct GCP_State {
    const GCP_StateVtbl *vtbl;
} GCP_State;

typedef struct PLAYER {
    char pad_000[0x94];
    unsigned int pressed;       /* 0x094 */
    char pad_098[0x2B0];
    int weapon;                 /* 0x348 */
    char pad_34C[0x68];
    int unk_3B4;
    char pad_3B8[0x735];
    unsigned char canAlwaysFire;    /* 0xAED */
    char pad_AEE[0x6];
    GCP_State *state;           /* 0xAF4 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;
} GlobalVars;

extern GlobalVars *pGV;

void GCP_WeaponSelect__FP6PLAYER(PLAYER *self)
{
    if (self->unk_3B4 == 0) {
        if ((self->pressed & 0x40) || (pGV->unk_42 != 0 && (self->pressed & 0x200)) || (self->pressed & 0x10)) {
            if (self->state->vtbl->canFire((char *)self->state + self->state->vtbl->canFireDelta, self)
                || self->canAlwaysFire) {
                self->weapon = 0x15;
            }
        }
    }
}
