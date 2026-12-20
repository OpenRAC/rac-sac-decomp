/* ANIM_Update__FP10ANIM_MixerfPFP13GDE_AnimEventPv_vPv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scales the child's float by the update step and forwards to a method
 * of the child's object, when both are present. The event callback is
 * part of the signature but is not called here.
 */

typedef struct ANIM_VT {
    char pad_00[0x38];
    short delta;                /* 0x38 */
    char pad_3A[2];
    void (*fn)(void *, float);  /* 0x3C */
} ANIM_VT;

typedef struct ANIM_Obj {
    char pad_00[0x24];
    ANIM_VT *vt;                /* 0x24 */
} ANIM_Obj;

typedef struct ANIM_Child {
    ANIM_Obj *obj;              /* 0x00 */
    char pad_04[0xC];
    float scale;                /* 0x10 */
} ANIM_Child;

typedef struct ANIM_Ctx {
    char pad_00[0x48];
    ANIM_Child *child;          /* 0x48 */
} ANIM_Ctx;

struct ANIM_Mixer;
struct GDE_AnimEvent;

void ANIM_Update__FP10ANIM_MixerfPFP13GDE_AnimEventPv_vPv(struct ANIM_Mixer *mixer, float dt,
                                                          void (*callback)(struct GDE_AnimEvent *, void *),
                                                          void *context)
{
    ANIM_Ctx *ctx = (ANIM_Ctx *)context;
    ANIM_Child *child;
    ANIM_Obj *obj;

    if (ctx) {
        child = ctx->child;
        if (child) {
            obj = child->obj;
            if (obj) {
                obj->vt->fn((char *)obj + obj->vt->delta, child->scale * dt);
            }
        }
    }
}
