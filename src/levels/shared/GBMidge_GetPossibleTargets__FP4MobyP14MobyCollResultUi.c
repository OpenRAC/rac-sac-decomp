/* GBMidge_GetPossibleTargets__FP4MobyP14MobyCollResultUi -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Collects the gadget bots in the target trigger that are alive and marked,
 * up to a maximum count, each with its squared distance from the midge. When
 * none is found it reports the trigger's own target and its planar distance.
 */

typedef struct MobyCollResult {
    char *moby;   /* 0x00 */
    float dist;   /* 0x04 */
} MobyCollResult;

typedef struct VEC3 {
    float x;      /* 0x00 */
    float y;      /* 0x04 */
    float z;      /* 0x08 */
} VEC3;

extern char *GadgetBot_GetType__Fv(void);
extern int GadgetBot_IsDead__FP4Moby(char *moby);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(char *trigger, VEC3 *point);

int GBMidge_GetPossibleTargets__FP4MobyP14MobyCollResultUi(char *self, MobyCollResult *result, unsigned int max)
{
    char *ctx;
    VEC3 *selfPos;
    MobyCollResult *cur;
    unsigned int i;
    int n;

    ctx = *(char **)(self + 0x54);
    selfPos = (VEC3 *)(self + 0x30);
    cur = result;
    n = 0;
    for (i = 0; i < *(unsigned int *)(GadgetBot_GetType__Fv() + 0x3C); ) {
        char *e = *(char **)(GadgetBot_GetType__Fv() + 0xC) + (i << 7);

        if (*(unsigned char *)(e + 0x64) & 1) {
            if (!GadgetBot_IsDead__FP4Moby(e)) {
                VEC3 *ep = (VEC3 *)(e + 0x30);

                if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(*(char **)(ctx + 0x40), ep)) {
                    float dx;
                    float dy;
                    float dz;

                    cur->moby = e;
                    n++;
                    dx = *(float *)(e + 0x30) - *(float *)(self + 0x30);
                    dy = ep->y - selfPos->y;
                    dz = ep->z - selfPos->z;
                    cur->dist = dx * dx + dy * dy + dz * dz;
                    cur++;
                    if (n >= max) {
                        break;
                    }
                }
            }
        }
        i++;
    }
    if (n != 0) {
        return n;
    }
    {
        char *tgt;
        float dx;
        float dz;

        result->moby = *(char **)(ctx + 0x3C);
        tgt = *(char **)(ctx + 0x3C);
        dx = *(float *)(tgt + 0x30) - *(float *)(self + 0x30);
        dz = *(float *)(tgt + 0x38) - *(float *)(self + 0x38);
        result->dist = dx * dx + dz * dz;
    }
    return 1;
}
