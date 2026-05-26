# OpenOB Movement OBSE Plugin

This is a separate ezobse plugin codebase for TES3-feeling movement in TES4.
It was seeded from the LegStuff movement hook scaffold, but builds as its own
`OpenOBMovement.dll`.

Authority remains the Oblivion IDA database and the root plan at
`../../TES4_MovementDisciplines_IDA_Plan.md`.

## Architecture

- OBME custom effects and custom scripts are the gameplay activation layer.
- The player also has an INI-driven automatic activation path for testing,
  with OpenMW-derived movement speeds enabled by default without script wiring.
- Non-player actors have a separate INI-driven automatic activation path, so
  NPCs and creatures use the same decoded OpenMW speed correction path without
  per-actor script commands.
- This OBSE plugin owns per-actor movement state and performs the engine work:
  - post-state velocity hooks at `0x8967E5` and `0x896A68`;
  - pre-state desired-vector hook at `0x89638D`;
  - movement-vector extraction hook at `0x63C872`, around Oblivion's call to
    `0x4723A0`;
  - iterative final velocity repair at `0x896C0C`;
  - fall-impact guard at `0x5EFD4D` for Slowfall/Climbing only;
  - owner recovery from proxy metadata key `0x3E8`;
  - actor availability gates;
  - OpenMW-verified TES3 walk/run/swim speed mapping before vanilla state solving;
  - decoded jump-height impulse scaling before vanilla Jumping state consumption;
  - inherited Slowfall and first-pass Climbing scaffolding for compatibility.

Scripts should request state changes through OBSE commands. They should not
write controller fields directly.

## Build

This compiles as a Windows x86 OBSE DLL with a 32-bit MSVC toolchain.

```powershell
cmake -S . -B build -A Win32
cmake --build build --config Release
```

The command registration file now exposes OBSE `CommandInfo` records through
`SetOpcodeBase`/`RegisterCommand`, with runtime extraction routed through the
IDA-decoded `Script_ExtractArgs` at `0x4FAE80`.

`src/ObseCommands.cpp` uses opcode base `0x7080` from
`C:\src\Daggers_opcodes.csv`. The current command range is `0x7080..0x709D`.

## Command Surface

Registered commands for OBME/custom scripts:

- `SetGroundedWalkDiscipline actor magnitude desiredSpeed flags sourceId`
- `SetGroundedSpeedDiscipline actor magnitude walkDesiredSpeed runDesiredSpeed flags sourceId`
- `SetGroundedSpeedScaleDiscipline actor magnitude walkScale runScale flags sourceId`
- `ClearGroundedWalkDiscipline actor sourceId`
- `SetJumpDiscipline actor magnitude jumpHeightScale jumpImpulseCap flags sourceId`
- `ClearJumpDiscipline actor sourceId`
- `GetGroundedMovementMode actor`
- `GetGroundedDesiredSpeed actor`
- `GetGroundedVelocitySpeed actor`
- `GetGroundedSupportStatus actor`
- `GetGroundedActiveState actor`
- `GetGroundedPendingState actor`
- `GetGroundedEffectiveState actor`
- `GetGroundedSupportSlope actor`
- `GetGroundedSupportEndpoint0 actor`
- `GetGroundedSupportEndpoint1 actor`
- `GetGroundedControllerFlags actor`
- `GetGroundedSupportGate actor`
- `GetGroundedVerticalVelocity actor`
- `GetGroundedSupportNormalX actor`
- `GetGroundedSupportNormalY actor`
- `GetGroundedSupportNormalZ actor`
- `GetGroundedSupportVectorX actor`
- `GetGroundedSupportVectorY actor`
- `GetGroundedSupportVectorZ actor`
- `GetGroundedVanillaSpeed actor`
- `SetSlowfallDiscipline actor magnitude terminalSpeed flags sourceId`
- `ClearSlowfallDiscipline actor sourceId`
- `SetClimbingDiscipline actor magnitude climbSpeed flags sourceId`
- `ClearClimbingDiscipline actor sourceId`

State is source-aware. Clearing one spell/effect/source does not remove other
active sources on the same actor.

The DLL also creates/reads `Data\OBSE\Plugins\OpenOBMovement.ini`:

```ini
[General]
Real Life Speed=0

[Player]
bAutoGroundedSpeed=1
bUseOpenMWMovementSpeeds=1
fWalkScale=1.00
fRunScale=1.00
fWalkDesiredSpeed=0.0
fRunDesiredSpeed=0.0
bPostSolveSpeedClamp=1
bSyncAnimationSpeed=0
bScaleAnimationRootMotion=1
bAutoJump=1
fJumpHeightScale=0.65
fJumpImpulseCap=0.0

[Actors]
bAutoGroundedSpeed=1
bUseOpenMWMovementSpeeds=1
fWalkScale=1.00
fRunScale=1.00
fWalkDesiredSpeed=0.0
fRunDesiredSpeed=0.0
bSyncAnimationSpeed=0
bScaleAnimationRootMotion=1
bAutoJump=1
fJumpHeightScale=0.65
fJumpImpulseCap=0.0

[Creatures]
bEnableCreatureSpeed=0
bWolfSpeedAffectsMovement=1
bDeerSpeedAffectsMovement=1
bHorseSpeedAffectsMovement=1

[Debug]
bLog=1
bLogConfig=1
bLogHooks=1
bLogAutoSources=1
bLogAdjustments=1
bLogCommandRegistration=1
bLogCommandCalls=0
```

The automatic player source and automatic non-player actor source use the same
source-aware merge rules as script commands. Desired speed values of `0.0`
leave the absolute cap disabled. `bUseOpenMWMovementSpeeds=1` maps OpenMW's
TES3 NPC/creature walk, run, swim, encumbrance, sneak, and strafe formulas onto
Oblivion's decoded `sub_5E65B0` movement-speed selector, then applies that
ratio to the decoded controller desired vector. Scale values below `1.0` still
reduce the already selected walk/run vector as an extra cap. `Real Life Speed=1`
overrides the speed/jump sources and applies fixed controller caps of walk
`14.0`, run `37.0`, swim-walk `8.0`, swim-run `14.0`, and jump height cap
`4.5`. The `[Creatures]` section still gates automatic creature movement speed
under either Real Life setting. Command-call logging is disabled by default because
effect-update scripts can call commands every frame.

`bSyncAnimationSpeed` is disabled by default. IDA shows
`ActorAnimData+0xBC/+0xC0` are initialized to `1.0`, saved and loaded as actor
animation state, read by `0x476D10` while advancing active/blended sequence
offsets, and read by `0x4723A0` while extracting movement animation vectors.
Enabling this switch keeps the previous experimental behavior of scaling those
fields by the same factor applied to the desired walk/run vector, but it also
slows animation playback and can produce a slow-motion walk when walk speed is
lowered.

`bScaleAnimationRootMotion` is enabled by default. The hook at `0x63C872`
temporarily scales `ActorAnimData+0xBC/+0xC0` only while Oblivion's
`0x4723A0` extracts/clamps movement animation vectors, then restores the exact
prior values before animation playback or save/load state can observe them.
This uses the decoded root-motion clamp without slowing `0x476D10` sequence
offset advancement.

Telemetry commands are read-only. They expose decoded controller fields for
live tuning: movement mode from process flags, desired speed from `proxy+0x290`,
solved velocity from `proxy+0x2E0`, support status from `proxy+0x260`,
active/pending state from `proxy+0x1EC/+0x2A0`, controller flags from
`proxy+0x1F4`, support acceptance gate from `proxy+0x250`, vertical velocity
from `proxy+0x2E8`, support normal/vector outputs from `proxy+0x270/+0x280`,
support slope/endpoint height caches from `proxy+0x32C/+0x240/+0x244`, and
Oblivion's selected actor movement speed from `sub_5E65B0`.

## Movement Speed Correction

Grounded walking correction runs when the recovered actor is in ordinary
OnGround controller state. Swimming correction runs when the controller is in
Swimming state. `proxy + 0x2A0` is the pending state; when it contains the
transition sentinel `0x0B`, the active hk context state at `proxy + 0x1EC` is
used instead. The path rejects jumping, in-air, flying, projectile,
sit/sleep/mounted, dead, knockdown, blocking, and other locked action states
through the existing gates.

Support anchoring remains vanilla-owned. The plugin now exposes the decoded
support gate, normal, vector, slope, and endpoint-height caches for diagnosis,
but it does not write those fields.

It uses decoded vanilla movement intent from the actor process movement flags.
Swim path `0x800` selects swim walking/running, fly-speed path `0x2000` is
rejected, run intent `0x200` selects the run correction path, and otherwise walk
intent `0x100` selects the walk correction path. These flags are read through
process vtable `+0x2C0`, which returns the word stored at `process + 0x1FC`.
IDA confirms the general actor movement speed selector at `0x5E65B0` reads that
same process flag word, and AI movement code can toggle `0x200`/`0x100` through
the same process helper, so this path is shared by player, NPC, and creature
movement.

The strict telemetry mode still requires one or more direction bits in the low
nibble. The hook path can fall back to the decoded desired vector at
`proxy + 0x290/+0x294/+0x298` as direction proof, because that vector has
already been written by Oblivion immediately before the hook. When that vector
is nonzero and run/fly flags are absent, the hook treats the frame as walk, or
swim-walk when swim flag `0x800` is present, matching `sub_5E65B0`'s decoded
fallback to ordinary walk speed for non-swimming movement.

The movement speed discipline:

- runs at `0x89638D`, after Oblivion stores desired movement in
  `proxy + 0x290/+0x294/+0x298` and before any character state consumes it;
- runs a transient root-motion clamp at `0x63C872`, immediately around
  Oblivion's own `0x4723A0` movement-vector extraction;
- clamps the horizontal desired vector length for OnGround movement, and the
  full desired vector length for Swimming movement;
- optionally caps post-solve velocity to the corrected desired vector length
  after vanilla OnGround/Swimming handling has written `proxy + 0x2E0`;
- supports absolute controller-unit caps for walk and run;
- supports OpenMW-derived TES3 walk/run speed mapping for player, NPCs, and
  creatures. The verified OpenMW defaults are NPC walk
  `100 + Speed`, then `fEncumberedMoveEffect=0.3`, then
  `fSneakSpeedMultiplier=0.75` while sneaking. NPC run is
  `walk * (1.75 + 0.01 * Athletics)` when not sneaking. Creature walk is
  `5 + 0.01 * Speed * (300 - 5)`, creature run equals creature walk, and
  over-encumbered actors map to zero movement speed;
- supports OpenMW's current-speed multipliers for lateral-only movement
  (`0.75`) and swimming. Swim speed uses the selected walk/run base speed and
  OpenMW's default `fSwimRunBase=0.5` plus
  `0.01 * Athletics * fSwimRunAthleticsMult=0.1`, and the swimming correction
  scales the full desired/solved velocity vector instead of only horizontal
  movement;
- supports scale caps for walk and run, where scales below `1.0` reduce
  Oblivion's already skill-scaled desired speed instead of replacing the
  Speed/Athletics calculation;
- supports `Real Life Speed=1`, which ignores the OpenMW/scale/absolute-cap
  movement settings and script movement/jump sources, then applies fixed
  real-life controller caps to player, NPC, and creature movement unless a
  `[Creatures]` speed toggle excludes that creature's movement speed;
- preserves decoded actor animation playback multipliers
  `ActorAnimData+0xBC/+0xC0` by default, avoiding the slow-motion look when
  walk/run speed is lowered;
- still uses those decoded multipliers transiently during `0x4723A0` when
  `bScaleAnimationRootMotion=1`, so the OpenMW speed ratio also changes the
  extracted root-motion stride without slowing normal `0x476D10` playback;
- adds a `[Creatures]` speed section. `bEnableCreatureSpeed=0` disables the
  automatic movement-speed correction for all creature actors in both OpenMW
  and Real Life modes. The wolf, deer, and horse toggles apply the same
  movement-speed gate only to base forms whose editor ID contains `wolf`,
  `deer`, or `horse`. With `Real Life Speed=1`, toggled-on creatures receive
  the real-life movement caps; toggled-off creatures keep vanilla movement
  speed. The real-life jump cap remains separate from these speed toggles;
- leaves support normals, support flags, fall timer, and character state
  transitions to Oblivion's decoded OnGround/InAir/Swimming machinery, except
  for the optional post-solve velocity cap described above.

## Jump Correction

The jump implementation is deliberately narrow:

- `0x65AB40` computes vanilla jump height from `fJumpHeightMin/Max` and
  `proxy + 0x310`, then calls `0x890700`.
- `0x890700` writes state id `1` Jumping to `proxy + 0x2A0` and stores the
  hkFactor-scaled jump-height impulse at `proxy + 0x31C`.
- `0x8CFA80` is the Jumping state handler. It reads `abs(proxy + 0x31C)` before
  deriving the launch velocity and transitioning the controller to InAir.

`JumpDiscipline` therefore only reduces `proxy + 0x31C` while the controller is
already has pending Jumping state at `proxy + 0x2A0` in the pre-state hook
`0x89638D`. It does not force jump state, write vertical velocity directly, or
synthesize ground support.

## Units

Absolute movement `desiredSpeed` caps, Slowfall `terminalSpeed`, and Climbing
`climbSpeed` are controller/Havok velocity units. The IDA-confirmed conversion
point is `0x896371..0x896387`, where Oblivion divides packet movement by delta
time, multiplies by `hkFactor`, and writes the desired vector to
`proxy + 0x290`.

OpenMW speed mapping is unitless inside the hook: the plugin computes
`OpenMW movement speed / Oblivion sub_5E65B0 speed` and applies that ratio to
the controller desired vector already written by Oblivion. That avoids baking a
separate real-world meter conversion into the Havok controller path.

Real-life speed mode deliberately uses controller/Havok units. `hkFactor` is
IDA-observed at approximately `0.142876729`, and the live capsule height logs
line up with 10 Havok units per meter. The fixed real-life caps therefore map
to 1.40 m/s walk, 3.70 m/s run, 0.80 m/s swim-walk, 1.40 m/s swim-run, and a
0.45 m jump-height cap.
