/* __t10ApeTRefPtr1Z11AglMaterialP11AglMaterial -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a counted reference to an object and adds one to the reference
 * count of the object when there is one.
 */

typedef struct AglMaterial {
    unsigned short refCount;    /* 0x0 */
} AglMaterial;

typedef struct AglMaterialRef {
    AglMaterial *object;                /* 0x0 */
} AglMaterialRef;

AglMaterialRef *__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(AglMaterialRef *self, AglMaterial *object)
{
    self->object = object;
    if (object != 0) {
        object->refCount++;
    }
    return self;
}
