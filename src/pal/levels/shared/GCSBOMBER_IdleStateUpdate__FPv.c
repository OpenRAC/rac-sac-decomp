/* GCSBOMBER_IdleStateUpdate__FPv -- 400 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Holds the bomber in place, firing the recoil motor once when its delay ends
 * and aiming at the target; it flees when its lifetime is over and evades when
 * the idle timer runs out.
 *
 * The general orientation helper gets the bomber's own forward vector here, so its
 * closing copy changes nothing and leaves no code in the retail function.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_1030E8.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 forward;
    Vec3 up;
} Axes;

typedef struct Obj Obj;

typedef struct {
    char pad0[8];
    void (*enter)(Obj *o);
    void (*leave)(Obj *o);
    char pad10[0x1C - 0x10];
} StateRec;

typedef struct {
    char pad0[0x118];
    float f118;
} Link;

struct Obj {
    char pad0[4];
    int state;
    float f8;
    float fC;
    char pad10[0x60 - 0x10];
    Vec3 v60;
    Vec3 v6C;
    Vec3 v78;
    char pad84[0x21C - 0x84];
    Vec3 v21C;
    char pad228[0x22C - 0x228];
    float f22C;
    char pad230[0x238 - 0x230];
    float turn;
    Link *link;
    char pad240[0x458 - 0x240];
    char x458[1];
};

extern StateRec *D_L24_0025AF28[];
extern float D_L24_003A2EC8[];
extern Axes D_L24_003A30A8;
extern const Vec3 G_LeftVector;
extern const Vec3 G_AtVector;

extern void GCSENEMY_RecoilMotorImpulse__FP32GCSENEMY_RecoilMotorInstanceDataPC4VEC3T1f(char *dst, const Vec3 *a, const Vec3 *b, float scale);
extern void GCSBOMBER_AimAtTarget__FP15GCSBOMBER_ActorPC4VEC3(Obj *item, float *other);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *cur, float *state, Vec3 *tgt, float a, float b);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *o1, Vec3 *o2, Vec3 *fwd, Vec3 *up, Vec3 *alt);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Orient(Obj *o, Vec3 *forward, Vec3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&o->v60, &o->v6C, forward, up, &o->v60);
    Copy(&o->v78, forward);
}

void GCSBOMBER_IdleStateUpdate__FPv(Obj *o)
{
    void (*fn)(Obj *);
    StateRec *s;
    Link *link = o->link;
    Axes *world = &D_L24_003A30A8;
    float t;
    float u;

    if (o->f22C < 0.0f) {
        s = &D_L24_0025AF28[0][o->state];
        fn = s->leave;
        if (fn != 0)
            fn(o);
        o->state = 1;
        fn = D_L24_0025AF28[0][1].enter;
        if (fn != 0)
            fn(o);
        return;
    }
    t = o->fC - 1.0f;
    if (t <= 0.0f) {
        s = &D_L24_0025AF28[0][o->state];
        fn = s->leave;
        if (fn != 0)
            fn(o);
        o->state = 3;
        fn = D_L24_0025AF28[0][3].enter;
        if (fn != 0)
            fn(o);
        return;
    }
    o->fC = t;
    u = o->f8 - 1.0f;
    o->f8 = u;
    if (u <= 0.0f)
        GCSENEMY_RecoilMotorImpulse__FP32GCSENEMY_RecoilMotorInstanceDataPC4VEC3T1f(o->x458, &G_LeftVector, &G_AtVector, link->f118);
    GCSBOMBER_AimAtTarget__FP15GCSBOMBER_ActorPC4VEC3(o, D_L24_003A2EC8);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&o->v78, &o->turn, &o->v21C, 10.0f * (1.0f / 25.0f), 0.716531277f);
    Orient(o, &o->v78, &world->up);
}
