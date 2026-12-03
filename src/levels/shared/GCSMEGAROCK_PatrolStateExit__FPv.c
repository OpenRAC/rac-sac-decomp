/* Run the existing handlers in their original order. */

extern void GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(int);

void GCSMEGAROCK_PatrolStateExit__FPv(int argument1)
{
    GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(argument1 + 0x3e4);
    GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(argument1 + 0x3b4);
    GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(argument1 + 0x414);
    GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(argument1 + 0x444);
}
