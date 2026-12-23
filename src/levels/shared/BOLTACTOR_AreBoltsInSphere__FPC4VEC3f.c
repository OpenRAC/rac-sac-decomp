/* BOLTACTOR_AreBoltsInSphere__FPC4VEC3f -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether any resting bolt lies within the squared radius of the point.
 *
 * Adapted from rac-sac-decomp src/levels/shared/BOLTACTOR_FindRestingInSphere__FPUiP4VEC3iPC4VEC3f_L01.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Item {
    char pad_00[0x14];
    unsigned short type;         /* 0x14 */
    char pad_16[0x3C - 0x16];
    VEC3 pos;                    /* 0x3C */
    char pad_48[0x9C - 0x48];
} Item;

typedef struct Node {
    struct Node *next;           /* 0x00 */
    char pad_04[8];
    Item *items;                 /* 0x0C */
    int count;                   /* 0x10 */
} Node;

typedef struct BoltActorData {
    char pad_00[0x3C];
    Node *blocks;                /* 0x3C */
} BoltActorData;

extern BoltActorData g_boltActor;

int BOLTACTOR_AreBoltsInSphere__FPC4VEC3f(const VEC3 *pos, float radiusSquared)
{
    Node *node;
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;

    for (node = g_boltActor.blocks; node != 0; node = node->next) {
        Item *item = node->items;
        Item *end = item + node->count;

        do {
            if (item->type == 2) {
                float dx = x - item->pos.x;
                float dy = y - item->pos.y;
                float dz = z - item->pos.z;

                if (dx * dx + dy * dy + dz * dz < radiusSquared) {
                    return 1;
                }
            }
            item++;
        } while (item != end);
    }
    return 0;
}
