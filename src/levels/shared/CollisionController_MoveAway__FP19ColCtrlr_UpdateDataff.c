/* CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the (x, y) sample to the running average kept in the update data's
 * record, then marks the record's flags word.
 *
 * Adapted from rac-sac-decomp src/levels/shared/EnemyController_MoveAway__FP21EnemyCtrlr_UpdateDataff.c.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_16F1C8.c.
 */

typedef struct {
    char pad0[8];
    float a;
    float b;
    unsigned int flags;     /* 0x10 */
} ColCtrlr_Rec;

typedef struct {
    ColCtrlr_Rec *rec;
    char pad4[0x14];
    unsigned int count;     /* 0x18 */
} ColCtrlr_UpdateData;

static inline void Scale2(float *p, float k)
{
    p[0] *= k;
    p[1] *= k;
}

void CollisionController_MoveAway__FP19ColCtrlr_UpdateDataff(ColCtrlr_UpdateData *m, float x, float y)
{
    float k;

    k = (float)m->count;
    Scale2(&m->rec->a, k);
    m->rec->a += x;
    m->rec->b += y;
    m->count++;
    Scale2(&m->rec->a, 1.0f / (float)m->count);
    m->rec->flags |= 1;
}
