/* PowerupAmmo_Init__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares an ammo pickup: clears its state and sets its mode, phase and distances.
 */

typedef unsigned int u32;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    void *state;                            /* 0x58 */
    char pad_5C[0xC];
    unsigned int unk_68;                    /* 0x68 */
    char pad_6C[0xA];
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
} Moby;

extern void *memset(void *dst, int value, u32 size);

int PowerupAmmo_Init__FP4Moby(Moby *self)
{
    self->mode = 0;
    self->phase = 3;
    memset(self->state, 0, 8);
    self->unk_68 = 0xFFFFFFFF;
    self->drawDistance = 0;
    self->updateDistance = 32;
    return 1;
}
