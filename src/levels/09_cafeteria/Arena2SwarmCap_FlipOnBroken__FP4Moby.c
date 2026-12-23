/* Arena2SwarmCap_FlipOnBroken__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finishes the bolt crank of a broken cap, lets the player go if he is still
 * turning it, and disables the bolt.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    struct CapParams *params; /* 0x54 */
    char pad_58[0xC];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct CapParams {
    Moby *bolt; /* 0x00 */
} CapParams;

typedef struct {
    char pad_00[0xAB6];
    short field_AB6; /* 0xAB6 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern void BoltCrankBolt_Completed__FP4Mobyb(Moby *bolt, int completed);
extern int RATCHET_IsBoltcranking__Fv(void);
extern Moby *RATCHET_GetBoltcrankingMoby__Fv(void);

void Arena2SwarmCap_FlipOnBroken__FP4Moby(Moby *self)
{
    CapParams *params = self->params;

    BoltCrankBolt_Completed__FP4Mobyb(params->bolt, 0);
    if (RATCHET_IsBoltcranking__Fv() && RATCHET_GetBoltcrankingMoby__Fv() == params->bolt) {
        g_pActivePlayer->field_AB6 = 0;
    }
    self->mode = 3;
    params->bolt->flags |= 0x20;
}
