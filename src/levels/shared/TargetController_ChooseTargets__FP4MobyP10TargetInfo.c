/* TargetController_ChooseTargets__FP4MobyP10TargetInfo -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for two seekers that currently want the same target and moves the farther
 * one on to its next candidate. Returns 1 once no conflict is left, 0 after a change.
 */

typedef struct Moby Moby;

typedef struct TargetCandidate {
    Moby *target;                   /* 0x00 */
    float distance;                 /* 0x04 */
} TargetCandidate;

typedef struct TargetInfo {
    TargetCandidate candidates[4];  /* 0x00 */
    int count;                      /* 0x20 */
    int current;                    /* 0x24 */
    unsigned char exhausted;        /* 0x28 */
    char pad_29[3];
} TargetInfo;

static __inline__ void NextCandidate(TargetInfo *info)
{
    info->current++;
    if (info->current == info->count) {
        info->exhausted = 1;
        info->current = 0;
    }
}

int TargetController_ChooseTargets__FP4MobyP10TargetInfo(Moby *self, TargetInfo *infos)
{
    int i;
    int j;

    for (i = 0; i < 15; i++) {
        TargetInfo *info = &infos[i];

        if (info->count != 0 && !info->exhausted) {
            for (j = i + 1; j < 16; j++) {
                TargetInfo *other = &infos[j];

                if (other->count != 0 && !other->exhausted
                    && info->candidates[info->current].target == other->candidates[other->current].target
                    && (info->current != info->count - 1 || other->current != other->count - 1)) {
                    if (info->candidates[info->current].distance > other->candidates[other->current].distance) {
                        NextCandidate(info);
                    } else {
                        NextCandidate(other);
                    }
                    return 0;
                }
            }
        }
    }
    return 1;
}
