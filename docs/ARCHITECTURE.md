# Modular Proof-of-Stake Engine
Status: proposed architecture; not implemented or qualified.

## Scope
Provide a reusable C++ engine for the hybrid PoW/PoS successors of Zeus (ZUS) and Hopium (HOPE). Preserve existing chain history, balances, stake eligibility, kernel serialization, modifier rules, target arithmetic, coinstake structure, signatures and monetary policy. No activation or production changes are authorised by this document.

## Design
- Independent version-pinned CMake dependency, following the shared RandomX engine pattern.
- Deterministic, explicit inputs; no hidden wall clock, wallet, network or database dependencies in consensus calculations.
- Shared primitives only after source comparison demonstrates equivalence. Where historical algorithms differ, use separate versioned implementations or coin adapters; never normalize away consensus differences.
- Core interfaces for kernel hashing, modifier calculation, eligibility and target checks, coinstake validation and block signatures. Exact interfaces remain subject to legacy source audit.
- Keep wallet staking workers, key custody and transaction construction separate from consensus validation.
- Coin cores retain authority over reward calculation, fees, issuance limits, activation, chain selection, difficulty and PoW/PoS interaction.
- No floating-point consensus arithmetic or unapproved monetary changes.
- Preserve upstream licences, copyright notices and provenance before importing code.

## Security
Threat model includes grinding, timestamp manipulation, stake reuse, competing forks, long-range attacks, malformed coinstake transactions, reward overflow, reorg accounting and denial of service. Proposed mitigations must not silently alter historical consensus.

## Integration
ZUS and HOPE require separate source audits, adapters, replay and release approval. RandomX remains a separate PoW module. HOPE's strict 110 million cap must cover all issuance paths; any corrective consensus change requires explicit approval and activation design. ZUS tail emission is research only and excluded from this foundation.

## Release policy
No production deployment on unit tests alone. Follow the Golden Standard: independent network acceptance, wallet accounting, restart/recovery, cross-machine reproducibility, adversarial tests, treasury integration where applicable and 24–48 hour sustained operation. Requalify each consuming core at its exact pinned engine version.
