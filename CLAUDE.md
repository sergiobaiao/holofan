# CLAUDE.md

@AGENTS.md

Claude-specific notes:
- Reverse-engineering uses the REA MCP tools (Ghidra) on `D:\3d screen\Windows App V13.0\@Windows app(V13.0).exe`; Python with `pefile` + `capstone` covers code Ghidra didn't turn into functions.
- Work was run with the superpowers subagent-driven-development flow; its ledger lives in `.superpowers/sdd/2026-12-02-holofan/progress.md` (git-ignored, local only). `docs/STATUS.md` is the committed summary.
