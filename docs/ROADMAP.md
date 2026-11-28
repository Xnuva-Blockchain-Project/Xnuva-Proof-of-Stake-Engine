# Development roadmap

Status: planned. Implementation deferred until the Aurzola production-release programme is complete.

1. Preserve authoritative ZUS and HOPE source revisions, licences and historical consensus evidence.
2. Compare kernel preimages, modifier history, age and maturity checks, target arithmetic, coinstake and signature rules, reward schedules, fork choice and hybrid PoW/PoS transitions. Record exact differences and activation boundaries.
3. Establish deterministic C++ interfaces, versioned adapters and independent CMake targets. Import only reviewed, attributed code.
4. Build reference vectors from legacy implementations and historical blocks; test boundary conditions, invalid stakes, overflow, reorgs, competing forks and cross-platform determinism.
5. Integrate the engine into the first modernised hybrid core using a pinned commit; replay its complete history and compare UTXOs, rewards and chain selection. Qualify mining and staking independently and together.
6. Integrate the second core independently. Preserve its monetary and historical rules rather than assuming the first integration proves compatibility.
7. Run the Golden Standard end-to-end qualification on exact release builds, including independent nodes, wallet maturity and accounting, backups, restart and recovery, sustained operation and treasury interfaces.
8. Publish versioned engine releases and evidence only after review. Every consuming core must independently qualify upgrades before deployment.

No new mainnet activation, emission policy or production staking is authorised by this roadmap.
