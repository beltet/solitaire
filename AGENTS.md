

<!-- agents-opencode:begin -->
# Agentteam

Läs `PROJECT_BRIEF.md`, `.agents-opencode/TEAM_REGISTRY.md`, `.opencode/team/TEAM_RULES.md` och `.opencode/team/WORKFLOW.md`. Orkestreraren ska kontrollera vilka agenter som faktiskt kan anropas, tilldela specialister deras uppgifter och dokumentera verifieringsunderlag. Behörighetspolicyn i `AGENT_ACCESS_POLICY.json` kan innehålla rådgivande begränsningar som inte tekniskt upprätthålls.
<!-- agents-opencode:end -->

## OpenCode V2-konfiguration

Aktiv konfiguration är native OpenCode V2 (migrerad dec 2026; underlag i `.local-work/opencode-v2-migration/`):

- `opencode.json`: `agents`-poster med ordnade `permissions`-listor (`{action, resource, effect}`; sista matchande regel gäller, därför breda regler före undantag; åtgärder bl.a. `shell`, `subagent`, `edit`). Ingen modelloverride — manuella modellval behålls.
- `.opencode/agents/<namn>.md`: agentens beskrivning och systemprompt; slås samman med JSON-posten med samma id. Både `opencode.json` och agentfilen måste förbli enhälliga gällande id, mode och modell.
- `AGENT_ACCESS_POLICY.json` och `.agents-opencode/config.json` tillhör agents-opencode GUIs policyformat (version 3), inte OpenCode-schema; byt inte dess nycklar. GUI:n kan återskapa GUI-förvaltade filer (blocket ovan, `TEAM_REGISTRY.md`, `.agents-opencode/config.json`) — kontrollera dem efter varje GUI-körning.

Officiella dokument: https://opencode.ai/docs/agents , https://opencode.ai/docs/permissions , https://opencode.ai/docs/migrate-v1 .
