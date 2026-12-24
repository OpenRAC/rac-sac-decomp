/* RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Load callback for a world object. Load type 0 copies the world's 4-bit slot
 * into bits 22..25 of the object's flag word; load type 1 registers the object
 * with the world. The method is static, so its first argument is the object.
 */

typedef struct ApeBaseObj {
    char pad_00[0x4];
    unsigned int flags;                 /* 0x04: bits 22..25 hold the world slot */
} ApeBaseObj;

typedef struct ApeWorld {
    char pad_00[0x54];
    unsigned char slot;                 /* 0x54 */
} ApeWorld;

extern void RegisterResource__8ApeWorldP10ApeBaseObj(ApeWorld *self, ApeBaseObj *obj);

void RegisterResourceCB__8ApeWorldP10ApeBaseObjPv15AglEOnLoadTypes(ApeBaseObj *obj, void *data, int type)
{
    ApeWorld *world = (ApeWorld *)data;

    switch (type) {
    case 0:
        obj->flags = (obj->flags & 0xFC3FFFFF) | ((world->slot & 0xF) << 22);
        break;
    case 1:
        RegisterResource__8ApeWorldP10ApeBaseObj(world, obj);
        break;
    }
}
