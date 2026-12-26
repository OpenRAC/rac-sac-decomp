# Matching level bodies held back

These 33 functions (40,884 bytes) have a C source that links exactly at every
placement, but the source is not in the repository: it needs a form that the
project does not accept, or not without the maintainer's agreement. The
functions whose redundant operation is visible in the retail code were added
after the decision below; what is left needs another form or another decision.

On 2026-12-22 the maintainer accepted a redundant operation that the retail
code itself performs (`AGENTS.md`, "Source methods of the sibling projects").
A function held back only for that reason can now be added, once its source is
reviewed against both conditions. A function held back for another reason, such
as the origin of a library text, still needs its own decision.

On 2026-12-24 the maintainer accepted, under the same two conditions, an empty
loop that the retail code itself performs. The functions listed below with only
that form can now be proposed, once each source is reviewed against both
conditions; they stay in the table until their source is added.

On 2026-12-25 the maintainer accepted, under the same two conditions, a read or
a copy of a value that the retail code itself leaves unset. The level and boot
functions listed below with only that form can now be proposed in the same way.

On 2026-12-26 the maintainer accepted three forms that leave only a trace in
the retail code: a variable or object that only the stack frame shows, two
cases with one body that the compiler joined, and, as the last resort, an
operation without effect that the compiler removed. `AGENTS.md` gives the
conditions and [inferred-forms.md](inferred-forms.md) lists the functions that
use one. A function listed below with only such a form can now be proposed once
its source is exact with a published compiler profile and meets the conditions.

The third column names the form. It was sorted by keywords from the review
notes and is a guide, not a measurement; one function can have several forms.

| Function | Bytes | Form |
| --- | ---: | --- |
| `OperaMothra_Update__FP4Mobyf` | 5,596 | C++; a float as a one-member structure, inferred from the order of the memory accesses |
| `Lvl07GearEventCtrl_Update__FP4Mobyf` | 2,292 | C++; a constant in a variable of its own, found by trying forms |
| `Arena2Controller_Update__FP4Mobyf` | 2,180 | one variable for two numbers: the tubes to turn on, then the pours of acid that are left |
| `Arena4Controller_Update__FP4Mobyf` | 1,916 | branch with equal bodies that leaves no test in the retail code |
| `Evaluate__24ApeAnimMergeOperatorNodef` | 1,832 | counter cleared twice; the retail code copies the first cleared value |
| `GadgetBotScanner_DrawEffect__FPC18DRAW_RenderContextPv` | 1,780 | operation without a retail instruction |
| `ZillaBotWave_Update__FP4Mobyf` | 1,776 | repeated or always-true test |
| `EnemyEliteCar_PostAnimCallback__FP4Moby` | 1,572 | self-copy in a helper, without a retail instruction |
| `ExplosiveBee_Spawn__FP4MobyT0P4VEC4T2UiUi16ExplosiveBeeType_L03` | 1,536 | self-copy in a helper, without a retail instruction |
| `Kingpin_DrawDistanceMeter__FPv` | 1,520 | callee declared against its definition |
| `ICONHORMENU_CalculateSlotBoxAndColor__FP12tICONHORMENUUiP17HUD_BoundingBox16PUiT2N62` | 1,292 | operation without a retail instruction |
| `Lvl04GondalaCombatCtrl_SpawnWaveStuff__FP4Moby` | 1,212 | one-element array for a float, inferred from the order of a store and a load; the first of three equal loops written as a test and a do loop |
| `Update__20ChuuninStealthAppearf` | 1,144 | unset value read, as in the retail code |
| `WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby` | 1,092 | unused array element that only the stack frame shows |
| `Update__20CasinoGuard_GetClankf` | 1,028 | self-copy in a helper, without a retail instruction |
| `BoltThiefBomb_Update__FP4Mobyf` | 1,024 | self-copy in a helper, without a retail instruction |
| `PiggyMeat_EatMeat__FP4MobyP6PLAYER` | 908 | operation without a retail instruction |
| `PostAnimCallback__9CardShootP4Moby` | 896 | unset value read, as in the retail code |
| `YetiBoulder_DrawCallback__FP4Moby` | 852 | unset value read, as in the retail code |
| `UpdateFireSubstate__24ExpatGuardState_EngagingP4Moby` | 848 | unset value read, as in the retail code |
| `MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi` | 840 | C++; unused empty object that only the stack frame shows |
| `KlunkGadgetbot_Climb__FP4Moby` | 788 | one local for two values |
| `OperaMothra_GetShootPos__FP4MobyUi` | 784 | unset value read, as in the retail code |
| `AmoeboidSmall_RemoveIntro__FP4Moby_L16` | 768 | read of an unset vector component, as in the retail code |
| `Amoeboid_RemoveIntro__FP4Moby_L16` | 768 | read of an unset vector component, as in the retail code |
| `GetDesiredSubState__16StrafeController` | 768 | unset value read, as in the retail code |
| `Lvl04GondolaChaseCtrl_TypePostReset__FP8MobyType` | 748 | local for the next mode, set and stored at once; without it the constant 2 is shared with the comparison of the stage |
| `Arena3Dodgeball_Update__FP4Mobyf` | 720 | unset value read, as in the retail code |
| `ShardGunShell_Spawn__FP4MobyPC4VEC3P7MATRIX4_L03` | 708 | start value and a multiplication by one without a retail instruction |
| `Begin__11EnemyPatrol` | 684 | self-copy in a helper, without a retail instruction |
| `Begin__23SensorDogState_JumpDown` | 492 | unset value read, as in the retail code |
| `NefariousBomb_Launching__FP4Moby` | 492 | unset value read, as in the retail code |
| `LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb_L01` | 28 | helper without evidence in the retail code |

These 6 boot functions (9,100 bytes) are held back as well:

| Function | Bytes | Form |
| --- | ---: | --- |
| `func_0018A3C0` | 4,164 | locals that only the stack frame shows |
| `func_00166290` | 1,568 | one variable for two values, in both halves: the flags of the result, then the speaker bits of the entry; the retail code keeps both in one register |
| `func_00128DA8` | 1,240 | one variable for four values, which the retail code keeps in one register |
| `func_00149590` | 1,164 | matches only with the compiler of `boot-frame-up` and the assembler of `rac5-pinned-mfc1`, a pair without a profile |
| `func_0011CBC8` | 636 | one variable for two values, twice: the size of a half, then the pixels left out; the retail code keeps both in one register |
| `func_00194078` | 328 | `volatile` on a local copy that nothing else writes; the retail code reads the number twice from it |

## Published sources with a similar form

These proved sources of the same lot also keep such an operation, because the
retail code performs it. The list holds the clear cases from the review notes
and is not complete. In addition, many sources store a base virtual table and
then the derived one, as inlined C++ constructors do. The maintainer accepted
the form on 2026-12-22, under the conditions given in `AGENTS.md`.

Many vector sources build a result in a temporary on the stack that nothing
reads again, or copy the fourth component of a vector without setting it. The
retail code has these stores and copies; they come from the operators of the
engine's vector classes, which return their result by value.

| Form | Sources |
| --- | --- |
| A value or result that is never read | `ClankSnowboard_Moved__FP4Moby`, `EnemyVan_Moved__FP4Moby`, `LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv`, `ANIM_ApplyManipulators__FP10ANIM_Mixerb`, `ExpatGuard_TypePreDrawBegin__FPC8MobyType`, `GCSMAXI_Init__Fv`, `sceScfGetLanguage`, `func_L02_00DB68` |
| A store or loop without effect | `DamIntro_Update__FP4Mobyf`, `VOTrigger_Update__FP4Mobyf`, `PlayAnimBlend__17ApeAnimCompositorUi…` (2 versions), `ArenaLizardThug_KickoffMoby__FP4MobyN20Pv`, `Reset__Q23IFF7CReader`, `WEAPON_Init__FP6PLAYER` |
| A redundant or repeated test | `Lvl02StartCam_Update__FP4Mobyf`, `Lvl04StartCam_Update__FP4Mobyf`, `GasTrapController_Update__FP4Mobyf`, `SCRNVENDOR_ProcessPurchase__Fv`, `EnemyCar_UpdateNormal__FP4MobyT0PC4VEC3i`, `EnemyEliteSpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i`, `func_L01_138130`, `BOLTACTOR_ActorDestroy__FP12ACTOR_Troupe`, `BOLTCRANK_GetDirection__FP7RATCHET` |
| An empty branch | `PlasmaWhip_Update__FP4Mobyf` |
| Two branches or cases with the same body | `UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi_…` (12 versions), `OmniKeyController_Input__FP4Moby`, `SuckCannonCometShared_Update__FP4Mobyf`, `Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType` |
