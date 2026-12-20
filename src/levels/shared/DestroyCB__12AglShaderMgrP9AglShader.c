/* DestroyCB__12AglShaderMgrP9AglShader -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Deletes a shader through its virtual deleting destructor, skipping null.
 */

typedef struct AglShaderVtable {
    char pad_00[8];
    short delta;                            /* 0x08 */
    short index;                            /* 0x0A */
    void (*destroy)(void *self, int flags); /* 0x0C */
} AglShaderVtable;

typedef struct AglShader {
    char pad_00[8];
    AglShaderVtable *vtable;                /* 0x08 */
} AglShader;

void DestroyCB__12AglShaderMgrP9AglShader(AglShader *shader)
{
    if (shader) {
        AglShaderVtable *vtable = shader->vtable;

        vtable->destroy((char *)shader + vtable->delta, 3);
    }
}
