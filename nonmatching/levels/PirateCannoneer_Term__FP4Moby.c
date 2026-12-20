/* PirateCannoneer_Term__FP4Moby -- 140 bytes. LEVEL23.REL 0x0D2DD0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x36; 8 of 35 words differ.
 * Apart from the register choices in the loop, the function matches: the
 * attempt puts the info pointer in v0 where retail uses v1, and the
 * function pointers in v1 where retail uses v0 for the first and a2 for the
 * second call. Register allocation mismatch.
 *
 * Termination hook for a cannoneer object: runs both hooks of every child
 * in its child list (each adjusted by a per-child offset) until the list is
 * empty, then calls the checkpoint-respawn hook.
 *
 * Reopen with distinct function-pointer locals for the two hooks, each
 * taken from a fresh read of the child's info word as retail does. The
 * direct-expression form here puts the function pointers in v1 and v0
 * instead of v0 and a2, and the local-variable form in the sibling
 * functions fails the same way.
 */
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(void *moby);

struct PirateElemInfo {
    char pad_00[0x10];
    short adjust10;                       /* 0x10 */
    char pad_12[0x14 - 0x12];
    void (*fn14)(void *self, void *moby); /* 0x14 */
    char pad_18[0x20 - 0x18];
    short adjust20;                       /* 0x20 */
    char pad_22[0x24 - 0x22];
    void (*fn24)(void *self, void *moby); /* 0x24 */
};

struct PirateElem {
    char pad_00[0x08];
    struct PirateElemInfo *info;           /* 0x08 */
};

struct PirateData {
    char pad_00[0x28];
    struct PirateElem *list;               /* 0x28 */
};

struct PirateMoby {
    char pad_00[0x58];
    struct PirateData *data;               /* 0x58 */
};

void PirateCannoneer_Term__FP4Moby(struct PirateMoby *self)
{
    struct PirateData *d = self->data;
    struct PirateElem **listp = &d->list;
    struct PirateElem *e;

    while (*listp != 0) {
        e = *listp;
        e->info->fn24((char *)e + e->info->adjust20, self);
        e->info->fn14((char *)e + e->info->adjust10, self);
    }
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
