/* func_L03_135C08 -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame camera update of the grind rail: saves or restores the view values,
 * places the camera target ahead of the object along its velocity, looks up the
 * object's current target and applies distance, height and elevation.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0x10];
    int root;           /* 0x10 */
    char pad14[4];
    int nodes[1];       /* 0x18 */
} CtlTargets;

typedef struct {
    char pad0[0x54];
    CtlTargets *targets; /* 0x54 */
} Ctl;

typedef struct {
    char pad0[0x10];
    Vec3 vel;
    char pad1C[0x30 - 0x1C];
    Vec3 pos;
    char pad3C[0x75C - 0x3C];
    float lead;
    char pad760[0xD18 - 0x760];
    Ctl *ctl;
    char padD1C[0xD3C - 0xD1C];
    int slot;
    char padD40[0xDC0 - 0xD40];
    float view[5];
} Obj;

typedef struct {
    char pad0[0x20];
    unsigned char b20;
    unsigned char b21;
    char pad22[0x30 - 0x22];
    float view[5];
} Glob;

extern Glob g_grindrail;
extern Vec3 D_L03_003DDE14;

extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const Vec3 *p, int b, float f, void *a);
extern void func_L03_135638(Obj *o, int target);
extern int func_L03_135988(float *buf, Obj *o, int target, int arg);
extern void CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb(const Vec3 *p, float a, float b, int flag);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float a, float b);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float v, int id, float t, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float v, int id, float t, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float v, int id, float t, int blend);

static __inline__ void MulAdd3(Vec3 *d, const Vec3 *p, const Vec3 *v, float k)
{
    d->x = p->x + v->x * k;
    d->y = p->y + v->y * k;
    d->z = p->z + v->z * k;
}

static __inline__ int GetTarget(const Obj *o)
{
    const CtlTargets *targets;

    if (o->ctl == 0) {
        return 0;
    }
    targets = o->ctl->targets;
    if (o->slot >= 0) {
        return targets->nodes[o->slot];
    }
    return targets->root;
}

void func_L03_135C08(Obj *o, int arg)
{
    float buf[4];
    Vec3 at;
    int target;
    int i;

    if (g_grindrail.b21 != 0) {
        g_grindrail.b21 = 0;
        for (i = 0; i < 5; i++) {
            g_grindrail.view[i] = o->view[i];
        }
        MulAdd3(&D_L03_003DDE14, &o->pos, &o->vel, o->lead);
    }
    if (g_grindrail.b20 != 0) {
        for (i = 0; i < 5; i++) {
            o->view[i] = g_grindrail.view[i];
        }
        CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&D_L03_003DDE14, 0, 0.0f, 0);
    } else {
        target = GetTarget(o);
        if (target != 0) {
            func_L03_135638(o, target);
        }
        if (func_L03_135988(buf, o, target, arg) != 0) {
            CAMDRIVER_SetSecondaryTarget__FPC4VEC3ffb((const Vec3 *)buf, 0.0f, -3.1415927f, 0);
        }
        MulAdd3(&at, &o->pos, &o->vel, o->lead);
        CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&at, 0, 0.0f, 0);
    }
    CAMDRIVER_SetTargetJoyInputs__Fff(0.0f, 0.0f);
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(o->view[1], 0, 1.0f, 1);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(o->view[2], 0, 1.0f, 1);
    CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(o->view[4], 0, 1.0f, 1);
}
