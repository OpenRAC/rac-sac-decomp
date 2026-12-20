/* func_L03_135C08 -- 568 bytes. LEVEL3.REL 0x135C08 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x18; 10 of 142 words differ.
 * The prologue saves a float register and two other registers in a
 * different order than retail, and later the controller pointer and the
 * slot value are held in swapped temporary registers, which reorders the
 * following address arithmetic. Mismatch class: register allocation plus
 * prologue save order.
 *
 * Per-frame camera sync: copies the view block between the object and the
 * global copy, in whichever direction two flags select, places the camera
 * target at the predicted position, resolves the target slot of the
 * object's controller, and applies the view and the three camera
 * parameters.
 *
 * Reopen with the slot read before the controller pointer test, or with the
 * target computed through a small helper whose argument order yields the
 * swapped registers; the sibling camera function's source would show the
 * original declaration order.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0x54];
    int *w54;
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

void func_L03_135C08(Obj *o, int arg)
{
    float buf[4];
    Vec3 at;
    int target;
    int i;
    int *base;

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
        if (o->ctl == 0) {
            target = 0;
        } else {
            base = o->ctl->w54;
            target = (o->slot >= 0) ? base[6 + o->slot] : base[4];
        }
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
