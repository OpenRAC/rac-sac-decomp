/* ArenaLizardThugShot_StartCharge__FP4MobyPC4VEC3T1 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a shot for its owner and puts it in the charging state. Returns the shot,
 * or 0 when none could be created.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct LizardThugShotContent {
    struct Moby *owner;             /* 0x00 */
    char pad_04[4];
    int field_08;                   /* 0x08 */
    char pad_0C[4];
    unsigned char charging;         /* 0x10 */
} LizardThugShotContent;

typedef struct Moby {
    char pad_00[0x58];
    LizardThugShotContent *content; /* 0x58 */
} Moby;

extern Moby *ArenaLizardThugShot_CreateMoby__FPC4VEC3T0(const VEC3 *pos, const VEC3 *direction);

Moby *ArenaLizardThugShot_StartCharge__FP4MobyPC4VEC3T1(Moby *owner, const VEC3 *pos, const VEC3 *direction)
{
    Moby *shot = ArenaLizardThugShot_CreateMoby__FPC4VEC3T0(pos, direction);

    if (shot != 0) {
        LizardThugShotContent *content = shot->content;

        content->owner = owner;
        content->charging = 1;
        content->field_08 = 0;
    }
    return shot;
}
