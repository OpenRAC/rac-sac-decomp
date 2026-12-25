/* SentryTurret02Shot_Init__FP4Moby -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the content of the shot in its state memory and clears its target
 * and sound. Reports success.
 */

typedef struct SentryTurret02ShotContent {
    int unk_00;
    const void *vtable;         /* 0x04 */
    unsigned int soundHandle;   /* 0x08 */
    unsigned char soundActive;  /* 0x0C */
} SentryTurret02ShotContent;

typedef struct Moby {
    char pad_00[0x58];
    SentryTurret02ShotContent *state; /* 0x58 */
    char pad_5C[0x14];
    int target;                 /* 0x70 */
} Moby;

extern const char _vt$25SentryTurret02ShotContent[];

static __inline__ SentryTurret02ShotContent *Construct(SentryTurret02ShotContent *mem)
{
    if (mem != 0)
        mem->vtable = _vt$25SentryTurret02ShotContent;
    return mem;
}

int SentryTurret02Shot_Init__FP4Moby(Moby *moby)
{
    SentryTurret02ShotContent *content = Construct(moby->state);

    moby->target = 0;
    content->soundActive = 0;
    content->soundHandle = 0;
    return 1;
}
