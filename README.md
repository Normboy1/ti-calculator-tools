# TI-84 Plus CE course calculators

Small **TI-BASIC** programs plus optional **native CE C** builds (`*.8xp`) for:

- **Math 1172** — `math-1172/` (integrals, vectors, geometric sums, etc.)
- **Physics 1250** — `physics-1250/` (kinematics, rotation, thermo, fluids, relativity helpers, etc.)

These run as normal programs under **PRGM** on a **TI-84 Plus CE** (and the BASIC sources work on older TI-83/84 models where noted in each `*_install.txt`).

## Quick start

1. Transfer the desired `*.8xp` from `*/ce/bin/` using **TI Connect CE**, *or* paste the `*.tibasic.txt` source into a new calculator program.
2. Open each folder’s `*_install.txt` for full steps, units, and course-policy reminders.

## Building the CE programs (optional)

Install the [CE C/C++ Toolchain](https://ce-programming.github.io/toolchain/), then:

```bash
cd math-1172/m1172-ce && make
cd ../../physics-1250/ph1250-ce && make
```

Prebuilt `M1172.8xp` and `PH1250.8xp` may be included under `*/m1172-ce/bin/` and `*/ph1250-ce/bin/` when present in the repository.

## License

Use and modify for your own study. Not affiliated with Texas Instruments or your university.
