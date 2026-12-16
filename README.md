# SRIV Overdrive

An experimental, open-source **single-player** modding companion for **Saints Row IV: Re-Elected (Epic Games PC)**.

> **Status: early development. No game-modifying features are implemented or validated.** Do not treat automated builds as a supported stable mod release.

## Build

Requires Windows, Visual Studio 2022 with Desktop development with C++, and CMake 3.21+.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Launch `build/Release/SRIV-Overdrive.exe`. This currently opens a standalone Windows control panel displaying the planned feature groups; controls explicitly remain unavailable until validated game integrations are implemented. **It is not yet an injected overlay, DLL/ASI mod, or functioning trainer.**

## Scope

Planned functionality: player godmode and leveling, vehicle performance and durability, weapons and ammunition, targeting assistance, and economy options. All features require version-specific compatibility research and in-game verification. Do not use in multiplayer or co-op.

## Release policy

A tagged build is not automatically stable. A stable `v1.0.0` release will require feature implementation, Epic Games executable compatibility checks, restore/revert behavior, and manual in-game testing. The CI workflow uploads development artifacts only.

## License

See `LICENSE` (MIT). Not affiliated with Volition, Deep Silver, Epic Games, or Embracer Group.
