/* ClankVehicle_SectionTranslate__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the remembered places of the vehicle along when its section of the track is
 * translated.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Predictor {
    VEC2 position;                  /* 0x00 */
    int data[13];
} Predictor;

typedef struct VehicleVars {
    char pad_00[0x78];
    VEC3 target;                    /* 0x78 */
    char pad_84[4];
    Predictor predictor;            /* 0x88 */
    VEC3 lastPos;                   /* 0xC4 */
} VehicleVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    VehicleVars *vars;              /* 0x58 */
} Moby;

extern void ClankVehicle_Moved__FP4Moby(Moby *self);

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Predictor_Translate(Predictor *predictor, const VEC3 *offset)
{
    predictor->position.x += offset->x;
    predictor->position.y += offset->z;
}

void ClankVehicle_SectionTranslate__FP4Moby(Moby *self)
{
    VehicleVars *vars = self->vars;
    VEC3 offset;

    ClankVehicle_Moved__FP4Moby(self);
    Vec3Sub(&offset, &self->pos, &vars->lastPos);
    Predictor_Translate(&vars->predictor, &offset);
    Vec3Add(&vars->target, &vars->target, &offset);
}
