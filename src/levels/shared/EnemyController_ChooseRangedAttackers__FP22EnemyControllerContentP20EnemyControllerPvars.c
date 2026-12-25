/* EnemyController_ChooseRangedAttackers__FP22EnemyControllerContentP20EnemyControllerPvars -- 832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the enemies nearest to the target as ranged attackers, the next ones as
 * their reserve, and clears the marks of the others; those already chosen count as
 * a little nearer. The reserve ends at the smaller of its own limit and the number
 * of ranged attackers, not at the sum of the two limits, as in the retail code.
 * Two comparison functions for sorting follow; only the first is used here.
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

typedef struct PLAYER {
    char pad_000[0x1D4];
    float easedHeight;                      /* 0x1D4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int D_L01_000D2A18(const void *a, const void *b);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, void *pos);
extern void EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(EnemyControllerContent *self, EnemyControllerPvars *pvars, const VEC4 *pos);

static __inline__ const unsigned char *Min(const unsigned char *a, const unsigned char *b)
{
    return *a > *b ? b : a;
}

void EnemyController_ChooseRangedAttackers__FP22EnemyControllerContentP20EnemyControllerPvars(EnemyControllerContent *self, EnemyControllerPvars *pvars)
{
    VEC4 pos;
    Candidate candidates[12];
    unsigned int count = 0;
    unsigned int total;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(self->target, &pos);
    pos.y = g_pActivePlayer->easedHeight;
    total = pvars->maxRanged + pvars->maxRangedReserve;
    {
        unsigned int i;

        for (i = 0; i < 12; i++) {
            if (self->slots[i].flags & 0x20) {
                candidates[count].slot = i;
                candidates[count].distance = Distance(&self->slots[i].moby->pos, &pos);
                if (self->slots[i].flags & 0x40) {
                    candidates[count].distance -= 1.0f;
                }
                count++;
            }
        }
    }
    if (self->rangedAttackers > (unsigned int)pvars->maxRanged) {
        unsigned int limit, i, j, k;

        qsort(candidates, count, sizeof(Candidate), D_L01_000D2A18);
        for (i = 0; i < pvars->maxRanged; i++) {
            self->slots[candidates[i].slot].flags |= 0xC0;
        }
        limit = *Min(&pvars->maxRangedReserve, &self->rangedAttackers);
        for (j = pvars->maxRanged; j < limit; j++) {
            self->slots[candidates[j].slot].flags |= 0x40;
            self->slots[candidates[j].slot].flags &= ~0x80;
        }
        for (k = total; k < self->rangedAttackers; k++) {
            self->slots[candidates[k].slot].flags &= ~0xC0;
        }
    } else {
        int j;

        for (j = 0; j < self->rangedAttackers; j++) {
            self->slots[candidates[j].slot].flags |= 0xC0;
        }
    }
    EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(self, pvars, &pos);
}

/* Orders candidates by distance. */
int D_L01_000D2A18(const void *a, const void *b)
{
    float x = ((const Candidate *)a)->distance;
    float y = ((const Candidate *)b)->distance;

    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

/* Orders candidates by the size of their value, whatever its sign. */
int func_L01_0D2A50(const void *a, const void *b)
{
    float x = __builtin_fabsf(((const Candidate *)a)->distance);
    float y = __builtin_fabsf(((const Candidate *)b)->distance);

    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}
