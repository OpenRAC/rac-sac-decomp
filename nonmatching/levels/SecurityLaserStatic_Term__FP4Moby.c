/* SecurityLaserStatic_Term__FP4Moby -- 148 bytes. LEVEL1.REL 0x0FD198 (6 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 5 of 37 words differ.
 * Retail keeps the grid kind byte in one register and the 0x68-byte element
 * size constant in another; the attempt swaps those two, so the load,
 * constant setup, multiply and following add use different registers.
 * Register allocation.
 *
 * Terminates a security laser static object: stops the beam when the mode
 * byte is 1, stops the positional sound and clears its handle if valid, and
 * releases the object's world-grid entry when its id is valid.
 *
 * Reopen with the index computed inline (no separate kind local or pool
 * pointer) or with the element size expressed through array indexing of a
 * properly sized grid type, which may change which value gets the earlier
 * register.
 */
struct Moby;
struct SecurityLaserBeam;

typedef struct {
    char pad68[0x68];
} Pool;

typedef struct {
    char pad_00[0x04];
    unsigned short id;                          /* 0x04 */
    char pad_06;                                /* 0x06 */
    unsigned char kind;                         /* 0x07 */
    char pad_08[0x0C - 0x08];
    char beam_0C[0x120 - 0x0C];                 /* 0x0C: beam block */
    unsigned int sound;                         /* 0x120 */
} SecurityLaserData;

struct Moby {
    char pad_00[0x46];
    unsigned char mode;                         /* 0x46 */
    char pad_47[0x58 - 0x47];
    SecurityLaserData *data;                    /* 0x58 */
};

extern Pool G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;

extern void SecurityLaserBeam_Stop__FP17SecurityLaserBeam(struct SecurityLaserBeam *beam);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(void *grid, int index);

void SecurityLaserStatic_Term__FP4Moby(struct Moby *self)
{
    SecurityLaserData *d = self->data;
    Pool *pool;
    unsigned int kind;

    if (self->mode == 1) {
        SecurityLaserBeam_Stop__FP17SecurityLaserBeam((struct SecurityLaserBeam *)(d->beam_0C));
    }
    if (SOUND_IsHandleValid__FUi(d->sound)) {
        SOUND_StopPositionalSound__FUib(d->sound, 1);
        d->sound = G_invalidSoundHandle;
    }
    kind = d->kind;
    pool = &G_dynaGrid[kind];
    if (d->id != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(pool, d->id);
        d->id = 0xFFFF;
    }
}
