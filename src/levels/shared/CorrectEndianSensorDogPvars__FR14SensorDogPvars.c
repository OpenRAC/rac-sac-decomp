/* CorrectEndianSensorDogPvars__FR14SensorDogPvars -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the byte order of the sensor dog's variables: its navigation data, the
 * links to other objects and three 32-bit fields.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

struct Navigate {
    char data[0x34];
};

struct MobyLink {
    int value;
};

struct CurveLink {
    int value;
};

struct TriggerLink {
    int value;
};

struct SensorDogPvars {
    struct Navigate navigate;               /* 0x00 */
    struct MobyLink link_34;                /* 0x34 */
    struct CurveLink curves[4];             /* 0x38 */
    struct MobyLink link_48;                /* 0x48 */
    char pad_4C[0x8];
    struct MobyLink link_54;                /* 0x54 */
    struct TriggerLink trigger;             /* 0x58 */
    unsigned int field_5C;                  /* 0x5C */
    unsigned int field_60;                  /* 0x60 */
    unsigned int field_64;                  /* 0x64 */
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

static __inline__ void Reverse32(unsigned int *field)
{
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *field = w.value;
}

extern void CorrectEndianNavigate__FR8Navigate(struct Navigate *navigate);
extern void CorrectEndianMobyLink__FR8MobyLink(struct MobyLink *link);
extern void CorrectEndianCurveLink__FR9CurveLink(struct CurveLink *link);
extern void CorrectEndianTriggerLink__FR11TriggerLink(struct TriggerLink *link);

void CorrectEndianSensorDogPvars__FR14SensorDogPvars(struct SensorDogPvars *pvars)
{
    CorrectEndianNavigate__FR8Navigate(&pvars->navigate);
    CorrectEndianMobyLink__FR8MobyLink(&pvars->link_34);
    CorrectEndianCurveLink__FR9CurveLink(&pvars->curves[0]);
    CorrectEndianCurveLink__FR9CurveLink(&pvars->curves[1]);
    CorrectEndianCurveLink__FR9CurveLink(&pvars->curves[2]);
    CorrectEndianCurveLink__FR9CurveLink(&pvars->curves[3]);
    CorrectEndianMobyLink__FR8MobyLink(&pvars->link_48);
    CorrectEndianMobyLink__FR8MobyLink(&pvars->link_54);
    CorrectEndianTriggerLink__FR11TriggerLink(&pvars->trigger);
    Reverse32(&pvars->field_5C);
    Reverse32(&pvars->field_60);
    Reverse32(&pvars->field_64);
}
