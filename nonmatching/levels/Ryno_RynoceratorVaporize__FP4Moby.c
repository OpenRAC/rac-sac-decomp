/* Ryno_RynoceratorVaporize__FP4Moby -- 388 bytes. LEVEL3.REL 0x11A970 (5 placements).
 *
 * Not a match. Profile rac5-gnu-ee-trial:-O2 -G0.
 * First difference: body byte 0x74; 2 of 97 words differ.
 * The rest of the body matches. In the loop preheader, retail sets the
 * constant 2 before the buffer base address, and the compiled code emits
 * those loop-invariant setups in the reverse order. This is instruction
 * scheduling of loop-invariant setup.
 *
 * Finds nearby mobys with a sphere query; for each that has a damage
 * callback and the target flag, gets its target position, runs the callback
 * with the damage table entry, awards the owner gadget experience and emits
 * a firecracker effect.
 *
 * Reopen with the constant 2 and the buffer address introduced in a
 * different way (for example the constant as a named argument value used
 * earlier, or the buffer declared in another order among locals), since
 * their preheader order follows when each value is first needed.
 */
typedef struct DamageInfo {
    int kind;                   /* 0x00 */
    float damage;               /* 0x04 */
    int element;                /* 0x08 */
    int hitClass;               /* 0x0C */
} DamageInfo;

typedef struct {
    char pad_00[0xB60];
    DamageInfo entry;           /* 0xB60 */
} DamageTable;

typedef struct Moby Moby;

typedef struct Cb {
    char pad_00[0x20];
    int (*fn)(void *self, int a, float f, int b, int c, int d, void *e);
} Cb;

typedef struct Tgt {
    char pad_00[0x40];
    Cb *cb;                     /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;         /* 0x64 */
} Tgt;

struct Moby {
    char pad_00[0x30];
    float pos[3];               /* 0x30 */
    char pad_3C[0x40 - 0x3C];
};

extern DamageTable g_weaponstats_damageInfo;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Tgt **buf, int n, float *pos, float r, int a, int b, int c, int d);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(Tgt *t, float *v, int a, int b);
extern Moby *MOBY_GetOwner__FPC4Moby(Moby *m);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(Moby *owner, unsigned int xp, Tgt *t, int res);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, float *v);

void Ryno_RynoceratorVaporize__FP4Moby(Moby *self)
{
    Tgt *buf[16];
    float vec[3];
    int n;
    int i;
    Tgt *t;
    Cb *cb;
    DamageInfo *s;
    DamageTable *g;
    float f;
    float h;
    int res;

    n = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(buf, 16, self->pos, 15.0f, 0x129, 0x101, 2, 1);
    for (i = 0; i < n; i++) {
        g = &g_weaponstats_damageInfo;
        h = 0.5f;
        t = buf[i];
        if (t->cb->fn != 0) {
            if (t->flags & 0x200) {
                MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(t, vec, 0, 0);
                cb = t->cb;
                if (cb->fn == 0) {
                    res = -1;
                } else {
                    s = &g->entry;
                    if (s->kind < 0) {
                        f = s->damage;
                    } else if (s->kind < 2) {
                        f = s->damage;
                    } else if (s->kind == 2) {
                        f = s->damage * h;
                    } else {
                        f = s->damage;
                    }
                    res = cb->fn(t, s->element, f, s->hitClass, 0, 0, self);
                }
                GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(MOBY_GetOwner__FPC4Moby(self), 10, t, res);
                FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x21, vec);
            }
        }
    }
}
