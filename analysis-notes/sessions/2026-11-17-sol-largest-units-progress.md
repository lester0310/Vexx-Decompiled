# Sol largest-unit run and progress audit — 2026-11-17

The Sol run targeted three large NonMatching suites, three attempts per unit. The first two completed all three attempts. The third stopped during attempt 2 after the Codex usage limit was reached; attempt 3 was not run. No full unit was promoted. The full [run report](../runs/agent-runs/2026-11-17_160212.md) contains per-function verifier output, candidate paths, hypotheses and assembly comparisons.

## Saved and verified in game source

Three function bodies were isolated from separate Sol candidates and added to the existing suite sources. The complete suites remain NonMatching:

| Function | Before | After | Strict verifier |
|---|---|---|---|
| `CSounds::UnSuppressSound` | 4/12 bytes | 12/12 bytes | OK 3/3 |
| `CRenderSwooshTable::Clear` | 4/12 bytes | 12/12 bytes | OK 3/3 |
| `CCompiledTextFileParser::RestorePosition` | 4/40 bytes | 40/40 bytes | OK 10/10 |

All three results were rechecked after the changes were combined into production source. The build report and dashboard were regenerated. The verifier pairs symbols across the complete suite; attempting `--symbol` with the demangled retail names alone did not find the differently named compiled symbols, so the successful checks are from `--all` output.

Source changes:

```diff
 void CSounds::UnSuppressSound() {
+    *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x14) = 0;
 }
 void CRenderSwooshTable::Clear() {
+    *reinterpret_cast<unsigned int*>(this) = 0;
 }
+extern "C" void Open__17CCompiledTextPartFPCv(void*, const void*);
 void CCompiledTextFileParser::RestorePosition() {
+    char* self = reinterpret_cast<char*>(this);
+    Open__17CCompiledTextPartFPCv(
+        self + 0x10, *reinterpret_cast<const void**>(self + 0x40));
 }
```

Retail assembly for the matched bodies:

```asm
# CSounds::UnSuppressSound
li r0, 0
stw r0, 0x14(r3)
blr

# CRenderSwooshTable::Clear
li r0, 0
stw r0, 0(r3)
blr

# CCompiledTextFileParser::RestorePosition
stwu r1, -8(r1)
mflr r0
stw r0, 12(r1)
lwz r4, 0x40(r3)
addi r3, r3, 0x10
bl Open__17CCompiledTextPartFPCv
lwz r0, 12(r1)
mtlr r0
addi r1, r1, 8
blr
```

## Other retained leads and limitations

The `CCompiledTextFileParser::GetNext` candidate is retained as a size lead (52/40 bytes versus the original 4/40 stub). It was not verified as a match and was not applied. The other `CSounds::UnSuppressSound` attempt reached 12 bytes but did not match; the separate 3/3 version was used. Candidate and rejected-source archive paths referenced by the report were checked and exist.

One limitation: the particles suite's first rejected candidate was archived, but its final invalid correction was not saved by that version of the script because the earlier rejection set an attempt-level flag. Its request log contains a response hash, not response text, so the correction cannot be recovered from that log. The archival logic has been fixed for future runs and checked with a mock containing two distinct invalid responses. No compiled particles candidate or score was lost. The usage-limit error was recorded and stopped the run.
