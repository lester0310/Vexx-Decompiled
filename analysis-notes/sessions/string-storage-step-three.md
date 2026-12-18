# Step three: string storage and mutation semantics

Static evidence: original DOL bytes and disassembly retained in
`evidence/string-region-original.s`, with sentinel bytes in
`evidence/string-empty-sentinel.json`. No original-game execution was performed.

## Established storage contract

| Location | Meaning | Supporting instructions |
| --- | --- | --- |
| object +0 | character-buffer pointer | x_data 80015FAC; swap 800166BC–800166C8 |
| data -8 | unsigned 32-bit logical length | copy constructor 80015CC0/80015D20; resize 80016040/80016084; append 800162EC/80016320 |
| data -4 | unsigned 32-bit capacity threshold | reserve 80014F9C–80014FA4; assignment 80014CEC–80014CFC |
| data + length | trailing zero byte | resize 8001606C/8001607C; append 80016318 |

The fields above are established; an entire class size or original declaration is
not proven solely by these accesses. Use one pointer for the initial leaf-method
interface, without inventing additional fields or a virtual base.

The global at 8029CB6C initially points to 8029CB68. Its eight prefix bytes and
first character are all zero in the original DOL. This is the shared empty
sentinel, not a null pointer. Delete compares pointer identity against this global
before releasing memory (80015C44–80015C54). Clear may write zero into the sentinel
and its length field; a native implementation needs writable sentinel storage.

## Ownership and allocation

Nonempty copy construction allocates a new buffer and copies length+1 bytes
(80015CCC–80015D20); there is no reference counting or shared nonempty buffer in
this path. Empty construction uses the sentinel (80015D28–80015D30).

For requested length n, observed allocation paths request n+19 bytes, store n+10
as capacity, and expose allocation_base+8 as the character pointer. Thus the
allocation contains two 32-bit metadata words, capacity characters, and one
terminator byte. Preserve 32-bit arithmetic and the ten-character growth margin;
do not replace this with exponential growth or std::string behavior.

Allocation uses the current callback at 8029CB70, falling back to __nwa__FUiPCci
at 801388B4. Release uses the current callback at 8029CB74, falling back to
__builtin_vec_delete at 80138938, on data-8. The callbacks are global and no
per-buffer allocator identity is stored in the observed header. Changing them
while allocations are live therefore requires compatible allocators.

Correction to the inventory: these fallback entry points are not the recovered
allocator_factory function. Their own source recovery is not established merely
because allocator callbacks match. Exact leaves can still link against original
fallback routines when needed; these four leaves have no such dependencies.

## Mutation behavior

- Delete releases a nonsentinel buffer and then resets the pointer to the sentinel;
  an existing sentinel is left alone (80015C30–80015CA0).
- clear writes data[0]=0, reloads the object's pointer, and writes length=0.
  It neither frees nor changes capacity (8001609C–800160B4).
- reserve(0) releases storage only when length is zero and the buffer is not the
  sentinel (80014EC4–80014F1C). Nonempty buffers are retained.
- For a nonnull buffer, reserve(n) retains it when capacity>=n; otherwise it
  allocates with the margin above, copies old length+1 bytes, installs the new
  pointer/length, then releases the old nonsentinel buffer
  (80014F9C–80015040). The original also contains a null-pointer branch that
  reads the capacity through address -4 (80014F2C–80014F30). This is not evidence
  of a supported null state; do not silently claim null-safe reserve semantics.
- x_resize reserves space, writes a terminator and stores the new length, without
  filling the intervening bytes (80015FD8–80016008).
- resize(n,c) fills newly added bytes with c, truncates on shrink, and does nothing
  when lengths are equal (80016040–80016084).
- Object assignment explicitly checks self-assignment. Assignment from an empty
  object calls clear, retaining destination capacity (80014CC8–80014CE4).
- append(pointer,n) preserves the incoming source pointer across reserve, copies n
  bytes, writes the terminator and updates length (800162DC–80016320). A source
  pointing inside the old allocation can become stale when reserve grows it.
  Overlap-safe copying alone does not establish safe self-append on reallocation.
- append(n,c) reserves, fills n bytes, then terminates and updates length
  (80016354–80016394). Both append overloads return this and skip work for n=0.
- swap exchanges only the two data pointers. Lowercase conversion scans unsigned
  bytes until zero and maps ASCII A–Z to a–z without consulting quickLower.

## Step-four handoff

First compile only x_data (8 bytes), clear (28), swap (20), and x_to_lower (60).
They total 116 bytes and require no external calls. Use separate function-aligned
splits so an exact leaf can be linked independently. Keep candidates NonMatching
until objdiff proves exact instructions and the full linked DOL keeps its SHA-1.
Use TARGET_GC-specific layout as needed; native metadata words remain uint32_t
with aligned writable backing storage and native-width pointers.

For host behavioral verification, cover the shared sentinel, retained capacity on
clear, self-swap/two-buffer swap, and all byte values for ASCII-only lowercase.
Constructor/reserve integration is a later batch: include exact growth requests,
callback pairing, deep copy, shrink/equal/grow resize and alias-sensitive append.
Do not introduce undefined-behavior tests that dereference null-prefix metadata.

Step three is complete for the storage/lifetime contract needed by the first leaf
batch. Unnamed string-region routines and unsupported/invalid-state behavior are
not fully recovered. Escalate the reserve null branch or cross-function aliasing
questions to Sol if they block a later matching batch. No source or build flags
were changed during this step. Next model: Luna for step four; stop after 3–5
failed iterations on one difference and escalate that difference to Sol.
