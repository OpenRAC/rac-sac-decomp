/* CanActivate__5Glide -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether Clank may start to glide: he owns the gadget, the glide
 * button is down, the wait time is over and he has not glided yet.
 */

typedef struct GlidePlayer {
    char pad_0000[0x94];
    unsigned int buttons;    /* 0x94 */
    char pad_0098[0x115B];
    unsigned char hasGlided; /* 0x11F3 */
} GlidePlayer;

typedef struct GlideMachine {
    char pad_00[0x10];
    GlidePlayer *player; /* 0x10 */
} GlideMachine;

typedef struct Glide {
    char pad_00[0x4];
    GlideMachine *machine; /* 0x4 */
    char pad_08[0x4];
    float cooldown;        /* 0xC */
} Glide;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42; /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);

int CanActivate__5Glide(Glide *self)
{
    GlidePlayer *player = self->machine->player;

    if (GADGET_PlayerHasGadget__FUi(0x20)
        && ((player->buttons & 0x80) || (pGV->field_42 && (player->buttons & 0x100)))
        && self->cooldown <= 0.0f
        && !player->hasGlided)
        return 1;
    return 0;
}
