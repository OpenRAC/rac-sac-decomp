/* GCSMEGAROCK_PatrolStateUpdate__FPv -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a megarock along its patrol path, aiming a little ahead on the curve; at the end
 * of the path it starts again or enters the next state. Its turrets are switched off
 * once a timer has run out. The time is read back right after it is cleared, as in the
 * retail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

typedef struct Cubic3D {
    VEC3 c[4];
} Cubic3D;

typedef struct PathPoint {
    VEC3 pos;                   /* 0x00 */
    VEC3 tangent;               /* 0x0C */
    Cubic3D curve;              /* 0x18 */
} PathPoint;

typedef struct ConfigPoint {
    VEC3 pos;                   /* 0x00 */
    VEC3 tangent;               /* 0x0C */
    float duration;             /* 0x18 */
} ConfigPoint;

typedef struct Config {
    int type;                   /* 0x00 */
    char pad_04[0xC];
    int nextState;              /* 0x10 */
    char pad_14[0x44];
    ConfigPoint point[4];       /* 0x58 */
    unsigned char closed;       /* 0xC8 */
} Config;

typedef struct Turret {
    char pad_00[0x30];
} Turret;

typedef struct Actor {
    struct Actor *next;         /* 0x000 */
    int state;                  /* 0x004 */
    char pad_008[0x10];
    float time;                 /* 0x018 */
    unsigned int segment;       /* 0x01C */
    char pad_020[0x1C];
    PathPoint path[5];          /* 0x03C */
    char pad_1A4[4];
    MATRIX43 base;              /* 0x1A8 */
    char pad_1D8[0x1CC];
    float unk_3A4;              /* 0x3A4 */
    char pad_3A8[0xC];
    Turret turret[4];           /* 0x3B4 */
    char pad_474[0x130];
    Config *config;             /* 0x5A4 */
} Actor;

typedef struct StateInfo {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    void (*enter)(Actor *self); /* 0x08 */
    void (*exit)(Actor *self);  /* 0x0C */
    int unk_10[3];              /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;    /* 0x00 */
    int count;                  /* 0x04 */
} StateTable;

extern StateTable D_L24_0025C040[];

extern void MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(VEC3 *out, const Cubic3D *cubic, float t);
extern void GCSMEGAROCK_AimAtTargetAndUpdate__FP17GCSMEGAROCK_ActorPC4VEC3(Actor *self, const VEC3 *target);
extern void GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(Turret *turret);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ const StateInfo *CurrentState(const Actor *self)
{
    return &D_L24_0025C040[self->config->type].states[self->state];
}

static __inline__ void ChangeState(Actor *self, int state)
{
    if (CurrentState(self)->exit != 0) {
        CurrentState(self)->exit(self);
    }
    self->state = state;
    if (CurrentState(self)->enter != 0) {
        CurrentState(self)->enter(self);
    }
}

void GCSMEGAROCK_PatrolStateUpdate__FPv(void *object)
{
    Actor *actor = object;
    Config *config = actor->config;
    unsigned int segment = actor->segment;
    float t = actor->time / config->point[segment].duration;
    const Cubic3D *curve;
    VEC3 pos;
    VEC3 ahead;

    if (t >= 1.0f) {
        unsigned int count = 3;

        if (config->closed)
            count = 4;
        segment++;
        actor->segment = segment;
        if (segment >= count) {
            if (config->closed) {
                actor->segment = 0;
                actor->time = 0.0f;
            } else {
                ChangeState(actor, config->nextState);
            }
            return;
        }
        actor->time = 0.0f;
        t = actor->time;
    }
    curve = &actor->path[segment].curve;
    MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(&pos, curve, t);
    CopyVec3(&actor->base.pos, &pos);
    MU_EvaluateCubic__FP4VEC3PC7Cubic3Df(&ahead, curve, t + 0.1f);
    GCSMEGAROCK_AimAtTargetAndUpdate__FP17GCSMEGAROCK_ActorPC4VEC3(actor, &ahead);
    if (actor->unk_3A4 < 0.0f) {
        GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(&actor->turret[1]);
        GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(&actor->turret[0]);
        GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(&actor->turret[2]);
        GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(&actor->turret[3]);
    }
    actor->time += 1.0f;
}
