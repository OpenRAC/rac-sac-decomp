struct Vec3;

struct PickupTroupe {
    unsigned char fields[0x3C];
};

extern struct PickupTroupe D_L24_3A5B70[];
extern void GCSPICKUPMODEL_Emit__FP21GCSPICKUPMODEL_TroupePC4VEC3(
    struct PickupTroupe *troupe, const struct Vec3 *position);

void GCSPICKUPMODEL_Emit__F17GCS_PickupModelIDPC4VEC3(int model, const struct Vec3 *position)
{
    GCSPICKUPMODEL_Emit__FP21GCSPICKUPMODEL_TroupePC4VEC3(&D_L24_3A5B70[model], position);
}
