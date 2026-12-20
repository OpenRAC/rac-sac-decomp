/* CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars -- 988 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of each of the thirteen 32-bit fields of the spawner pvars.
 */

struct FlyingCarSpawnerPvars {
    char pad_00[4];
    unsigned int field[13]; /* 0x04 */
};

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

static inline void Reverse32(unsigned int *field)
{
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *field = w.value;
}

void CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars(struct FlyingCarSpawnerPvars *pvars)
{
    Reverse32(&pvars->field[0]);
    Reverse32(&pvars->field[1]);
    Reverse32(&pvars->field[2]);
    Reverse32(&pvars->field[3]);
    Reverse32(&pvars->field[4]);
    Reverse32(&pvars->field[5]);
    Reverse32(&pvars->field[6]);
    Reverse32(&pvars->field[7]);
    Reverse32(&pvars->field[8]);
    Reverse32(&pvars->field[9]);
    Reverse32(&pvars->field[10]);
    Reverse32(&pvars->field[11]);
    Reverse32(&pvars->field[12]);
}
