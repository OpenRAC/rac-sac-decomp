/* EnemyWave_Start__FP4Mobyb -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an enemy wave on the owning moby, either the actual start or the random start,
 * and credits the owner's counter with the wave's value.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16F850.c.
 */

typedef struct EnemyWaveData {
    char pad000[0x68];
    unsigned char f68;      /* 0x68 */
} EnemyWaveData;

typedef struct EnemyWaveOwnerData {
    char pad000[0x188];
    int cnt;                /* 0x188 */
} EnemyWaveOwnerData;

typedef struct EnemyWaveOwner {
    char pad000[0x58];
    EnemyWaveOwnerData *data;   /* 0x58 */
} EnemyWaveOwner;

typedef struct EnemyWaveSub {
    char pad00[0xC];
    float f0C;              /* 0x0C */
    float f10;              /* 0x10 */
    EnemyWaveOwner *f14;    /* 0x14 */
} EnemyWaveSub;

typedef struct Moby {
    char pad00[0x45];
    unsigned char f45;      /* 0x45 */
    char pad46[0x54 - 0x46];
    EnemyWaveSub *sub;      /* 0x54 */
    EnemyWaveData *data;    /* 0x58 */
} Moby;

extern float fabsf(float x);
extern void EnemyWave_ActualStart__FP4Moby(Moby *self);
extern void EnemyWave_RandomStart__FP4Moby(Moby *self);

static inline int Tiny(float x)
{
    return fabsf(x) <= 9.999999747378752e-06f;
}

void EnemyWave_Start__FP4Mobyb(Moby *self, int a)
{
    EnemyWaveSub *s = self->sub;
    int hit = 0;
    EnemyWaveOwner *ow;

    if (a != 0 || s->f0C <= 0.0f) {
        if ((unsigned char)Tiny(s->f10)) {
            EnemyWave_ActualStart__FP4Moby(self);
        } else {
            EnemyWave_RandomStart__FP4Moby(self);
            hit = 1;
        }
    } else {
        self->f45 = 1;
        hit = 1;
    }
    ow = s->f14;
    if (hit && ow) {
        EnemyWaveData *sd = self->data;
        ow->data->cnt += sd->f68;
    }
}
