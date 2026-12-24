# Matching level bodies held back

These 67 functions (116,484 bytes) have a C source that links exactly at every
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

The third column names the form. It was sorted by keywords from the review
notes and is a guide, not a measurement; one function can have several forms.

| Function | Bytes | Form |
| --- | ---: | --- |
| `func_L03_185C48` | 28,352 | dead counter or const assignment in a static initialiser |
| `func_L14_1855D8` | 27,936 | dead counter or const assignment in a static initialiser |
| `func_L01_12D340` | 2,604 | operation without a retail instruction |
| `__14DrawObjManager_L03` | 2,428 | empty loop that the retail code performs |
| `__14DrawObjManager_L09` | 2,412 | empty loop that the retail code performs |
| `__14DrawObjManager_L05` | 1,980 | empty loop that the retail code performs |
| `__14DrawObjManager_L24` | 1,980 | empty loop that the retail code performs |
| `__14DrawObjManager_L16` | 1,972 | empty loop that the retail code performs |
| `__14DrawObjManager_FE` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L01` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L20` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L29` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L31` | 1,964 | empty loop that the retail code performs |
| `__14DrawObjManager_L11` | 1,956 | empty loop that the retail code performs |
| `__14DrawObjManager_L17` | 1,956 | empty loop that the retail code performs |
| `__14DrawObjManager_L30` | 1,956 | empty loop that the retail code performs |
| `__14DrawObjManager_L02` | 1,948 | empty loop that the retail code performs |
| `__14DrawObjManager_L04` | 1,948 | empty loop that the retail code performs |
| `Arena4Controller_Update__FP4Mobyf` | 1,916 | branch with equal bodies that leaves no test in the retail code |
| `ZillaBotWave_Update__FP4Mobyf` | 1,776 | repeated or always-true test |
| `WEAPON_Update__FP6PLAYERf` | 1,428 | equal branches; repeated or always-true test |
| `SetRenderState__15AglRenderTarget` | 1,300 | empty loop that the retail code performs |
| `WrenchShared_UpdateSpheres__FP12WrenchSharedP4VEC3P4Moby` | 1,092 | unused array element that only the stack frame shows |
| `CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi` | 1,036 | unused local that only the stack frame shows |
| `BoltThiefBomb_Update__FP4Mobyf` | 1,024 | self-copy in a helper, without a retail instruction |
| `GBEmitter_Update__FP4Mobyf` | 1,008 | empty loop that the retail code performs |
| `ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0_L03` | 980 | read of an unset vector component, as in the retail code |
| `Evaluate__18ApePointMassSolverif` | 964 | empty loop that the retail code performs |
| `LoadTableColorsIFFCB__20AglEmitPropertiesMgrRQ23IFF7CReaderPv` | 932 | empty loop that the retail code performs |
| `PiggyMeat_EatMeat__FP4MobyP6PLAYER` | 908 | operation without a retail instruction |
| `AmoeboidSmall_RemoveIntro__FP4Moby_L16` | 768 | read of an unset vector component, as in the retail code |
| `Amoeboid_RemoveIntro__FP4Moby_L16` | 768 | read of an unset vector component, as in the retail code |
| `MOBYCOLL_CollideOrDamageRayWithGrid__FPfP15CollSurfaceInfoPP4MobyPC4VEC3T3fiiUi` | 768 | value never read |
| `HUDDIAG_Update__FUi` | 756 | empty loop that the retail code performs |
| `func_L01_016A08` | 688 | unset pointer copied, as in the retail code |
| `Begin__11EnemyPatrol` | 684 | self-copy in a helper, without a retail instruction |
| `MOBYCOLL_CollideRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiP4Moby` | 648 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby` | 644 | C++; unused empty object that only the stack frame shows |
| `TieSlider_Update__FP4Mobyf` | 632 | value always replaced before use |
| `MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory` | 492 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory` | 488 | C++; unused empty object that only the stack frame shows |
| `MobyOffsetGlow_Update__FP8Particle` | 436 | value never read |
| `BeginMaterial__Q217Shader_ScreenWarp20AglShader_ScreenWarpP11AglMaterial` | 428 | empty loop that the retail code performs |
| `MOBYCOLL_FindMobysWithRay__FPP4MobyiPC4VEC3T2fiii25MobyFormCollisionCategory` | 424 | C++; unused empty object that only the stack frame shows |
| `MOBYCOLL_FindMobyWithRay__FPC4VEC3T0fiii25MobyFormCollisionCategory` | 384 | C++; unused empty object that only the stack frame shows |
| `__19AglRenderTargetBaseP10AglTexture` | 372 | empty loop that the retail code performs |
| `__19AglRenderTargetBase20AglRenderTargetEType` | 364 | empty loop that the retail code performs |
| `func_L01_1B8240` | 296 | operation without a retail instruction |
| `__8AglLight` | 284 | empty loop that the retail code performs |
| `GLOBALVARS_SelectNextWeaponWithAmmo__FUii_L01` | 272 | two writes without a sequence point |
| `JackChaseBomb_Explode__FP4Moby` | 256 | address of a local taken without a trace in the retail code |
| `adler32_combine` | 244 | library text without its notice |
| `HUDHEALTHBAR_Render__Fv` | 236 | empty loop that the retail code performs |
| `SecurityLaserRotating_Goop__FP4Moby_L01` | 224 | callee declared void against its definition |
| `sceGszbufaddr` | 200 | `volatile` on memory whose other writer is not shown |
| `Spore_InitType__FP8MobyType` | 196 | callee declared void against its definition |
| `_sceCdSC` | 176 | `volatile` on memory whose other writer is not shown |
| `GetBoneMtxArray__11ApeSkeleton` | 128 | empty loop that the retail code performs |
| `Skier_Moved__FP4Moby` | 124 | empty loop that the retail code performs |
| `Snowmobile_Moved__FP4Moby` | 124 | empty loop that the retail code performs |
| `aglPs2RenderSetMtlState__FP13sceVif1PacketRC15AglPs2BlitState` | 72 | unused local that only the stack frame shows |
| `func_FE_0AD490` | 72 | empty loop that the retail code performs |
| `HUD_UpdateForcedModeCounter__Fv` | 68 | two writes without a sequence point |
| `_$_17AglPtlConstrainer` | 48 | operation without a retail instruction |
| `__register_frame_info` | 40 | libgcc text, origin to confirm |
| `__register_frame_info_table` | 40 | libgcc text, origin to confirm |
| `OperaShared_Init__Fv` | 28 | `volatile` on memory whose other writer is not shown |

Two boot functions are held back as well: `func_00166290` (1,568 bytes) and
`func_00166CF8` (708 bytes). Each needs two `switch` cases with the same body
where the retail code holds one copy.

## Published sources with a similar form

These proved sources of the same lot also keep such an operation, because the
retail code performs it. The list holds the clear cases from the review notes
and is not complete. In addition, many sources store a base virtual table and
then the derived one, as inlined C++ constructors do. The maintainer accepted
the form on 2026-12-22, under the conditions given in `AGENTS.md`.

| Form | Sources |
| --- | --- |
| A value or result that is never read | `ClankSnowboard_Moved__FP4Moby`, `EnemyVan_Moved__FP4Moby`, `LoadHdrIFFCB__9ApePVSMgrRQ23IFF7CReaderPv`, `ANIM_ApplyManipulators__FP10ANIM_Mixerb`, `ExpatGuard_TypePreDrawBegin__FPC8MobyType`, `GCSMAXI_Init__Fv`, `sceScfGetLanguage`, `func_L02_00DB68` |
| A store or loop without effect | `DamIntro_Update__FP4Mobyf`, `VOTrigger_Update__FP4Mobyf`, `PlayAnimBlend__17ApeAnimCompositorUi…` (2 versions), `ArenaLizardThug_KickoffMoby__FP4MobyN20Pv`, `Reset__Q23IFF7CReader`, `WEAPON_Init__FP6PLAYER` |
| A redundant or repeated test | `Lvl02StartCam_Update__FP4Mobyf`, `Lvl04StartCam_Update__FP4Mobyf`, `GasTrapController_Update__FP4Mobyf`, `SCRNVENDOR_ProcessPurchase__Fv`, `EnemyCar_UpdateNormal__FP4MobyT0PC4VEC3i`, `EnemyEliteSpeedBoat_UpdateNormal__FP4MobyT0PC4VEC3i`, `func_L01_138130`, `BOLTACTOR_ActorDestroy__FP12ACTOR_Troupe`, `BOLTCRANK_GetDirection__FP7RATCHET` |
| An empty branch | `PlasmaWhip_Update__FP4Mobyf` |
| Two branches or cases with the same body | `UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi_…` (12 versions), `OmniKeyController_Input__FP4Moby`, `SuckCannonCometShared_Update__FP4Mobyf`, `Find__11ApeIDefBaseRC10ApeHashStr15ApeEBaseObjType` |
