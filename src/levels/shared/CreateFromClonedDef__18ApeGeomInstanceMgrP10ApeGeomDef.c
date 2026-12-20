/* CreateFromClonedDef__18ApeGeomInstanceMgrP10ApeGeomDef -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clones a geometry definition, creates an instance from the clone, and
 * then runs the clone's attached sub-object hook on the clone.
 */

extern void *Clone__10ApeGeomDef(void *self);
extern void *Create__18ApeGeomInstanceMgrP10ApeGeomDef(void *def);

typedef struct ApeGeomHookSub {
    char pad_00[0x10];
    short offset;                       /* 0x10 */
    void (*hook)(void *self);           /* 0x14 */
} ApeGeomHookSub;

void *CreateFromClonedDef__18ApeGeomInstanceMgrP10ApeGeomDef(void *def)
{
    void *clone;
    void *inst;
    ApeGeomHookSub *sub;

    clone = Clone__10ApeGeomDef(def);
    inst = Create__18ApeGeomInstanceMgrP10ApeGeomDef(clone);
    sub = *(ApeGeomHookSub **)((char *)clone + 0x0C);
    sub->hook((char *)clone + sub->offset);
    return inst;
}
