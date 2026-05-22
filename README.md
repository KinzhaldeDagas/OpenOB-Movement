# OpenOB Movement

Standalone movement-plugin workspace for implementing a TES3-style walking
experience in TES4.

The active codebase is in `ezobse/` and builds to `OpenOBMovement.dll`.
It adds source-aware grounded walking and jump correction disciplines. The
default player and non-player actor paths are driven by
`Data\OBSE\Plugins\OpenOBMovement.ini`, so OpenMW-derived TES3 walk/run
speed mapping and jump-height reduction can affect the player, NPCs, and
creatures without OBME script wiring.

The INI also exposes `[General] Real Life Speed=1`. When enabled, that mode
ignores the normal OpenMW/scale/absolute-cap movement settings and applies fixed
real-life walk, run, swim, and jump caps to player and non-player actors.

Grounded and swimming movement project the decoded desired walk/run vector
before Oblivion's vanilla movement state consumes it. OpenMW's NPC/creature
Speed, Athletics, encumbrance, sneak-speed, swim, and strafe formulas are
mapped onto Oblivion's decoded `sub_5E65B0` movement-speed selector instead of
using a separate unit conversion. The plugin only scales decoded
`ActorAnimData+0xBC/+0xC0`
transiently around `0x4723A0` root-motion extraction, then restores those
fields before normal animation playback observes them. AI pathing frames that
carry a nonzero desired vector but no direction bits still fall through to
walk, matching `sub_5E65B0`. Jump correction reduces the decoded vanilla
jump-height impulse at `proxy + 0x31C` while the controller is already in
Jumping state. Ground support, velocity projection, and state transitions
remain owned by the decoded TES4 controller path.
