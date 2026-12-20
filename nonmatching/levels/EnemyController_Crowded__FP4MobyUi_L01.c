/* EnemyController_Crowded__FP4MobyUi -- 188 bytes. LEVEL1.REL 0x0CF1F8 (23 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x32; 1 of 47 words differ.
 * Control flow, calls and frame match and the rest of the body matches. The
 * only mismatch is the address of a loop slot, where the compiled code adds
 * the scaled index to the base with the operands in the opposite order from
 * retail. Mismatch class: operand order in the indexed address computation.
 *
 * Returns 1 when at least two other entries in the object's slot table lie
 * within 4 units (squared distance 16) of the selected entry, otherwise 0.
 *
 * Reopen with the slot lookup written as base pointer plus scaled index via
 * explicit byte arithmetic, or by iterating with a running slot pointer, so
 * the base register comes first in the add.
 */
typedef struct {
    char pad00[0x30];
    float x;
    float y;
    float z;
} Ent;

typedef struct {
    Ent *ent;
    char pad04[0x1C];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Obj;

int EnemyController_Crowded__FP4MobyUi(Obj *self, unsigned int index)
{
    Slot *slots = self->slots;
    unsigned int count = 0;
    unsigned char i = 0;
    Slot *sel = &slots[index];
    Ent *ref = sel->ent;
    float *rp = &ref->x;
    float *p;
    Ent *e;
    float dx;
    float dy;
    float dz;

    do {
        if (i != index) {
            e = slots[i].ent;
            if (e != 0) {
                p = &e->x;
                dx = e->x - ref->x;
                dy = p[1] - rp[1];
                dz = p[2] - rp[2];
                if (dx * dx + dy * dy + dz * dz <= 16.0f) {
                    count++;
                    if (count >= 2)
                        return 1;
                }
            }
        }
        i++;
    } while (i < 12);
    return 0;
}
