/* Run the existing handlers in their original order. */

extern void GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(int);

void GCSTRAWLER_IdleStateExit__FPv(int argument1)
{
    GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(argument1 + 0x2e4);
    GCSENEMY_TurretDeactivate__FP15GCSENEMY_Turret(argument1 + 0x314);
}
