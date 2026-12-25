/* CollisionController_EnvCollision__FP19ColCtrlr_UpdateDataUiPUcUc -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes up to eight of the controlled objects out of the world mesh, going round the
 * list from the given index, and stores the index of the object where the next call starts.
 * The y component is written twice in both copies of a position: first as it is, then
 * moved up or down by the radius.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct CollisionVTable {
    float (*getRadius)(Moby *moby); /* 0x00 */
} CollisionVTable;

typedef struct Slot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x10];
    const CollisionVTable *vtable;  /* 0x14 */
} Slot;

typedef struct ColCtrlr_UpdateData {
    Slot *slot;                     /* 0x00 */
    char pad_04[0x18];
    unsigned int index;             /* 0x1C */
} ColCtrlr_UpdateData;

typedef struct CollisionMesh CollisionMesh;

extern CollisionMesh *G_pPrimaryCollisionMesh;

extern int COL_CollideSphereWithWorldMesh__FP4VEC3fPC13CollisionMesh(VEC3 *pos, float radius, const CollisionMesh *mesh);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void CollisionController_EnvCollision__FP19ColCtrlr_UpdateDataUiPUcUc(ColCtrlr_UpdateData *data, unsigned int count, unsigned char *next, unsigned char index)
{
    unsigned int i;

    index %= count;
    for (i = 0; i < 8; i++) {
        Slot *slot = data[index].slot;
        Moby *moby = slot->moby;
        VEC3 *place = &moby->pos;
        float radius = slot->vtable->getRadius(moby);
        VEC3 pos;

        Copy(&pos, place);
        pos.y += radius;
        if (COL_CollideSphereWithWorldMesh__FP4VEC3fPC13CollisionMesh(&pos, radius, G_pPrimaryCollisionMesh)) {
            Copy(place, &pos);
            place->y -= radius;
            MOBY_Moved__FP4Moby(moby);
        }
        index = (index + 1) % count;
    }
    *next = data[index].index;
}
