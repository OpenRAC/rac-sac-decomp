/* SuckCannonManager_Update__FP4Mobyf -- 2528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every moby caught by the suck cannon towards the nozzle, spinning and
 * shrinking it on the way.  A moby that arrives is loaded as ammunition, pays
 * out its bolts and experience, and leaves the list.
 *
 * The offset from the vacuum to the nozzle is computed and stored but never read;
 * the retail code does the same.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct {
    char pad_00[0x20];
    int ammoType;               /* 0x20 */
    char pad_24[0x4];
    float height;               /* 0x28 */
    char pad_2C[0x8];
} MobyForm;

typedef struct {
    char pad_00[0x4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x28];
    unsigned int id;            /* 0x30 */
    char pad_34[0x14];
    unsigned char centered;     /* 0x48 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x1];
    void *sub;                  /* 0x48 */
    char pad_4C[0xC];
    void *state;                /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x3B4];
    Moby *gadgetMoby;           /* 0x3B4 */
} PLAYER;

typedef struct {
    float scale;                /* 0x00 */
    VEC3 pos;                   /* 0x04 */
} SuckStart;

typedef struct {
    Moby *moby;                 /* 0x00 */
    SuckStart start;            /* 0x04 */
    float time;                 /* 0x14 */
    VEC3 axis;                  /* 0x18 */
    float spin;                 /* 0x24 */
    unsigned int bolts;         /* 0x28 */
} SuckedMoby;

typedef struct {
    float scale;                /* 0x00 */
    int type;                   /* 0x04 */
    int kind;                   /* 0x08 */
} SuckAmmo;

typedef struct {
    PLAYER *player;             /* 0x000 */
    unsigned int count;         /* 0x004 */
    SuckedMoby sucked[6];       /* 0x008 */
    SuckAmmo ammo[30];          /* 0x110 */
} SuckCannonManager;

typedef struct {
    char pad_00[0x60];
    int ammo;                   /* 0x60 */
} GadgetData;

extern float sqrtf(float x);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void Vacuum_PlaySuckSound__FP4Moby(Moby *vacuum);
extern VEC3 *Vacuum_GetNozzlePos__FP4Moby(Moby *vacuum);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int count);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void *MOBY_GetOwner__FPC4Moby(Moby *moby);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(void *player, unsigned int gadget, Moby *moby, int damage);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(MATRIX4 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);

static __inline__ Moby *GetVacuum(PLAYER *player)
{
    Moby *moby = player->gadgetMoby;

    if (moby != 0 && moby->type->id == 0x22F1B404) {
        return moby;
    }
    return 0;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.5367431640625e-07f)) {
        float scale = length / sqrtf(lenSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Normalize(VEC4 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.5367431640625e-07f)) {
        float scale = 1.0f / sqrtf(lenSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Orthonormalize(MATRIX4 *m)
{
    Normalize(&m->up);
    Cross(&m->right, &m->forward, &m->up);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->forward, &m->up, &m->right);
    m->forward.w = 0.0f;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LerpFloat(const float *a, float b, float t)
{
    return (b - *a) * t + *a;
}

static __inline__ void LerpPosition(VEC3 *out, const SuckStart *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->pos.x) * t + a->pos.x;
    out->y = (b->y - a->pos.y) * t + a->pos.y;
    out->z = (b->z - a->pos.z) * t + a->pos.z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

void SuckCannonManager_Update__FP4Mobyf(Moby *self, float dt)
{
    SuckCannonManager *manager = self->state;
    Moby *vacuum;
    unsigned int i;

    if (manager->player == 0) {
        return;
    }
    vacuum = GetVacuum(manager->player);
    for (i = 0; i < manager->count; i++) {
        Moby *moby = manager->sucked[i].moby;

        if (moby == 0) {
            continue;
        }
        manager->sucked[i].time += 0.15f;
        if (manager->sucked[i].time >= 1.0f) {
            GadgetData *gadget;

            if (vacuum != 0) {
                Vacuum_PlaySuckSound__FP4Moby(vacuum);
            }
            manager->count--;
            gadget = GADGET_GetData__FUi(0x14);
            if (moby->type->id == 0x9829C460) {
                manager->ammo[gadget->ammo].type = moby->phase;
                manager->ammo[gadget->ammo].kind = 2;
            } else {
                manager->ammo[gadget->ammo].type = moby->type->forms[moby->form].ammoType;
                manager->ammo[gadget->ammo].kind = moby->sub == 0;
            }
            manager->ammo[gadget->ammo].scale = manager->sucked[i].start.scale;
            gadget->ammo++;
            Orthonormalize(&moby->matrix);
            BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(&moby->matrix, manager->sucked[manager->count].bolts);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            if (manager->count != 0) {
                manager->sucked[i].moby = manager->sucked[manager->count].moby;
                manager->sucked[i].time = manager->sucked[manager->count].time;
                manager->sucked[i].spin = manager->sucked[manager->count].spin;
                manager->sucked[i].start.scale = manager->sucked[manager->count].start.scale;
                Copy(&manager->sucked[i].start.pos, &manager->sucked[manager->count].start.pos);
                Copy(&manager->sucked[i].axis, &manager->sucked[manager->count].axis);
                i--;
            }
            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(MOBY_GetOwner__FPC4Moby(self), 0x14, moby, 3);
        } else if (vacuum != 0) {
            VEC3 nozzle;
            VEC3 offset;
            MATRIX4 spin;
            float scale;

            Copy(&nozzle, Vacuum_GetNozzlePos__FP4Moby(vacuum));
            Subtract(&offset, &nozzle, (VEC3 *)&vacuum->matrix.pos);
            VEC_ConstructRotAxisMat4__FP7MATRIX4PC4VEC3f(&spin, &manager->sucked[i].axis, manager->sucked[i].spin);
            Orthonormalize(&moby->matrix);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&moby->matrix, &moby->matrix, &spin);
            LerpPosition((VEC3 *)&moby->matrix.pos, &manager->sucked[i].start, &nozzle, manager->sucked[i].time);
            scale = LerpFloat(&manager->sucked[i].start.scale, 1.0f, manager->sucked[i].time);
            SetLength(&moby->matrix.up, scale);
            SetLength(&moby->matrix.forward, scale);
            SetLength(&moby->matrix.right, scale);
            if (moby->type->centered) {
                AddScaled((VEC3 *)&moby->matrix.pos, &moby->matrix.forward, moby->type->forms[moby->form].height * -scale);
            }
        }
    }
}
