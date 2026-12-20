/* GCP_StateInit__FP16GiantClankPlayer -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Installs fourteen state vtables into one block, records their pointers, and runs each state's init.
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_172ED8.c.
 */

struct Vt {
    char pad0[8];
    short delta;
    short idx;
    void (*fn)(void *self, void *owner);
};

struct Ent {
    struct Vt *vt;
};

struct Mgr {
    char pad0[0x58];
    char *mem;
};

struct GiantClankPlayer {
    char pad000[0x260];
    struct Mgr *mgr;           /* 0x260 */
    char pad264[0x894];
    struct Ent *slot[14];      /* 0xAF8 */
};

extern char _vt$13GCP_IdleState[];
extern char _vt$13GCP_WalkState[];
extern char _vt$13GCP_DashState[];
extern char _vt$14GCP_MeleeState[];
extern char _vt$13GCP_HurtState[];
extern char _vt$14GCP_DeathState[];
extern char _vt$18GCP_KnockbackState[];
extern char _vt$27GCP_MegaBlasterPullOutState[];
extern char _vt$26GCP_MegaBlasterExpandState[];
extern char _vt$24GCP_MegaBlasterFireState[];
extern char _vt$27GCP_MegaBlasterPutAwayState[];
extern char _vt$18GCP_CodeControlled[];
extern char _vt$16GCP_StunnedState[];
extern char _vt$19GCP_SpinAttackState[];

void GCP_StateInit__FP16GiantClankPlayer(struct GiantClankPlayer *self)
{
    struct Ent **sl;
    struct Ent **lp;
    char *p;
    int i;

    sl = self->slot;
    p = self->mgr->mem;
    {
        char *q0;

        q0 = p + 0xC40;
        if (q0 != 0) {
            *(char **)q0 = _vt$13GCP_IdleState;
        }
        sl[0] = (struct Ent *)q0;
    }
    {
        char *q1;

        q1 = p + 0xC48;
        if (q1 != 0) {
            *(char **)q1 = _vt$13GCP_WalkState;
        }
        sl[1] = (struct Ent *)q1;
    }
    {
        char *q2;

        q2 = p + 0xC54;
        if (q2 != 0) {
            *(char **)q2 = _vt$13GCP_DashState;
        }
        sl[2] = (struct Ent *)q2;
    }
    {
        char *q3;

        q3 = p + 0xC68;
        if (q3 != 0) {
            *(char **)q3 = _vt$14GCP_MeleeState;
        }
        sl[3] = (struct Ent *)q3;
    }
    {
        char *q4;

        q4 = p + 0xC94;
        if (q4 != 0) {
            *(char **)q4 = _vt$13GCP_HurtState;
        }
        sl[4] = (struct Ent *)q4;
    }
    {
        char *q5;

        q5 = p + 0xC98;
        if (q5 != 0) {
            *(char **)q5 = _vt$14GCP_DeathState;
        }
        sl[5] = (struct Ent *)q5;
    }
    {
        char *q6;

        q6 = p + 0xC9C;
        if (q6 != 0) {
            *(char **)q6 = _vt$18GCP_KnockbackState;
        }
        sl[6] = (struct Ent *)q6;
    }
    {
        char *q7;

        q7 = p + 0xCB0;
        if (q7 != 0) {
            *(char **)q7 = _vt$27GCP_MegaBlasterPullOutState;
        }
        sl[7] = (struct Ent *)q7;
    }
    {
        char *q8;

        q8 = p + 0xCB4;
        if (q8 != 0) {
            *(char **)q8 = _vt$26GCP_MegaBlasterExpandState;
        }
        sl[8] = (struct Ent *)q8;
    }
    {
        char *q9;

        q9 = p + 0xCB8;
        if (q9 != 0) {
            *(char **)q9 = _vt$24GCP_MegaBlasterFireState;
        }
        sl[9] = (struct Ent *)q9;
    }
    {
        char *q10;

        q10 = p + 0xCBC;
        if (q10 != 0) {
            *(char **)q10 = _vt$27GCP_MegaBlasterPutAwayState;
        }
        sl[10] = (struct Ent *)q10;
    }
    {
        char *q11;

        q11 = p + 0xCC0;
        if (q11 != 0) {
            *(char **)q11 = _vt$18GCP_CodeControlled;
        }
        sl[11] = (struct Ent *)q11;
    }
    {
        char *q12;

        q12 = p + 0xCC4;
        if (q12 != 0) {
            *(char **)q12 = _vt$16GCP_StunnedState;
        }
        sl[12] = (struct Ent *)q12;
    }
    {
        char *q13;

        q13 = p + 0xCD4;
        if (q13 != 0) {
            *(char **)q13 = _vt$19GCP_SpinAttackState;
        }
        sl[13] = (struct Ent *)q13;
    }
    lp = sl;
    for (i = 0; i < 14; i++) {
        struct Ent *e;

        e = *lp++;
        e->vt->fn((char *)e + e->vt->delta, self);
    }
}
