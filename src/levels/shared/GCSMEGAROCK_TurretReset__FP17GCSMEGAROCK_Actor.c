/* Adapted from GCSCORVETTE_TurretReset in OpenRAC/rac5-sm-decomp. */

struct Turret {
    unsigned char data[0x30];
};

struct Actor {
    unsigned char reserved[0x3B4];
    struct Turret turret[4];
};

extern void GCSENEMY_TurretReset__FP15GCSENEMY_Turret(struct Turret *turret);

void GCSMEGAROCK_TurretReset__FP17GCSMEGAROCK_Actor(struct Actor *actor)
{
    int index;
    for (index = 0; index < 4; ++index)
        GCSENEMY_TurretReset__FP15GCSENEMY_Turret(&actor->turret[index]);
}
