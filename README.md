# ✋ Magic Hands — Unreal Engine 5 Gameplay Code (C++)

> Cast spells with your bare hands. Your webcam tracks your hands, the game turns them into magic.

**Magic Hands** is a gesture-controlled magic game built in **Unreal Engine 5**. You stand in front of a webcam, your real hands appear in the game as a pair of 3D hands, and specific gestures cast spells: a laser ray, a fireball, a lightning strike, a cutting slash.

This repository contains the **C++ gameplay code** (the `Source/` folder) of the Unreal project. The hand-tracking side, written in Python with OpenCV and MediaPipe, lives in its own repository: **[Magic Hands — Python tracking module](https://github.com/IsRedHawk/HandsGestures)**.

<!-- Add a GIF or screenshot here: ![Demo](docs/demo.gif) -->

> **Note:** only the source code is published here. Content assets (meshes, Niagara effects, sounds, Blueprints) and the `.uproject` file are not included, so this repository is meant to be read, not opened as a ready-to-run project.

---

## Features

- **Live hands in 3D.** Hand landmarks from the webcam drive a skeletal hand mesh: every finger bone is bent from the tracked pose, with a dedicated calibration for each finger and a custom thumb closure.
- **Casting mode.** Pointing with your index finger slows time, darkens the screen edges with a vignette and shows a crosshair, so you can aim calmly before casting.
- **Spell system.** Each spell is an Actor with Niagara effects and audio, spawned and initialised by a central caster component.
- **Aiming.** The crosshair direction is traced into the world, and each spell checks minimum distance and obstacles before firing.
- **Destruction.** The laser breaks fractured objects using Chaos Geometry Collections (strain and a radial impulse at the impact point).
- **Playable character.** First-person movement, look and jump with Enhanced Input, so the hands live inside a normal character.

## Architecture

```
 Python tracking module ──TCP──►  UMagicHandsSubsystem
                                    │  GetHandData()            ┌──────────────────────┐
                                    ├─ OnMagicGesture ─────────►│ UMagicCasterComponent│──► AMagicSpellActor
                                    └─ OnMagicCut ─────────────►│    (casting state)   │     (Niagara + audio)
                                    │                           └──────────────────────┘
                                    ▼
                          UMagicHandComponent ──► skeletal hand meshes on AMagicHandsPawn
```

| Class                   | Role                                                                                                   |
|-------------------------|--------------------------------------------------------------------------------------------------------|
| `UMagicHandsSubsystem`  | Game Instance subsystem and tickable object. Receives hand data and gesture events from Python and exposes them through `GetHandData` and two delegates (`OnMagicGesture`, `OnMagicCut`). |
| `UMagicHandComponent`   | Converts the landmarks of one hand into finger bone rotations, with per-finger calibration data, palm orientation and visibility handling. |
| `AMagicHandsPawn`       | The player character (`ACharacter`): camera, left and right hand meshes, Enhanced Input, and helper to read hand socket positions for spells. |
| `UMagicCasterComponent` | The brain of the magic: a state machine (`Idle` / `Casting`) handling time dilation, vignette, crosshair, aim point and spell spawning. |
| `AMagicSpellActor`      | Base class for all spells: Niagara and audio components, `InitSpell(Start, End, Hit)`, lifetime. Each spell is a Blueprint child with its own effects. |
| `AMagicHandsGameMode`   | Game mode that sets the pawn.                                                                          |

### Design decisions

- **The game doesn't know about the camera.** It only consumes landmarks and events through the subsystem, so the tracking side can change without touching gameplay.
- **Decisions and effects are separate.** The caster decides *whether* and *where* a spell happens; the spell actor only knows *how it looks*. Adding a spell means a new Blueprint child, not new casting logic.
- **Data-driven spells.** Effects, sounds and durations are configured in Blueprint children and exposed properties, not hard-coded.
- **Time dilation done properly.** Slow motion applies to the world, while the player, the timers and the hands keep real-time speed through compensated dilation.
- **Encapsulation.** Components expose getters and setters rather than public members, and weak pointers guard against dangling references.

## Spells

| Spell       | Start                 | End / target            | Min. distance | Status        |
|-------------|-----------------------|-------------------------|---------------|---------------|
| **Ray**     | Index fingertip       | Aim point (sky is fine) | 2 m           | ✅ Done        |
| **Fire**    | Above the palm        | Aim point (projectile)  | 5 m           | 🔜 Planned     |
| **Thunder** | Above the target      | Aim point (needs a hit) | 5 m           | 🔜 Planned     |
| **Cut**     | Line drawn by the user| Object in front         | 2 m           | 🔜 Planned     |

If an obstacle is in the way, the spell hits the obstacle instead of being cancelled.

## Tech

- Unreal Engine **5.8**, C++
- **Enhanced Input**, **UMG**, **Niagara**, **Chaos** destruction (Geometry Collections)
- Local **TCP** link with the Python module on `127.0.0.1:5005`

## Running it

1. Start the **[Python tracking module](#)** first.
2. Open the Unreal project and press Play. The subsystem connects automatically.
3. Raise your hand and point to enter casting mode, then use a gesture to cast.

## Roadmap

- [ ] Fire, Thunder and Cut spells
- [ ] Per-spell cooldowns
- [ ] Circular vignette via post-process material
- [ ] Visual feedback when the aim point is too close

## Credits

Laser, muzzle and impact effects from the *Stylized Laser Beam VFX* pack on Fab.