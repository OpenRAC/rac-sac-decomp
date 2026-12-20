/* BOLTACTOR_FindRestingInSphere__FPUiP4VEC3iPC4VEC3f -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the linked item lists and collects the ids and positions of the
 * type-2 entries lying within the squared radius of the given point, up to
 * the caller's capacity; returns the number collected.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_154C80.c.
 */

typedef struct Item {
    char pad_00[0x14];
    unsigned short type;      /* 0x14 */
    char pad_16[0x3C - 0x16];
    float pos[3];             /* 0x3C */
    char pad_48[0x70 - 0x48];
    int id;                   /* 0x70 */
    char pad_74[0x9C - 0x74];
} Item;

typedef struct Node {
    struct Node *next;        /* 0x00 */
    char pad_04[8];
    Item *items;              /* 0x0C */
    int count;                /* 0x10 */
} Node;

extern Node *D_L01_003AADA4;

int BOLTACTOR_FindRestingInSphere__FPUiP4VEC3iPC4VEC3f(unsigned int *out, float *outPos, int max, float *pos, float rad2)
{
    unsigned int *p;
    unsigned int *end;
    Node *n;
    Item *it;
    Item *itEnd;
    float x, y, z;

    p = out;
    end = out + max;
    x = pos[0];
    y = pos[1];
    z = pos[2];
    for (n = D_L01_003AADA4; n != 0; n = n->next) {
        it = n->items;
        itEnd = it + n->count;
        do {
            if (it->type == 2) {
                float dx, dy, dz;
                float a, b, c;
                a = it->pos[0];
                b = it->pos[1];
                c = it->pos[2];
                dx = x - a;
                dy = y - b;
                dz = z - c;
                if (dx * dx + dy * dy + dz * dz < rad2) {
                    if (p == end) {
                        return p - out;
                    }
                    *p = it->id;
                    p++;
                    outPos[0] = a;
                    outPos[1] = b;
                    outPos[2] = c;
                    outPos += 3;
                }
            }
            it++;
        } while (it != itEnd);
    }
    return p - out;
}
