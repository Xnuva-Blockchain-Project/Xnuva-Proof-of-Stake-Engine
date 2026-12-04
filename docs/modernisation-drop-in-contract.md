# POS-013 — Modernisation drop-in contract
Mandatory design requirement: the PoS engine must integrate into the common modernised XNUVA core used by Sestovi (Zeus/ZUS) and Asveru (Hopium/HOPE), alongside the independent RandomX module. A standalone library alone does not satisfy completion.

## Integration boundary
- Version-pin the module and expose a stable CMake target and explicit build option; no network activation from build flags.
- Keep the pure kernel independent of wallet, RPC, GUI, chainstate globals and RandomX.
- Provide thin host adapters for block/transaction serialization (including legacy timestamps and coinstake structure), UTXO and ancestor lookup, script/block signatures, difficulty, chain trust, stake modifier persistence, issuance, undo and reorg handling.
- Use explicit chain/network/height/time context; never select monetary rules through global mutable state.
- Keep historical validation and approved forward-only activation separate; preserve genesis, chain history and balances. Preserve legacy PoW and PoS where required; no automatic RandomX activation.
- Both coins must consume the same engine revision with separate tested parameter profiles. No duplicated kernel forks.
- Wallet staking and RPC use the host adapter; staking cache must be advisory and revalidated before block submission.
- Asveru retains 110M hard cap, with branch-aware cumulative issuance accounting; Sestovi tail emission remains separately approved research.

## Acceptance gate
For each coin: build integrated node and wallet; replay historical chain against legacy implementation; compare block acceptance, UTXO, supply and chain trust; exercise PoW/PoS interleaving, invalid stakes, cap boundaries, reorg, restart/reindex, backup/restore, network acceptance, wallet credit and treasury where applicable; sustain 24–48h operation before production release. No production integration is claimed by this document.

## Outstanding
Derive concrete host adapter APIs from the qualified modernised core and both legacy formats; deliver integration patches and fixtures on isolated coin development branches when appropriate. CI must test a representative host integration, not just the standalone library.
