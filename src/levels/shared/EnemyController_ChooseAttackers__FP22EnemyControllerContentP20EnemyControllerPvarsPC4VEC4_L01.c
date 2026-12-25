/* EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4 -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the enemies nearest to a position as attackers, up to the limit of the
 * controller; those already attacking count as a little nearer.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} Moby;

typedef struct EnemySlot {
    Moby *moby;                             /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;                   /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct EnemyControllerContent {
    EnemySlot slots[12];                    /* 0x000 */
    char pad_180[0xC];
    unsigned int target;                    /* 0x18C */
    char pad_190[4];
    unsigned char attackers;                /* 0x194 */
    unsigned char rangedAttackers;          /* 0x195 */
} EnemyControllerContent;

typedef struct EnemyControllerPvars {
    char pad_00[0x25];
    unsigned char maxAttackers;             /* 0x25 */
    unsigned char maxRanged;                /* 0x26 */
    unsigned char maxRangedReserve;         /* 0x27 */
} EnemyControllerPvars;

typedef struct Candidate {
    float distance;                         /* 0x00 */
    int slot;                               /* 0x04 */
} Candidate;

extern float sqrtf(float x);
extern void qsort(void *base, unsigned int count, unsigned int width, int (*compare)(const void *, const void *));

static __inline__ float Distance(const VEC4 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

extern int D_L01_000D2A18(const void *a, const void *b);
extern void EnemyController_RecomputeAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(EnemyControllerContent *self, EnemyControllerPvars *pvars, const VEC4 *pos);

void EnemyController_ChooseAttackers__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(EnemyControllerContent *self, EnemyControllerPvars *pvars, const VEC4 *pos)
{
    Candidate candidates[12];
    unsigned int limit = pvars->maxAttackers;
    unsigned int count = 0;

    {
        unsigned int i;

        for (i = 0; i < 12; i++) {
            if (self->slots[i].flags & 1) {
                candidates[count].slot = i;
                candidates[count].distance = Distance(&self->slots[i].moby->pos, pos);
                if (self->slots[i].flags & 2) {
                    candidates[count].distance -= 1.0f;
                }
                count++;
            }
        }
    }
    if (self->attackers > limit) {
        unsigned int i, j;

        qsort(candidates, count, sizeof(Candidate), D_L01_000D2A18);
        for (i = 0; i < limit; i++) {
            self->slots[candidates[i].slot].flags |= 2;
        }
        for (j = limit; j < self->attackers; j++) {
            self->slots[candidates[j].slot].flags &= ~2;
        }
    } else {
        int j;

        for (j = 0; j < self->attackers; j++) {
            self->slots[candidates[j].slot].flags |= 2;
        }
    }
    EnemyController_RecomputeAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(self, pvars, pos);
}
