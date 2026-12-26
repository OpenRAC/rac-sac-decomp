# Matching level bodies held back

These 85 functions (103,848 bytes) have a C source that links exactly at every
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

The third column names the form. It was sorted by keywords from the review
notes and is a guide, not a measurement; one function can have several forms.

| Function | Bytes | Form |
| --- | ---: | --- |
| `OperaMothra_Update__FP4Mobyf` | 5,596 | C++; a float as a one-member structure, inferred from the order of the memory accesses |
| `KudzuEye_ModifyJointsCallback__FP4Moby` | 3,820 | local that only the stack frame shows |
| `Cylinder_Draw__FUiPC4VEC3N21P20CylinderBendy_ConfigT1` | 2,776 | one vertex write in two forms; the uniform form needs a compiler route that is not published |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L01` | 2,608 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L03` | 2,608 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L05` | 2,608 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L24` | 2,608 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L29` | 2,608 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L02` | 2,604 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L04` | 2,604 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L09` | 2,604 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L11` | 2,604 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L17` | 2,604 | unused matrix that only the stack frame shows |
| `WEAPONLEVELUP_RenderMoby__FP13LevelUpWeapon_L30` | 2,604 | unused matrix that only the stack frame shows |
| `func_L01_12D340` | 2,604 | operation without a retail instruction |
| `CalculateBranches__13LightningTree` | 2,540 | one of three equal stores in another form; three plain stores need a compiler route that is not published |
| `Lvl07GearEventCtrl_Update__FP4Mobyf` | 2,292 | C++; a constant in a variable of its own, found by trying forms |
| `EmitParticles__FiPC22Confetti_SphereEmitteriff` | 1,984 | two wrapper functions that only move two constants; the plain form needs a compiler route that is not published |
| `Arena4Controller_Update__FP4Mobyf` | 1,916 | branch with equal bodies that leaves no test in the retail code |
| `Evaluate__24ApeAnimMergeOperatorNodef` | 1,832 | counter cleared twice; the retail code copies the first cleared value |
| `GadgetBotScanner_DrawEffect__FPC18DRAW_RenderContextPv` | 1,780 | operation without a retail instruction |
| `ZillaBotWave_Update__FP4Mobyf` | 1,776 | repeated or always-true test |
| `EnemyEliteCar_PostAnimCallback__FP4Moby` | 1,572 | self-copy in a helper, without a retail instruction |
| `func_FE_0417E8` | 1,544 | counter cleared twice; the retail code copies the first cleared value |
| `ExplosiveBee_Spawn__FP4MobyT0P4VEC4T2UiUi16ExplosiveBeeType_L03` | 1,536 | self-copy in a helper, without a retail instruction |
| `Kingpin_DrawDistanceMeter__FPv` | 1,520 | callee declared against its definition |
| `HoloKnuckles_UpdateHolo__FP4MobyRUiRUcRfPC20ClankPunchAnimConfigP16ANIM_ManipulatorT5_L01` | 1,448 | reads the entry before a list, as in the retail code |
| `Evaluate__22ApeAnimAddOperatorNodef` | 1,440 | counter cleared twice; the retail code copies the first cleared value |
| `WEAPON_Update__FP6PLAYERf` | 1,428 | equal branches; repeated or always-true test |
| `ICONHORMENU_CalculateSlotBoxAndColor__FP12tICONHORMENUUiP17HUD_BoundingBox16PUiT2N62` | 1,292 | operation without a retail instruction |
| `Lvl04GondalaCombatCtrl_SpawnWaveStuff__FP4Moby` | 1,212 | pointer to a member that only orders two loads |
| `Update__20ChuuninStealthAppearf` | 1,144 | unset value read, as in the retail code |
| `WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby` | 1,092 | unused array element that only the stack frame shows |
| `CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi` | 1,036 | unused local that only the stack frame shows |
| `Update__20CasinoGuard_GetClankf` | 1,028 | self-copy in a helper, without a retail instruction |
| `BoltThiefBomb_Update__FP4Mobyf` | 1,024 | self-copy in a helper, without a retail instruction |
| `ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0_L03` | 980 | read of an unset vector component, as in the retail code |
| `PiggyMeat_EatMeat__FP4MobyP6PLAYER` | 908 | operation without a retail instruction |
| `BOLTACTOR_ActorAnimate__FP12ACTOR_Troupe` | 896 | extra parameter without a trace in the retail code |
| `PostAnimCallback__9CardShootP4Moby` | 896 | unset value read, as in the retail code |
| `YetiBoulder_DrawCallback__FP4Moby` | 852 | unset value read, as in the retail code |
| `UpdateFireSubstate__24ExpatGuardState_EngagingP4Moby` | 848 | unset value read, as in the retail code |
| `MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi` | 840 | C++; unused empty object that only the stack frame shows |
| `KlunkGadgetbot_Climb__FP4Moby` | 788 | one local for two values |
| `OperaMothra_GetShootPos__FP4MobyUi` | 784 | unset value read, as in the retail code |
| `AmoeboidSmall_RemoveIntro__FP4Moby_L16` | 768 | read of an unset vector component, as in the retail code |
| `Amoeboid_RemoveIntro__FP4Moby_L16` | 768 | read of an unset vector component, as in the retail code |
| `GetDesiredSubState__16StrafeController` | 768 | unset value read, as in the retail code |
| `MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi` | 768 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_IntersectSphereBulletCollision__FPfP4VEC3P15CollSurfaceInfoPC4VEC3fiiP4Moby` | 764 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_CollideDownRayWithWorldGroupMask__FPfP15CollSurfaceInfoPC4VEC3fiiUi` | 760 | C++; unused empty object that only the stack frame shows |
| `Update__16WaitressSurprisef` | 728 | self-copy in a helper, without a retail instruction |
| `Update__17GemGuard_Surprisef` | 728 | self-copy in a helper, without a retail instruction |
| `Update__20CasinoGuard_Surprisef` | 728 | self-copy in a helper, without a retail instruction |
| `Arena3Dodgeball_Update__FP4Mobyf` | 720 | unset value read, as in the retail code |
| `ShardGunShell_Spawn__FP4MobyPC4VEC3P7MATRIX4_L03` | 708 | start value and a multiplication by one without a retail instruction |
| `Update__18CasinoGuard_GetHitf` | 692 | self-copy in a helper, without a retail instruction |
| `Update__21CasinoTouristSurprisef` | 692 | self-copy in a helper, without a retail instruction |
| `LASERBOLTBASE_ReflectInSphere__FPC4VEC3f` | 688 | self-copy in a helper, without a retail instruction |
| `Begin__11EnemyPatrol` | 684 | self-copy in a helper, without a retail instruction |
| `MOBYCOLL_CollideRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiP4Moby` | 648 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby` | 644 | C++; unused empty object that only the stack frame shows |
| `TieSlider_Update__FP4Mobyf` | 632 | value always replaced before use |
| `Lvl08ThornsSpawner_GetRadialPosition__FP4MobyP4VEC3T1` | 584 | extra parameter without a trace in the retail code |
| `FindFixedGlobals__19ApeLightInstanceMgr` | 516 | two branches with one body that the retail code holds once |
| `Begin__23SensorDogState_JumpDown` | 492 | unset value read, as in the retail code |
| `MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory` | 492 | C++; unused empty object that only the stack frame shows |
| `NefariousBomb_Launching__FP4Moby` | 492 | unset value read, as in the retail code |
| `MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory` | 488 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_FindMobyWithSphere__FPC4VEC3fiii25MobyFormCollisionCategoryUi` | 468 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_FindMobysWithDownRay__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory` | 448 | C++; unused empty object that only the stack frame shows |
| `MobyOffsetGlow_Update__FP8Particle` | 436 | value never read |
| `MOBYCOLL_FindMobysWithRay__FPP4MobyiPC4VEC3T2fiii25MobyFormCollisionCategory` | 424 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_FindMobyWithRay__FPC4VEC3T0fiii25MobyFormCollisionCategory` | 384 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_FindMobysInAABB_LowerUpper__FPP4MobyiPC4VEC3T2iii` | 372 | C++; unused empty object that only the stack frame shows |
| `LoadTableScalesIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv` | 348 | local that only the stack frame shows |
| `func_L01_1B8240` | 296 | operation without a retail instruction |
| `JackChaseBomb_Explode__FP4Moby` | 256 | address of a local taken without a trace in the retail code |
| `OperaShared_InitMoby__FP4MobyP22OperaSharedExposedData` | 204 | two branches with one body that the retail code holds once |
| `PLAYER_GetBaseMeleeDamage__FP6PLAYER` | 164 | two cases with one body that the retail code holds once |
| `GetDesiredState__14GadgetBotSwing` | 156 | two branches with one body that the retail code holds once |
| `Begin__10NoWalkFall` | 104 | self-copy in a helper, without a retail instruction |
| `aglPs2RenderSetMtlState__FP13sceVif1PacketRC15AglPs2BlitState` | 72 | unused local that only the stack frame shows |
| `_$_17AglPtlConstrainer` | 48 | operation without a retail instruction |
| `LOADER_LoadGdeFile__FP15WAD_FILE_HEADERb_L01` | 28 | helper without evidence in the retail code |

These 13 boot functions (14,048 bytes) are held back as well:

| Function | Bytes | Form |
| --- | ---: | --- |
| `func_0018A3C0` | 4,164 | locals that only the stack frame shows |
| `func_00153B38` | 2,236 | C++ in plain form; needs the compiler of the sound library, which is not a published route yet |
| `func_00166290` | 1,568 | two cases with one body that the retail code holds once |
| `func_00163250` | 1,508 | two cases with one body that the retail code holds once |
| `func_00128DA8` | 1,240 | one variable for four values, which the retail code keeps in one register |
| `func_00149590` | 1,164 | matches only with the compiler of `boot-frame-up` and the assembler of `rac5-pinned-mfc1`, a pair without a profile |
| `func_00166CF8` | 708 | two cases with one body that the retail code holds once |
| `func_0011CBC8` | 636 | one variable for two values, twice: the size of a half, then the pixels left out; the retail code keeps both in one register |
| `func_00194078` | 328 | `volatile` on a local copy that nothing else writes; the retail code reads the number twice from it |
| `func_00148860` | 168 | base table store without a retail instruction |
| `func_00174C28` | 124 | base table store without a retail instruction |
| `func_00162BF8` | 116 | always-false test without a retail instruction |
| `func_00162C70` | 88 | always-false test without a retail instruction |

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
