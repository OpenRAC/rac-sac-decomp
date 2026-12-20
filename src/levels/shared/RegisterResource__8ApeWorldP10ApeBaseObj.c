/* RegisterResource__8ApeWorldP10ApeBaseObj -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends an object to the world's object list and stamps the world's
 * 4-bit slot value into bits 22..25 of the object's flag word.
 */

struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

typedef struct ApeBaseObj {
    char pad_00[0x4];
    unsigned int flags;             /* 0x04: bits 22..25 hold the world slot */
} ApeBaseObj;

typedef struct ApeWorld {
    char pad_00[0x40];
    struct ApeArray objects;        /* 0x40 */
    char pad_48[0xC];
    unsigned char slot;             /* 0x54 */
} ApeWorld;

extern int Append__t9ApeTArray1ZP10ApeBaseObjRCP10ApeBaseObj(struct ApeArray *self,
                                                            void *const *value);

void RegisterResource__8ApeWorldP10ApeBaseObj(ApeWorld *self, ApeBaseObj *obj)
{
    Append__t9ApeTArray1ZP10ApeBaseObjRCP10ApeBaseObj(&self->objects, (void *const *)&obj);
    obj->flags = (obj->flags & 0xFC3FFFFF) | ((self->slot & 0xF) << 22);
}
