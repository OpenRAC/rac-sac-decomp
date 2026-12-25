/* MOBY_GetDeathCount__FPC4MobyPUi -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the unique id of the moby among the 256 kill records of the current
 * level, gives its index to the caller when asked, and returns the 4-bit death
 * count stored for it. An id met for the first time takes the first free record
 * and counts 0, as does a moby whose type is not tracked.
 */

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char trackDeaths; /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;            /* 0x40 */
    char pad_44[0x18];
    unsigned int uid;          /* 0x5C */
} Moby;

typedef struct GlobalVars {
    char pad_00000[0x10B60];
    unsigned int deathIds[31][256];          /* 0x10B60, one row per level */
    unsigned char deathNibbles[31][128];     /* 0x18760, two counts in a byte */
} GlobalVars;

extern GlobalVars *pGV;
extern int G_levelId;

unsigned int MOBY_GetDeathCount__FPC4MobyPUi(const Moby *self, unsigned int *index)
{
    unsigned int i;
    unsigned int id;
    unsigned int count;

    if (self->type->trackDeaths == 1) {
        if (self->uid != 0) {
            for (i = 0; i < 256; i++) {
                id = pGV->deathIds[G_levelId][i];
                if (id == 0) {
                    pGV->deathIds[G_levelId][i] = self->uid;
                    break;
                }
                if (id == self->uid) {
                    count = pGV->deathNibbles[G_levelId][i >> 1];
                    if (i & 1) {
                        count >>= 4;
                    } else {
                        count &= 0xF;
                    }
                    if (index != 0) {
                        *index = i;
                    }
                    return count;
                }
            }
        }
    }
    return 0;
}
