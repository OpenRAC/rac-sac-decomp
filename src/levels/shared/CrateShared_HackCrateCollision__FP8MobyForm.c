/* CrateShared_HackCrateCollision__FP8MobyForm -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a crate form box collision for the player and for solid contacts where the
 * model has none, and turns its camera collision off.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CollisionBox {
    int kind;                       /* 0x00 */
    VEC4 centre;                    /* 0x04 */
    VEC4 size;                      /* 0x14 */
} CollisionBox;

typedef struct CollisionMesh {
    unsigned char count;            /* 0x00 */
    CollisionBox *boxes;            /* 0x04 */
} CollisionMesh;

typedef struct MobyForm {
    char pad_00[0xC];
    CollisionMesh *solidMesh;       /* 0x0C */
    CollisionMesh *playerMesh;      /* 0x10 */
    CollisionMesh *cameraMesh;      /* 0x14 */
    char pad_18[0x10];
    float unk_28;                   /* 0x28 */
    char pad_2C[8];
} MobyForm;

extern CollisionMesh D_L01_003B2B88;
extern CollisionBox D_L01_003B2B60;
extern VEC4 D_L01_002AE918;
extern VEC4 D_L01_002AE8F0;
extern CollisionMesh D_L01_003B2B58;
extern CollisionBox D_L01_003B2B30;
extern VEC4 G_CrateCollScale;

static __inline__ void SetVec(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void CopyVec(VEC4 *out, const VEC4 *in)
{
    SetVec(out, in->x, in->y, in->z, in->w);
}

void CrateShared_HackCrateCollision__FP8MobyForm(MobyForm *form)
{
    if (form->playerMesh == 0) {
        form->playerMesh = &D_L01_003B2B88;
        D_L01_003B2B88.count = 1;
        form->playerMesh->boxes = &D_L01_003B2B60;
        D_L01_003B2B60.kind = 5;
        CopyVec(&D_L01_003B2B60.size, &D_L01_002AE918);
        CopyVec(&D_L01_003B2B60.centre, &D_L01_002AE8F0);
        form->unk_28 = 0.5f;
    }
    if (form->solidMesh == 0) {
        form->solidMesh = &D_L01_003B2B58;
        D_L01_003B2B58.count = 1;
        form->solidMesh->boxes = &D_L01_003B2B30;
        D_L01_003B2B30.kind = 5;
        CopyVec(&D_L01_003B2B30.size, &G_CrateCollScale);
        SetVec(&D_L01_003B2B30.centre, 0.0f, -0.5f, 0.0f, 0.0f);
    }
    form->cameraMesh = 0;
}
