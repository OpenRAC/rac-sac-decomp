/* TargetController_Update__FP4Mobyf -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the candidate targets of every active entry, lets the controller
 * settle conflicts between them for a limited number of passes, and hands
 * each active entry the target chosen for it.
 */

typedef struct Moby Moby;

typedef struct {
    Moby *moby;
    float score;
} TargetCandidate;

typedef struct {
    TargetCandidate candidates[4];
    unsigned int count;
    unsigned int chosen;
    unsigned char field_28;
} TargetInfo;

typedef struct {
    void (*setTarget)(Moby *moby, Moby *target);
    unsigned int (*getCandidates)(Moby *moby, TargetCandidate *candidates, int max);
    int (*isActive)(Moby *moby);
} TEntryVTable;

typedef struct {
    Moby *moby;
    const TEntryVTable *vtable;
} TargetEntry;

struct Moby {
    char pad_00[0x58];
    TargetEntry *entries;
};

extern int TargetController_ChooseTargets__FP4MobyP10TargetInfo(Moby *self, TargetInfo *info);

void TargetController_Update__FP4Mobyf(Moby *self, float dt)
{
    TargetInfo info[16];
    TargetEntry *entries = self->entries;
    unsigned int i;
    unsigned int passes;
    int settled;
    int j;

    for (i = 0; i < 16; i++) {
        if (entries[i].moby == 0 || !entries[i].vtable->isActive(entries[i].moby)) {
            info[i].count = 0;
        } else {
            info[i].count = entries[i].vtable->getCandidates(entries[i].moby, info[i].candidates, 4);
            info[i].chosen = 0;
            info[i].field_28 = 0;
        }
    }

    passes = 0;
    do {
        settled = TargetController_ChooseTargets__FP4MobyP10TargetInfo(self, info);
        passes++;
    } while (!settled && passes < 40);

    for (j = 0; j < 16; j++) {
        Moby *target = 0;

        if (entries[j].moby != 0 && entries[j].vtable->isActive(entries[j].moby)) {
            if (info[j].chosen < info[j].count) {
                target = info[j].candidates[info[j].chosen].moby;
            }
            entries[j].vtable->setTarget(entries[j].moby, target);
        }
    }
}
