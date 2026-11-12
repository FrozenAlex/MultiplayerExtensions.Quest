## Published branch status — 12 November 2026

This `1.45.3` branch targets Beat Saber **1.45.3_30054**. PC and Quest have
been tested together on the updated LAN UnifiedServer: both join a lobby,
start a Standard custom song, and show the failed screen. The user also tested
Quest MultiplayerExtensions. Full-song completion, late joins, reconnects and
all per-player options are not individually verified.

Runtime fixes include PC menu activation, Quest network configuration setup,
Quest platform identity injection, nonvirtual beatmap-view base calls, dedicated
server state flags, and a results window when all players fail. Validation passed:
19 dedicated-server tests, 10 HTTP tests, 7 PC tests, PC hook/signature audits,
Quest ARM64 builds, QMOD checks, and installed-library hash/load checks.

The PC BSML, SiraUtil and SongCore dependency ports are intentionally **not
published** with these branches. Reproducing the PC test requires compatible
versions of those dependencies. Quest's core pack is likewise separate; use the
versions declared by each QMOD/QPM manifest. Public BeatTogether service and
external credential verification were not validated: the LAN server disabled
authentication for the test. No general production-readiness claim is made.

The notes below preserve the port investigation/build history. Statements there
about pending tests or uncommitted changes describe earlier stages; the verified
scope above is current. The combined repository/build guide is available at
https://github.com/FrozenAlex/BeatTogether.UnifiedServer/blob/1.45.3/docs/crossplay-1.45.3.md.

---

# MultiplayerExtensions 1.45.3 port

Local test version **1.1.2**, targeting **1.45.3_30054**, with MultiplayerCore
**1.6.8**. Build with QPM, NDK 29 and C++23 after installing that core build into
the local QPM cache. Run `qpm restore`, `qpm s build`, `qpm qmod manifest` and
`qpm qmod zip --skip_build`. Output: `MultiplayerExtensions.qmod`.

The port updates session/player interfaces, managed delegates, hook/config APIs,
asset loading and scene lists. The disconnect passthrough now raises the
disconnect event and unregisters both managed subscriptions when disposed.

Solo environments now override the environment lookup within the synchronous
multiplayer transition initialization. A scoped selection restores the lookup
afterward, and the multiplayer environment scene is retained before GameCore.
The exact 1.45.3 native initialization was checked to call both intercepted
methods. Scene activation now receives an `IEnumerable<string>` and filters a
copied list, matching the new API.

Build/package verification does not establish runtime compatibility. Validate
the basic two-client session first, then solo/overridden environments, player
lights/name tags, score-driven lighting, results and lobby re-entry. Chroma
interoperability and headset visuals have not been tested in this port.
