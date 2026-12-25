/* GetRoot__6ApeObj -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Climbs from the object to the topmost parent, stopping below a parent of
 * type 0x10.
 */

typedef struct ApeObj {
    char pad_00[0x2];
    unsigned short type;            /* 0x02: the kind in the low 6 bits */
    char pad_04[0xEC];
    struct ApeObj *parent;          /* 0xF0 */
} ApeObj;

ApeObj *GetRoot__6ApeObj(ApeObj *self)
{
    while (self->parent != 0 && (self->parent->type & 0x3F) != 0x10) {
        self = self->parent;
    }
    return self;
}
