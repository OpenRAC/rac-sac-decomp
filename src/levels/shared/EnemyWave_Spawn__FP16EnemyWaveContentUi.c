/* EnemyWave_Spawn__FP16EnemyWaveContentUi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_16FB20.c (commit 3470a58cb).
 */

struct Obj {
    char pad_00[0x64];
    int flags;
};

struct EnemyWaveContent {
    struct Obj *objs[12];
    void (*handlers[12])(struct Obj *);
};

static inline void ClearFlag(struct Obj *o, int mask)
{
    o->flags = o->flags & ~mask;
}

void EnemyWave_Spawn__FP16EnemyWaveContentUi(struct EnemyWaveContent *content, unsigned int i)
{
    struct Obj *o = content->objs[i];

    ClearFlag(o, 0x10);
    ClearFlag(o, 0x20);
    ClearFlag(o, 0x400);
    if (content->handlers[i] != 0) {
        content->handlers[i](o);
    }
}
