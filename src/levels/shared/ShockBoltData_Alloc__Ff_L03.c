/* ShockBoltData_Alloc__Ff -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a free shock bolt record, or the one of lowest priority when it is below
 * the wanted priority, and returns its new handle (0 when there is none).
 */

typedef struct {
    unsigned int handle;  /* 0x00 */
    char pad_04[0x60];
    float priority;       /* 0x64 */
    int used;             /* 0x68 */
} ShockBoltData;

extern unsigned char D_L03_00295564;
extern struct { unsigned short value; } D_L03_00295566;
extern ShockBoltData D_L03_003DCFD0[8];
extern void ShockBoltData_Clear__FUi(unsigned int handle);

static __inline__ unsigned int Claim(ShockBoltData *bolt, unsigned int index, float priority)
{
    bolt->priority = priority;
    bolt->used = 1;
    D_L03_00295566.value++;
    bolt->handle = (D_L03_00295566.value << 8) | index;
    return bolt->handle;
}

unsigned int ShockBoltData_Alloc__Ff(float priority)
{
    ShockBoltData *lowest;
    unsigned int lowestIndex;
    unsigned int i;

    if (!D_L03_00295564) {
        for (i = 0; i < 8; i++) {
            ShockBoltData_Clear__FUi(D_L03_003DCFD0[i].handle);
            D_L03_003DCFD0[i].priority = -1.0f;
            D_L03_003DCFD0[i].used = 0;
        }
        D_L03_00295564 = 1;
    }

    lowest = &D_L03_003DCFD0[0];
    lowestIndex = 0;
    for (i = 0; i < 8; i++) {
        ShockBoltData *bolt = &D_L03_003DCFD0[i];

        if (!bolt->used)
            return Claim(bolt, i, priority);
        if (bolt->priority < lowest->priority) {
            lowest = bolt;
            lowestIndex = i;
        }
    }

    if (lowest->priority < priority) {
        ShockBoltData_Clear__FUi(lowest->handle);
        return Claim(lowest, lowestIndex, priority);
    }
    return 0;
}
