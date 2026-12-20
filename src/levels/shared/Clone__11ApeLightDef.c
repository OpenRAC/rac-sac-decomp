/* Clone__11ApeLightDef -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a light definition of the same type through the manager, copies
 * the base definition into it and then copies the colour block and the four
 * float fields of the source.
 */

typedef unsigned int Vec16 __attribute__((mode(TI)));

typedef struct ApeLightDef {
    char pad_00[0x70];
    int type;                       /* 0x70 */
    char pad_74[0x80 - 0x74];
    Vec16 colour;                   /* 0x80 */
    float field_90;                 /* 0x90 */
    float field_94;                 /* 0x94 */
    float field_98;                 /* 0x98 */
    float field_9C;                 /* 0x9C */
} ApeLightDef;

extern ApeLightDef *Create__14ApeLightDefMgrQ28AglLight4Type(int type);
extern void Copy__11ApeIDefBaseRC11ApeIDefBase(void *self, const void *src);

ApeLightDef *Clone__11ApeLightDef(const ApeLightDef *self)
{
    ApeLightDef *copy;

    copy = Create__14ApeLightDefMgrQ28AglLight4Type(self->type);
    Copy__11ApeIDefBaseRC11ApeIDefBase(copy, self);
    copy->type = self->type;
    copy->colour = self->colour;
    copy->field_90 = self->field_90;
    copy->field_94 = self->field_94;
    copy->field_98 = self->field_98;
    copy->field_9C = self->field_9C;
    return copy;
}
