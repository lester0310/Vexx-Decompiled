# Main DOL linking with ProDG 3.9.3

## Diagnosis

On macOS under the tracked wibo wrapper, the same 2,060 objects in the same order produced these results. Each successful link yielded DOL SHA-1 `8b48e23a123a4a5509f5ee924bda11bfc780b76e`.

| Input to ngcld | Result |
| --- | --- |
| One response file with 2,060 objects | Bus error 10, status 138 |
| Two response files with 2,003 and 57 objects | Bus error 10, status 138 |
| Two response files with 2,002 and 58 objects | Pass |
| Response files with up to 400 objects each | Pass |
| Supplemental linker script with one INPUT list | Pass |
| Supplemental script with the same objects and 2,940 empty object entries | Pass |

These controls isolate the failure to the response-file path on this host. They do not establish the internal cause or a universal limit for other versions.

## Build rule

Ninja writes the explicit inputs of the main ELF edge into a supplemental linker script using its rspfile feature. The link command reads the script with a second `-T`, after the existing layout script. The generated file contains `INPUT( ... )` with one path per line in original order. The individual object files remain Ninja dependencies. No intermediate relocatable link runs, and the retail layout script is unchanged.

Ninja removes the temporary script after a successful build by default. To inspect it on the next relink, use the following commands.

```sh
ninja -d keeprsp build/GJXP51/main.dol
shasum -a 1 -c config/GJXP51/build.sha1
grep -c "\.o" build/GJXP51/main.elf.inputs.ld
```

The separate REL prelink and link edges still use their original response files.
