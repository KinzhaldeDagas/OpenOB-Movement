# IDA Decode Notes

Authority: Oblivion IDA database. Current working instance: `9dyr`.

## Grounded Walking Hook

- `0x896371..0x896387` in `bhkCharacterController_Update` writes the desired
  movement vector to `proxy + 0x290/+0x294/+0x298`.
- The vector has already been divided by frame delta and multiplied by
  `hkFactor`, so it is in controller/Havok desired velocity units.
- `0x89638D` is a five-byte `call sub_8903D0` immediately after those writes
  and immediately before state-specific movement handling. This is the current
  OpenOB Movement pre-state hook point.
- The stolen call checks whether the current state is Swimming, Projectile, or
  Flying. The hook restores it by setting `ecx = esi`, calling `0x8903D0`, and
  returning to `0x896392` for the original `test al, al`.
- `0x890720` commits pending state `proxy + 0x2A0` into the hk character context
  active-state slot at `proxy + 0x1EC`, then resets `proxy + 0x2A0` to sentinel
  `0x0B`. Runtime logs showed normal grounded frames at the desired-vector hook
  with pending state `0x0B`; grounded logic must therefore use active state
  `proxy + 0x1EC` when pending state is sentinel.

## OnGround Consumption

- `bhkCharacterStateOnGround_Update` at `0x8CF3B0` reads `proxy + 0x290` as the
  desired velocity input to `bhkCharacterState_SolveVelocityToTarget`.
- The regular OnGround solver call at `0x8CF53E` uses:
  - basis A: `proxy + 0x2C0`
  - basis B / up: `proxy + 0x2B0`
  - current velocity: `proxy + 0x2E0`
  - desired local velocity: swizzled from `proxy + 0x290`
  - reference/bias velocity: `proxy + 0x280`
- After solving, OnGround performs its own support-basis projection and water
  height correction. The plugin therefore clamps the desired vector before this
  point and does not synthesize a ground snap, support flag, or vertical anchor
  velocity.
- `bhkCharacterState_SolveVelocityToTarget` at `0x91F430` solves in a local
  basis. Its input block uses slot `+0x40` as current velocity, slot `+0x50` as
  desired local velocity, slot `+0x60.x` as max local delta, and slot `+0x70` as
  reference/bias velocity. The solved world/Havok velocity is written through
  the second argument, which OnGround passes as `proxy + 0x2E0`.
- OnGround then projects/scales the solved velocity and multiplies final
  `proxy + 0x2E0` by `proxy + 0x324` at `0x8CF5FB`. The plugin can faithfully
  cap horizontal solved velocity after this vanilla output exists by comparing
  `proxy + 0x2E0/+0x2E4` against the already-adjusted desired vector length in
  `proxy + 0x290/+0x294`. This is not a support snap and does not write
  support status, support normal, position, or controller state.

## Walk Intent And Speed Source

- `HighProcess_GetMovementFlags` at `0x6285A0` returns the word at
  `process + 0x1FC`.
- The HighProcess vtable around the decoded entries is:
  - `+0x2C0`: read movement flags (`0x6285A0`)
  - `+0x2C4`: OR/clear helper for `process + 0x1FC` (`0x631B90`)
  - `+0x2C8`: replace movement flags (`0x631B50`)
  - `+0x2CC`: movement vector handoff into `MobileObject::Move` (`0x63C730`)
- `Player_OnInput` sets run intent bit `0x200` from AlwaysRun/run control
  before assembling directional movement.
- For each directional control, `Player_OnInput` adds/subtracts the decoded
  movement vector and sets bit `0x100` only when bit `0x200` is not present.
  The low nibble carries direction bits: `0x1` forward, `0x2` backward,
  `0x4` left, and `0x8` right.
- `sub_5E65B0` is the actor speed selector used by player input before vector
  handoff. It selects run when `0x200` is set, swim when `0x800` is set,
  fly-speed path when `0x2000` is set, and otherwise ordinary walk speed via
  `Calc_WalkSpeed` at `0x547C00`.
- The same `sub_5E65B0` selector is also used by AI movement callers, including
  path-following and package movement paths at `0x685140`, `0x688120`,
  `0x68A300`, and `0x68B640`. Those AI callers can build a nonzero movement
  vector while the process flag word has no low-nibble direction bits. For those
  frames, `sub_5E65B0` still falls through to ordinary walk speed whenever run,
  swim, and fly flags are absent.
- AI movement at `0x688120` toggles run/walk intent with actor movement-flag
  wrappers: `0x5E05F0(actor, 0x200)` clears run, and
  `0x5E0610(actor, 0x100)` sets walk. Both wrappers dispatch to process vtable
  `+0x2C4`, the same helper that ORs or clears bits in `process + 0x1FC`.
- `Calc_WalkSpeed` uses Speed actor value, encumbrance/carried weight,
  weapon-out state, sneak state, and the decoded movement game settings
  `fMoveCharWalkMin/Max`, `fMoveCreatureWalkMin/Max`,
  `fMoveEncumEffect`, `fMoveEncumEffectNoWea`, and `fMoveSneakMult`.
- `Calc_RunSpeed` at `0x547D00` starts from `Calc_WalkSpeed`, then applies
  `fMoveRunAthleticsMult * Athletics * 0.01 + fMoveRunMult`.
- The plugin calls `0x5E65B0` directly for read-only telemetry instead of
  reimplementing these walk/run/swim/fly formulas. This preserves Oblivion's
  package-target speed limiting, encumbrance, weapon-out, sneak, creature, and
  actor-value behavior.

## Jump Height Handoff

- `0x65AB40` is the actor jump entry observed in the TES4 database. It gets the
  character proxy through `MobileObject_GetCharProxy`, computes jump height from
  `fJumpHeightMin`, `fJumpHeightMax`, and the scalar at `proxy + 0x310`, then
  calls `0x890700`.
- `0x890700` is a two-write handoff: it stores state id `1` Jumping at
  `proxy + 0x2A0`, multiplies the height input by `hkFactor`, and writes the
  result to `proxy + 0x31C`.
- `0x8CFA80` is the Jumping state update. It sets controller flag `0x2000`,
  reads the runtime up/gravity basis from the controller context, reads
  `abs(proxy + 0x31C)`, combines it with `proxy + 0x328`, writes launch velocity
  at `proxy + 0x2E0`, and then transitions state id to `2` InAir.
- The faithful correction point is therefore the existing pre-state hook at
  `0x89638D`: the plugin can reduce `proxy + 0x31C` only while state id is
  Jumping, before `0x8CFA80` consumes it. The plugin must not call `0x890700`
  itself or replace Jumping state's velocity calculation.

## Animation Speed Handoff

- `0x63C730` is the process vtable `+0x2CC` movement-vector handoff. For the
  player it calls `Player_GetAnimData` at `0x65D750`; for non-player actors it
  calls actor vtable `+0x164`. The selected `ActorAnimData` is passed to
  `0x4723A0` before `MobileObject::Move`.
- `Player_GetAnimData(0)` returns the normal reference animation data through
  `TESObjectREFR_GetAnimData`; `Player_GetAnimData(1)` returns the player's
  third-person animation data at `player + 0x5CC`.
- `0x4723A0` copies the movement animation vector from `ActorAnimData
  +0x0C/+0x10/+0x14`. For non-creature ground movement groups `3..0x10`, it
  clamps that vector against the current sequence's `TESAnimGroup` movement
  length from `0x51AED0`, multiplied by `ActorAnimData +0xBC`. If a blended
  sequence at `ActorAnimData +0xAC` is active, it compares the same root-motion
  length multiplied by `ActorAnimData +0xC0`.
- `0x476D10` is the `ActorAnimData` update tick. It advances active sequence
  offset `NiControllerSequence +0x48` from begin time `+0x2C` using
  `ActorAnimData +0xBC`; the blended/secondary path uses `ActorAnimData
  +0xC0`. `0x6CA440`'s debug output identifies the relevant
  `NiControllerSequence` fields: `+0x28` frequency, `+0x2C` begin, `+0x30`
  end, and `+0x48` offset.

The implementation therefore synchronizes walking/running leg animation speed
by multiplying `ActorAnimData +0xBC/+0xC0` by the same grounded desired-vector
scale applied at `0x89638D`. The prior values are tracked per animation-data
object and restored when the grounded correction no longer applies. This avoids
writing `NiControllerSequence +0x28` directly and keeps support/contact
semantics outside the plugin.

## Current Implementation Rule

`GroundedWalk`/grounded speed correction modifies only
`proxy + 0x290/+0x294`, only while effective state id `0` OnGround is active
(`proxy + 0x2A0` unless it is sentinel `0x0B`, otherwise active state
`proxy + 0x1EC`), and only when the recovered actor's process flags show
decoded vanilla ground movement without `0x800` swim or `0x2000` fly-speed
path. Bit `0x200` selects the run correction path; otherwise bit `0x100`
selects the walk correction path in strict telemetry. At the desired-vector
hook, a nonzero `proxy + 0x290/+0x294` with no run/swim/fly flags also selects
walk, matching the decoded `sub_5E65B0` fallback used by AI path movement.

The desired vector has already passed through Oblivion's `sub_5E65B0` speed
selector and the downstream movement-vector handoff before the hook runs.
Scale-based correction therefore clamps against the current desired-vector
length, preserving vanilla Speed/Athletics/input scaling instead of
reimplementing those formulas in the plugin.

Runtime logs from the first player test showed automatic sources and jump
impulse correction firing, but no grounded desired-speed write. The corrected
grounded path keeps the strict process-flag decoder for telemetry, but lets the
hook use nonzero `proxy + 0x290/+0x294` as the direction proof when choosing a
walk/run correction mode. Swim/fly flags and the run bit still come from the
decoded process movement word; absent run/swim/fly bits fall through to walk in
the same way as `sub_5E65B0`.

Follow-up runtime logs showed many rejected grounded frames as pending state
`0x0B` with support flags `0x700`. That matches the `0x890720` state commit
pattern. The implementation now treats `proxy + 0x1EC` as the active state when
`proxy + 0x2A0` is sentinel, while preserving `proxy + 0x2A0 == 1` as the
authoritative jump-impulse handoff window.

The next decoded guardrail is a post-solve horizontal velocity cap. Desired
speed is still corrected before state dispatch. After OnGround solves velocity,
the post-state hook caps only horizontal `proxy + 0x2E0/+0x2E4` to the length of
the already-corrected desired vector. This addresses reference/bias/slope
projection preserving more horizontal speed than the corrected desired input,
while keeping vertical velocity and ground support entirely vanilla.

The automatic source path now has two INI scopes. `[Player]` applies only to
`PlayerRef`; `[Actors]` applies to every recovered non-player `Actor`, covering
NPC and creature controllers through the same metadata owner recovery key
`0x3E8` and `MobileObject_GetCharProxy` identity check. The movement semantics
do not branch by actor kind: both paths use the decoded process movement flags,
desired vector at `proxy + 0x290/+0x294`, and jump impulse at `proxy + 0x31C`.
Animation speed synchronization follows the same split: player first/third
person animation data are both updated when present, and non-player NPCs and
creatures use actor vtable `+0x164`.

## Runtime Telemetry Commands

The telemetry command surface exposes decoded controller fields for live OBME
tuning without adding new movement semantics:

- `GetGroundedMovementMode actor`: returns `0` none, `1` walk, `2` run from
  the decoded process movement flag word.
- `GetGroundedDesiredSpeed actor`: returns the horizontal length of
  `proxy + 0x290/+0x294`, the desired vector written at `0x896371..0x896387`.
- `GetGroundedVanillaSpeed actor`: returns the current selected actor movement
  speed from `sub_5E65B0`, including its decoded walk/run/swim/fly branch and
  package-target limiting behavior.
- `GetGroundedVelocitySpeed actor`: returns the horizontal length of
  `proxy + 0x2E0/+0x2E4`, the solved controller velocity after state handling.
- `GetGroundedSupportStatus actor`: returns `proxy + 0x260`, where
  `0x8AE100` writes support status `0`, `1`, or `2`.
- `GetGroundedControllerFlags actor`: returns `proxy + 0x1F4`; the decoded
  grounded flag is bit `0x100`.
- `GetGroundedSupportGate actor`: returns byte `proxy + 0x250`; the support
  transition block requires this byte to be zero before accepted support status
  `2` can set flag `0x100`.
- `GetGroundedVerticalVelocity actor`: returns `proxy + 0x2E8`.
- `GetGroundedSupportNormalX/Y/Z actor`: returns the normalized support normal
  output at `proxy + 0x270/+0x274/+0x278`.
- `GetGroundedSupportVectorX/Y/Z actor`: returns the support output vector at
  `proxy + 0x280/+0x284/+0x288`.

These commands are for observing Oblivion's own controller state while tuning
walk/run correction. They do not write support status, flags, position, or
state id.

## Command Registration

- Vanilla command lookup at `0x4FCA30` only owns the decoded vanilla ranges.
  The plugin does not patch those arrays.
- Runtime command argument extraction uses `Script_ExtractArgs` at `0x4FAE80`,
  matching the decoded fixed-parameter ABI and xOBSE `COMMAND_ARGS` layout.
- OBSE registration uses `OBSEInterface::SetOpcodeBase` and
  `OBSEInterface::RegisterCommand`. The current base is `0x7080`, assigned
  from `C:\src\Daggers_opcodes.csv` for `OpenOBMovement.dll`.

## Support Probe And Anchoring Fields

- `0x8AE890` wraps `0x8AE100` with a stack `hkAllCdPointCollector`; the caller
  passes the output block at `proxy + 0x260`.
- `0x8AE100` is the authoritative support classifier. It builds support/contact
  candidates, classifies them against up direction and slope tolerance, and
  writes support status/normal data to the output block.
- In `0x8AE100`, `hkSurfaceConstraintUtil_CalcSupportMotion` is used only for
  support classification. The output block is:
  - `out + 0x00`: status (`0` no usable support, `1` rejected by slope,
    `2` accepted support)
  - `out + 0x10`: accumulated then normalized support normal
  - `out + 0x20`: averaged support output vector
- The main controller update at `0x8968D5..0x896A22` clears internal collision
  update flag `0x10000`, checks `proxy + 0x260 == 2`, then also requires byte
  `proxy + 0x250 == 0`. Only then can accepted support set controller flag
  `0x100`; otherwise the block clears `0x100`. If `0x2000` is set, additional
  jump-transition logic can still suppress the accepted-support result based on
  prior support bits and velocity. The plugin only observes this path.
- `0x8939B0` updates smoothed support slope/tilt at `proxy + 0x32C` by sampling
  cached capsule endpoint heights `proxy + 0x240/+0x244`, dividing their height
  delta by capsule height `proxy + 0x3A4`, converting the ratio with `atan`,
  clamping the angle, and smoothing with response factor `proxy + 0x330`.
- The current implementation treats these support fields as read-only
  telemetry. It does not synthesize accepted support, endpoint heights, support
  normal, slope angle, or position correction.
