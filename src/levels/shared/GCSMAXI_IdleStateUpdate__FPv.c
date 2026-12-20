/* GCSMAXI_IdleStateUpdate__FPv -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the actor: ticks down its three timers, rebuilds its
 * transform chain, and when the state timer runs out leaves the current
 * state and enters the next one through the state table.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10FF78.c.
 */
typedef struct State {
    int id;
    int pad_04;
    int next;
    char pad_0C[4];
} State;

typedef struct Obj Obj;

typedef struct Entry {
    char pad_00[8];
    void (*enter)(Obj *);
    void (*exit)(Obj *);
    char pad_10[0xC];
} Entry;

typedef struct Table {
    Entry *entries;
    int pad_04;
} Table;

struct Obj {
    char pad_00[4];
    int state;
    char pad_08[4];
    float t[3];
    char pad_18[0x24];
    float m3C[12];
    float m6C[12];
    float m9C[12];
    float mCC[12];
    char pad_FC[0x134];
    float scale;
    float timer;
    char pad_238[0x9C];
    State *st;
};

extern Table D_L24_0025BB38[];
extern float D_L24_0025B870[];
extern char D_L24_003A2EC8[];
extern char D_L24_003A4890[];
extern void GCSMAXI_AimAtTargetAndUpdate__FP13GCSMAXI_ActorPC4VEC3(Obj *o, void *p);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(float *out, float *a, float *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int flag, float *m, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(void *model, int i);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(float *destination, int op, const float *source, float x, float y, float z);

void GCSMAXI_IdleStateUpdate__FPv(Obj *o)
{
    State *st = o->st;
    int i;
    int next;
    Entry *e;
    Entry *e2;
    float k;

    for (i = 0; i < 3; i++)
        o->t[i] = o->t[i] - 1.0f;
    GCSMAXI_AimAtTargetAndUpdate__FP13GCSMAXI_ActorPC4VEC3(o, D_L24_003A2EC8);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(o->m9C, o->m6C, o->m3C);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, o->m9C, o->scale, o->scale, o->scale);
    k = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A4890, 0);
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(o->mCC, 0, o->m9C, D_L24_0025B870[0], D_L24_0025B870[1], D_L24_0025B870[2]);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, o->mCC, k, k, k);
    if (o->timer < 0.0f) {
        next = st->next;
        e = &D_L24_0025BB38[o->st->id].entries[o->state];
        if (e->exit != 0)
            e->exit(o);
        o->state = next;
        e2 = &D_L24_0025BB38[o->st->id].entries[next];
        if (e2->enter != 0)
            e2->enter(o);
    }
}
