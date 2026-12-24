/* CrateShared_Unload__Fv -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the memory of every registered crate troupe and empties the list.
 */

typedef struct CrateGeometry {
    char pad_00[0x14];
    void *data;                 /* 0x14 */
} CrateGeometry;

typedef struct CrateShared_Troupe {
    char pad_00[8];
    CrateGeometry *geometry;    /* 0x08 */
    void *field_0C;             /* 0x0C */
    void *field_10;             /* 0x10 */
    void *field_14;             /* 0x14 */
    char pad_18[0x24];
    struct CrateShared_Troupe *next;    /* 0x3C */
} CrateShared_Troupe;

typedef struct CrateShared {
    unsigned char registered;   /* 0x00 */
    unsigned int smokeOuterMaterial;    /* 0x04 */
    unsigned int smokeCenterMaterial;   /* 0x08 */
    struct CrateShared_Troupe *troupes; /* 0x0C */
    unsigned char field_10;     /* 0x10 */
    unsigned char field_11;     /* 0x11 */
} CrateShared;

extern CrateShared g_crateShared;

extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

void CrateShared_Unload__Fv(void)
{
    CrateShared_Troupe *troupe;

    for (troupe = g_crateShared.troupes; troupe != 0; troupe = troupe->next) {
        _Free__6ApeMemPv10ApeMemPool(troupe->field_14, 0);
        _Free__6ApeMemPv10ApeMemPool(troupe->geometry->data, 0);
        _Free__6ApeMemPv10ApeMemPool(troupe->geometry, 0);
        _Free__6ApeMemPv10ApeMemPool(troupe->field_0C, 0);
        _Free__6ApeMemPv10ApeMemPool(troupe->field_10, 0);
    }
    g_crateShared.troupes = 0;
}
