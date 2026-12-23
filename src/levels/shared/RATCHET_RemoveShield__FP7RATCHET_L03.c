/* RATCHET_RemoveShield__FP7RATCHET -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls a method of the shield object with command 13 when there is a shield.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_03_039678.c.
 */

typedef struct Table {
    char pad_00[0x20];
    int (*fn)(void *, int, float, int, int, int, int);
} Table;

typedef struct Child {
    char pad_00[0x40];
    Table *table;
} Child;

typedef struct Object {
    char pad_00[0xB98];
    Child *child;
} Object;

void RATCHET_RemoveShield__FP7RATCHET(Object *object)
{
    Child *child = object->child;

    if (child == 0)
        return;
    child->table->fn(child, 13, 0.0f, 0, 0, 0, 0);
}
