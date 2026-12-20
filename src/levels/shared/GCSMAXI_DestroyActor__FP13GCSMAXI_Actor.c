/* GCSMAXI_DestroyActor__FP13GCSMAXI_Actor -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the current state's destroy callback, then each state's cleanup
 * callback in the mode table, then destroys the actor's animation context.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10D670.c.
 */

typedef struct GCSMAXI_Actor GCSMAXI_Actor;

typedef struct {
    int pad0;
    void (*cb4)(GCSMAXI_Actor *self);
    int pad8;
    void (*cbC)(GCSMAXI_Actor *self);
    char pad10[0xC];
} GCSMAXI_State;

typedef struct {
    GCSMAXI_State *states;
    int count;
} GCSMAXI_StateSet;

struct GCSMAXI_Actor {
    int pad0;
    int cur;                    /* 0x04 */
    char pad8[0x2CC];
    int *mode;                  /* 0x2D4 */
    char pad2D8[4];
    char animCtx[4];            /* 0x2DC */
};

extern GCSMAXI_StateSet D_L24_0025BB38[];
extern void LWANIM_ContextDestroy__FP14LWANIM_Context(void *ctx);

void GCSMAXI_DestroyActor__FP13GCSMAXI_Actor(GCSMAXI_Actor *self)
{
    GCSMAXI_State *s;
    GCSMAXI_State *end;
    GCSMAXI_StateSet *ss;
    GCSMAXI_State *st;
    void (*cb)(GCSMAXI_Actor *);

    st = D_L24_0025BB38[*self->mode].states + self->cur;
    cb = st->cbC;
    if (cb)
        cb(self);
    ss = &D_L24_0025BB38[*self->mode];
    s = ss->states;
    end = s + ss->count;
    for (; s != end; s++) {
        if (s->cb4)
            s->cb4(self);
    }
    LWANIM_ContextDestroy__FP14LWANIM_Context(self->animCtx);
}
