/* GCSCORVETTE_DestroyActor__FP17GCSCORVETTE_Actor -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the destroy handler of the actor's own slot for its kind, then every
 * handler registered for that kind, then tears down the actor's animation
 * context and clears the global flag byte.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_105610.c.
 */

struct GCSCorvetteActor;
typedef void (*Fn)(struct GCSCorvetteActor *o);

typedef struct En {
    char pad0[4];                   /* 0x00 */
    Fn f4;                          /* 0x04 */
    char pad8[4];                   /* 0x08 */
    Fn fC;                          /* 0x0C */
    char pad10[0xC];                /* 0x10 */
} En;                               /* size 0x1C */

typedef struct Tb {
    En *p;
    int n;
} Tb;

typedef struct K {
    int kind;
} K;

typedef struct GCSCorvetteActor {
    char pad_00[4];                 /* 0x00 */
    int idx;                        /* 0x04 */
    char pad_08[0x428];             /* 0x08 */
    K *k430;                        /* 0x430 */
    char pad_434[4];                /* 0x434 */
    char a438[0x14C];               /* 0x438 */
} GCSCorvetteActor;

typedef struct G {
    char pad0[0x1C];
    char b;
} G;

extern Tb D_L24_0025B6B0[];
extern G g_gcs;
extern void LWANIM_ContextDestroy__FP14LWANIM_Context(void *ctx);

void GCSCORVETTE_DestroyActor__FP17GCSCORVETTE_Actor(GCSCorvetteActor *o)
{
    En *e;
    En *end;
    Fn f;

    {
        En *c = D_L24_0025B6B0[o->k430->kind].p + o->idx;
        f = c->fC;
    }
    if (f != 0)
        f(o);
    {
        Tb *t = &D_L24_0025B6B0[o->k430->kind];
        e = t->p;
        end = e + t->n;
    }
    for (; e != end; e++) {
        if (e->f4 != 0)
            e->f4(o);
    }
    LWANIM_ContextDestroy__FP14LWANIM_Context(o->a438);
    g_gcs.b = 0;
}
