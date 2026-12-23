/* Walloper_Term__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the Walloper away: removes its jump attack from the player, shows the
 * weapon hand again and frees the particles and shock bolts.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;

struct PLAYER {
    char pad_000[0x340];
    int (*jumpFire)(PLAYER *player, Moby *moby, unsigned int *state);   /* 0x340 */
};

typedef struct PAR_Group {
    char pad_00[0x14];
} PAR_Group;

typedef struct WalloperContent {
    PLAYER *player;             /* 0x00 */
    char pad_04[0x18];
    int unk_1C;                 /* 0x1C */
    int unk_20;                 /* 0x20 */
    char pad_24[0xB0];
    PAR_Group particles;        /* 0xD4 */
    int boltCount;              /* 0xE8 */
    unsigned int bolts[1];      /* 0xEC */
} WalloperContent;

struct Moby {
    char pad_00[0x58];
    WalloperContent *content;   /* 0x58 */
};

extern int Walloper_JumpFire__FP6PLAYERP4MobyPUi(PLAYER *player, Moby *moby, unsigned int *state);
extern void RATCHET_SetWeaponHandVisibility__FP7RATCHETb(PLAYER *player, int visible);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void ShockBoltData_Free__FUi(unsigned int handle);

void Walloper_Term__FP4Moby(Moby *self)
{
    WalloperContent *content = self->content;
    int i;

    content->unk_1C = 0;
    content->unk_20 = 0;
    if (content->player->jumpFire == Walloper_JumpFire__FP6PLAYERP4MobyPUi)
        content->player->jumpFire = 0;
    RATCHET_SetWeaponHandVisibility__FP7RATCHETb(content->player, 1);
    PAR_DestroyGroup__FP9PAR_Group(&content->particles);
    for (i = 0; i < content->boltCount; i++)
        ShockBoltData_Free__FUi(content->bolts[i]);
    content->boltCount = 0;
}
