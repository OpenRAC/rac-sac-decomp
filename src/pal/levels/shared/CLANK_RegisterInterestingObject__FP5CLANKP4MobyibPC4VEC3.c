/* CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3 -- 300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Notes an object Clank should look at, with its priority and position. An
 * exclusive one takes the slot of any other object of the same priority.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct InterestingObject {
    Moby *moby;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    int timer;                              /* 0x10 */
    int priority;                           /* 0x14 */
} InterestingObject;

typedef struct CLANK {
    char pad_000[0x101C];
    InterestingObject interesting[10];      /* 0x101C */
} CLANK;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(CLANK *self, Moby *moby, int priority, int exclusive, const VEC3 *pos)
{
    InterestingObject *objects = self->interesting;
    int i;
    int j;

    for (i = 0; i < 10; i++) {
        if (objects[i].timer > 0) {
            if (objects[i].moby == moby) {
                if (priority < objects[i].priority) {
                    return;
                }
                if (exclusive) {
                    objects[i].timer = 0;
                } else {
                    objects[i].timer = 25;
                    objects[i].priority = priority;
                    CopyVec3(&objects[i].pos, pos);
                    return;
                }
            } else if (exclusive && objects[i].priority == priority) {
                objects[i].timer = 25;
                objects[i].moby = moby;
                CopyVec3(&objects[i].pos, pos);
                for (j = i + 1; j < 10; j++) {
                    if (objects[j].moby == moby) {
                        objects[j].timer = 0;
                    }
                }
                return;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if (objects[i].timer <= 0) {
            objects[i].moby = moby;
            objects[i].timer = 25;
            objects[i].priority = priority;
            CopyVec3(&objects[i].pos, pos);
            return;
        }
    }
}
