/* PirateCannon_Term__FP4Moby -- 152 bytes. LEVEL23.REL 0x0D1AB8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xE; 6 of 38 words differ.
 * Everything matches except that the grid base address and the pool index
 * swap registers: the attempt builds the base in v1 and the index in v0
 * while retail does the opposite, so the multiply, add and the call
 * argument all differ. Register allocation mismatch.
 *
 * Termination hook for a cannon object: if its grid handle is valid it
 * removes the grid entry at the pool slot (grid base plus index times 0x68)
 * and invalidates the handle, then runs the checkpoint-respawn hook and
 * stops its positional sound if the sound handle is still valid.
 *
 * Reopen with the grid entry address computed at its use inside the handle
 * branch, or with the pool index read through a differently typed field,
 * since either can change the order in which the compiler names the base
 * and index temporaries.
 */
struct Moby;
struct WorldGrid;

typedef struct {
    char pad68[0x68];
} Pool;

extern Pool G_dynaGrid[];
extern unsigned int G_invalidSoundHandle;

extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(struct WorldGrid *grid, int index);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(struct Moby *self);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

struct PirateCannonData {
    unsigned short handle;                      /* 0x00 */
    char pad_02;                                /* 0x02 */
    unsigned char pool;                         /* 0x03 */
    char pad_04[0x9C - 0x04];
    unsigned int sound;                         /* 0x9C */
};

struct Moby {
    char pad_00[0x58];
    struct PirateCannonData *data;              /* 0x58 */
};

void PirateCannon_Term__FP4Moby(struct Moby *self)
{
    struct PirateCannonData *d = self->data;
    Pool *pool = &G_dynaGrid[(unsigned int)d->pool];

    if (d->handle != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi((struct WorldGrid *)pool, d->handle);
        d->handle = 0xFFFF;
    }
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    if (SOUND_IsHandleValid__FUi(d->sound)) {
        SOUND_StopPositionalSound__FUib(d->sound, 0);
        d->sound = G_invalidSoundHandle;
    }
}
