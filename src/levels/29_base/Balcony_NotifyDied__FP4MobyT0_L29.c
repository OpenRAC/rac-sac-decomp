/* Balcony_NotifyDied__FP4MobyT0 -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells the balcony that one of its enemies died: the enemy is queued to come back in two
 * seconds, or destroyed if the balcony is falling or has fallen.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float right_w;                  /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float up_w;                     /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forward_w;                /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

struct MobyPtrCircularArray3;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void push_back__21MobyPtrCircularArray3P4Moby(struct MobyPtrCircularArray3 *self,
                                                     Moby *moby);

void Balcony_NotifyDied__FP4MobyT0(Moby *self, Moby *enemy)
{
    struct MobyPtrCircularArray3 *queue = self->state;

    if (self->mode == 2 || self->mode == 3) {
        MOBY_DestroyMoby__FP4MobybN21(enemy, 1, 1, 1);
    } else {
        enemy->timer = 2.0f;
        push_back__21MobyPtrCircularArray3P4Moby(queue, enemy);
    }
}
