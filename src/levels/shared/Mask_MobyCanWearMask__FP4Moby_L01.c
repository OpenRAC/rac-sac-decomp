/* Mask_MobyCanWearMask__FP4Moby -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a moby can wear a mask: its type must be of category 1 or 2 and
 * none of five that are left out, and it must have an effect manager and an object
 * with a skeleton.
 */

typedef struct Moby Moby;
struct EffectCallbackManager;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void *(*func)(void *self);      /* 0x04 */
} VMethod;

typedef struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtbl;            /* 0x0C */
} ApeObj;

typedef struct MobyFuncs {
    char pad_00[0x60];
    struct EffectCallbackManager *(*getEffectManager)(Moby *moby); /* 0x60 */
} MobyFuncs;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyFuncs *funcs;         /* 0x10 */
    char pad_14[0x1C];
    unsigned int id;                /* 0x30 */
    char pad_34[0x17];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[8];
    ApeObj *object;                 /* 0x4C */
};

int Mask_MobyCanWearMask__FP4Moby(Moby *moby)
{
    if (moby->type == 0)
        return 0;
    if (moby->type->category != 1 && moby->type->category != 2)
        return 0;
    if (moby->type->funcs->getEffectManager == 0)
        return 0;
    if (moby->type->funcs->getEffectManager(moby) == 0)
        return 0;
    if (moby->object == 0)
        return 0;
    if (moby->object->vtbl[7].func((char *)moby->object + moby->object->vtbl[7].delta) == 0)
        return 0;
    if (moby->type->id == 0x9A39B99C || moby->type->id == 0xA474C282 || moby->type->id == 0xAC04CC3A
        || moby->type->id == 0x9EEF046C || moby->type->id == 0xFBD8CFB5)
        return 0;
    return 1;
}
