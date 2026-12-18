# fn_80081088: count-bits diagnostic

Neon, the explicit local-counter variant scored 26/31. The function was compiled alone through Windows ProDG with `-O2 -G0 -S -dl -dg`; the full allocation dumps follow.

## cou9C22.TMP.lreg
```text

;; Function void fn_80081088(CSoundsData *, unsigned int, int *, int *)

109 registers.

Register 83 used 3 times across 4 insns; set 1 time; user var; pref GENERAL_REGS, else NON_FLOAT_REGS.

Register 84 used 5 times across 22 insns; set 1 time; user var; pref BASE_REGS, else NON_FLOAT_REGS; pointer.

Register 85 used 5 times across 31 insns; set 1 time; user var; pref BASE_REGS, else NON_FLOAT_REGS; pointer.

Register 86 used 4 times across 14 insns; set 2 times; user var; pref GENERAL_REGS, else NON_FLOAT_REGS.

Register 87 used 4 times across 34 insns; set 2 times; user var; pref GENERAL_REGS, else NON_FLOAT_REGS.

Register 88 used 2 times across 2 insns in block 0; set 1 time; pref CR0_REGS, else NON_FLOAT_REGS.

Register 90 used 7 times across 7 insns; set 2 times; user var; dies in 0 places; pref GENERAL_REGS, else NON_FLOAT_REGS.

Register 91 used 2 times across 6 insns in block 2; set 1 time; pref GENERAL_REGS, else NON_FLOAT_REGS.

Register 92 used 2 times across 3 insns in block 2; set 1 time; pref CR0_REGS, else NON_FLOAT_REGS.

Register 93 used 6 times across 10 insns; set 2 times; user var; pref BASE_REGS, else NON_FLOAT_REGS.

Register 94 used 4 times across 2 insns in block 4; set 1 time; pref CR0_REGS, else NON_FLOAT_REGS.

Register 95 used 2 times across 8 insns in block 6; set 1 time; pref BASE_REGS, else NON_FLOAT_REGS.

Register 96 used 2 times across 2 insns in block 6; set 1 time; pref GENERAL_REGS, else NON_FLOAT_REGS.

Register 98 used 7 times across 9 insns; set 2 times; user var; dies in 0 places; pref GENERAL_REGS, else NON_FLOAT_REGS.

Register 99 used 2 times across 10 insns in block 6; set 1 time; pref GENERAL_REGS, else NON_FLOAT_REGS.

Register 100 used 2 times across 5 insns in block 6; set 1 time; pref CR0_REGS, else NON_FLOAT_REGS.

Register 101 used 6 times across 10 insns; set 2 times; user var; pref BASE_REGS, else NON_FLOAT_REGS.

Register 102 used 4 times across 2 insns in block 8; set 1 time; pref CR0_REGS, else NON_FLOAT_REGS.

Register 103 used 2 times across 4 insns in block 10; set 1 time; pref BASE_REGS, else NON_FLOAT_REGS.

Register 104 used 2 times across 2 insns in block 10; set 1 time; pref GENERAL_REGS, else NON_FLOAT_REGS.

11 basic blocks.

Basic block 0: first insn 132, last 27.
Predecessors:  ENTRY (fallthru)
Successors:  1 (fallthru) 2 (crit)
Registers live at start: 1 4 5 6 31
Registers live at end: 1 31 83 84 85 86 87

Basic block 1: first insn 133, last 35.
Predecessors:  0 (fallthru)
Successors:  2 (fallthru)
Registers live at start: 1 31 83 84 85
Registers live at end: 1 31 84 85 86 87

Basic block 2: first insn 36, last 49.
Predecessors:  1 (fallthru) 0 (crit)
Successors:  3 (fallthru) 6 (crit)
Registers live at start: 1 31 84 85 86 87
Registers live at end: 1 31 84 85 87 90

Basic block 3: first insn 135, last 51.
Predecessors:  2 (fallthru)
Successors:  4 (fallthru)
Registers live at start: 1 31 84 85 87 90
Registers live at end: 1 31 84 85 87 90 93

Basic block 4: first insn 54, last 60.
Predecessors:  4 (crit) 3 (fallthru)
Successors:  5 (fallthru) 4 (crit)
Registers live at start: 1 31 84 85 87 90 93
Registers live at end: 1 31 84 85 87 90 93

Basic block 5: first insn 137, last 65.
Predecessors:  4 (fallthru)
Successors:  6 (fallthru)
Registers live at start: 1 31 84 85 87 93
Registers live at end: 1 31 84 85 87

Basic block 6: first insn 67, last 92.
Predecessors:  5 (fallthru) 2 (crit)
Successors:  7 (fallthru) 10 (crit)
Registers live at start: 1 31 84 85 87
Registers live at end: 1 31 85 98

Basic block 7: first insn 139, last 94.
Predecessors:  6 (fallthru)
Successors:  8 (fallthru)
Registers live at start: 1 31 85 98
Registers live at end: 1 31 85 98 101

Basic block 8: first insn 97, last 103.
Predecessors:  8 (crit) 7 (fallthru)
Successors:  9 (fallthru) 8 (crit)
Registers live at start: 1 31 85 98 101
Registers live at end: 1 31 85 98 101

Basic block 9: first insn 141, last 108.
Predecessors:  8 (fallthru)
Successors:  10 (fallthru)
Registers live at start: 1 31 85 101
Registers live at end: 1 31 85

Basic block 10: first insn 110, last 114.
Predecessors:  9 (fallthru) 6 (crit)
Successors:  EXIT (fallthru)
Registers live at start: 1 31 85
Registers live at end: 1 31

;; Register 91 in 0.
;; Register 95 in 9.
;; Register 96 in 9.
;; Register 99 in 0.
;; Register 103 in 9.
;; Register 104 in 9.
(note 2 0 3 "" NOTE_INSN_DELETED)

(note 3 2 132 "" NOTE_INSN_DELETED)

;; Start of basic block 0, registers live: 1 [1] 4 [4] 5 [5] 6 [6] 31 [31]
(note 132 3 7 [bb 0] NOTE_INSN_BASIC_BLOCK)

(note 7 132 12 "" NOTE_INSN_DELETED)

(note 12 7 13 "" NOTE_INSN_FUNCTION_BEG)

(note 13 12 15 "" NOTE_INSN_DELETED)

(note 15 13 16 0 NOTE_INSN_BLOCK_BEG)

(note 16 15 20 "" NOTE_INSN_DELETED)

(note 20 16 25 "" NOTE_INSN_DELETED)

(note 25 20 9 "" NOTE_INSN_DELETED)

(insn 9 25 11 (set (reg/v:SI 84)
        (reg:SI 5 r5)) 512 {movsi+1} (nil)
    (expr_list:REG_DEAD (reg:SI 5 r5)
        (nil)))

(insn 11 9 19 (set (reg/v:SI 85)
        (reg:SI 6 r6)) 512 {movsi+1} (nil)
    (expr_list:REG_DEAD (reg:SI 6 r6)
        (nil)))

(insn 19 11 23 (set (reg/v:SI 86)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (nil))

(insn 23 19 26 (set (reg/v:SI 87)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (nil))

(insn 26 23 27 (parallel[ 
            (set (reg:CC 88)
                (compare:CC (reg:SI 4 r4)
                    (const_int 0 [0x0])))
            (set (reg/v:SI 83)
                (reg:SI 4 r4))
        ] ) 514 {movhi-1} (nil)
    (expr_list:REG_DEAD (reg:SI 4 r4)
        (nil)))

(jump_insn 27 26 28 (set (pc)
        (if_then_else (eq (reg:CC 88)
                (const_int 0 [0x0]))
            (label_ref 36)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 9 (insn_list:REG_DEP_ANTI 11 (insn_list:REG_DEP_ANTI 19 (insn_list:REG_DEP_ANTI 23 (insn_list 26 (nil))))))
    (expr_list:REG_DEAD (reg:CC 88)
        (nil)))
;; End of basic block 0

(note 28 27 30 "" NOTE_INSN_DELETED)

(note 30 28 133 "" NOTE_INSN_DELETED)

;; Start of basic block 1, registers live: 1 [1] 31 [31] 83 84 85
(note 133 30 34 [bb 1] NOTE_INSN_BASIC_BLOCK)

(note 34 133 32 "" NOTE_INSN_DELETED)

(insn 32 34 35 (set (reg/v:SI 87)
        (lshiftrt:SI (reg/v:SI 83)
            (const_int 16 [0x10]))) 211 {lshrsi3_no_power} (nil)
    (nil))

(insn 35 32 36 (parallel[ 
            (set (reg/v:SI 86)
                (and:SI (reg/v:SI 83)
                    (const_int 65535 [0xffff])))
            (clobber (scratch:CC))
        ] ) 121 {andsi3} (nil)
    (expr_list:REG_DEAD (reg/v:SI 83)
        (expr_list:REG_UNUSED (scratch:CC)
            (nil))))
;; End of basic block 1

;; Start of basic block 2, registers live: 1 [1] 31 [31] 84 85 86 87
(code_label 36 35 134 38 "" [num uses: 1])

(note 134 36 38 [bb 2] NOTE_INSN_BASIC_BLOCK)

(note 38 134 42 "" NOTE_INSN_DELETED)

(note 42 38 43 "" NOTE_INSN_DELETED)

(note 43 42 44 0 NOTE_INSN_BLOCK_BEG)

(note/i 44 43 47 0 NOTE_INSN_BLOCK_BEG)

(note/i 47 44 45 0 NOTE_INSN_BLOCK_BEG)

(insn/i 45 47 48 (set (reg:SI 91)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (expr_list:REG_EQUIV (const_int 0 [0x0])
        (nil)))

(insn/i 48 45 46 (parallel[ 
            (set (reg:CC 92)
                (compare:CC (reg/v:SI 86)
                    (const_int 0 [0x0])))
            (set (reg/v:SI 90)
                (reg/v:SI 86))
        ] ) 514 {movhi-1} (nil)
    (expr_list:REG_DEAD (reg/v:SI 86)
        (nil)))

(insn/i 46 48 49 (set (mem:SI (reg/v:SI 84) 0)
        (reg:SI 91)) 512 {movsi+1} (insn_list 45 (nil))
    (expr_list:REG_DEAD (reg:SI 91)
        (nil)))

(jump_insn/i 49 46 50 (set (pc)
        (if_then_else (eq (reg:CC 92)
                (const_int 0 [0x0]))
            (label_ref 67)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 45 (insn_list:REG_DEP_ANTI 46 (insn_list 48 (nil))))
    (expr_list:REG_DEAD (reg:CC 92)
        (nil)))
;; End of basic block 2

(note/i 50 49 135 0 NOTE_INSN_BLOCK_BEG)

;; Start of basic block 3, registers live: 1 [1] 31 [31] 84 85 87 90
(note 135 50 51 [bb 3] NOTE_INSN_BASIC_BLOCK)

(insn/i 51 135 52 (set (reg/v:SI 93)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (nil))
;; End of basic block 3

(note/i 52 51 54 "" NOTE_INSN_LOOP_BEG)

;; Start of basic block 4, registers live: 1 [1] 31 [31] 84 85 87 90 93
(code_label/i 54 52 136 41 "" [num uses: 1])

(note 136 54 56 [bb 4] NOTE_INSN_BASIC_BLOCK)

(note/i 56 136 57 "" NOTE_INSN_DELETED)

(note/i 57 56 55 "" NOTE_INSN_LOOP_CONT)

(insn/i 55 57 59 (set (reg/v:SI 93)
        (plus:SI (reg/v:SI 93)
            (const_int 1 [0x1]))) 52 {*addsi3_internal1} (nil)
    (nil))

(insn/i 59 55 60 (parallel[ 
            (set (reg:CC 94)
                (compare:CC (lshiftrt:SI (reg/v:SI 90)
                        (const_int 1 [0x1]))
                    (const_int 0 [0x0])))
            (set (reg/v:SI 90)
                (lshiftrt:SI (reg/v:SI 90)
                    (const_int 1 [0x1])))
        ] ) 215 {lshrsi3_no_power+4} (nil)
    (nil))

(jump_insn/i 60 59 61 (set (pc)
        (if_then_else (ne (reg:CC 94)
                (const_int 0 [0x0]))
            (label_ref 54)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 55 (insn_list 59 (nil)))
    (expr_list:REG_DEAD (reg:CC 94)
        (nil)))
;; End of basic block 4

(note/i 61 60 137 "" NOTE_INSN_LOOP_END)

;; Start of basic block 5, registers live: 1 [1] 31 [31] 84 85 87 93
(note 137 61 65 [bb 5] NOTE_INSN_BASIC_BLOCK)

(insn/i 65 137 66 (set (mem:SI (reg/v:SI 84) 0)
        (reg/v:SI 93)) 512 {movsi+1} (nil)
    (expr_list:REG_DEAD (reg/v:SI 93)
        (nil)))
;; End of basic block 5

(note/i 66 65 67 0 NOTE_INSN_BLOCK_END)

;; Start of basic block 6, registers live: 1 [1] 31 [31] 84 85 87
(code_label/i 67 66 138 39 "" [num uses: 1])

(note 138 67 68 [bb 6] NOTE_INSN_BASIC_BLOCK)

(note/i 68 138 72 0 NOTE_INSN_BLOCK_END)

(note/i 72 68 79 0 NOTE_INSN_BLOCK_END)

(note 79 72 81 0 NOTE_INSN_BLOCK_END)

(note 81 79 85 "" NOTE_INSN_DELETED)

(note 85 81 86 "" NOTE_INSN_DELETED)

(note 86 85 87 0 NOTE_INSN_BLOCK_BEG)

(note/i 87 86 90 0 NOTE_INSN_BLOCK_BEG)

(note/i 90 87 69 0 NOTE_INSN_BLOCK_BEG)

(insn/i 69 90 88 (set (reg:SI 95)
        (mem:SI (reg/v:SI 84) 0)) 512 {movsi+1} (nil)
    (expr_list:REG_EQUIV (mem:SI (reg/v:SI 84) 0)
        (nil)))

(insn/i 88 69 91 (set (reg:SI 99)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (expr_list:REG_EQUIV (const_int 0 [0x0])
        (nil)))

(insn/i 91 88 70 (parallel[ 
            (set (reg:CC 100)
                (compare:CC (reg/v:SI 87)
                    (const_int 0 [0x0])))
            (set (reg/v:SI 98)
                (reg/v:SI 87))
        ] ) 514 {movhi-1} (nil)
    (expr_list:REG_DEAD (reg/v:SI 87)
        (nil)))

(insn/i 70 91 71 (set (reg:SI 96)
        (plus:SI (reg:SI 95)
            (const_int 1 [0x1]))) 52 {*addsi3_internal1} (insn_list 69 (nil))
    (expr_list:REG_EQUIV (mem:SI (reg/v:SI 84) 0)
        (expr_list:REG_DEAD (reg:SI 95)
            (nil))))

(insn/i 71 70 89 (set (mem:SI (reg/v:SI 84) 0)
        (reg:SI 96)) 512 {movsi+1} (insn_list:REG_DEP_ANTI 69 (insn_list 70 (nil)))
    (expr_list:REG_DEAD (reg/v:SI 84)
        (expr_list:REG_DEAD (reg:SI 96)
            (nil))))

(insn/i 89 71 92 (set (mem:SI (reg/v:SI 85) 0)
        (reg:SI 99)) 512 {movsi+1} (insn_list:REG_DEP_OUTPUT 71 (insn_list:REG_DEP_ANTI 69 (insn_list 88 (nil))))
    (expr_list:REG_DEAD (reg:SI 99)
        (nil)))

(jump_insn/i 92 89 93 (set (pc)
        (if_then_else (eq (reg:CC 100)
                (const_int 0 [0x0]))
            (label_ref 110)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 69 (insn_list:REG_DEP_ANTI 70 (insn_list:REG_DEP_ANTI 71 (insn_list:REG_DEP_ANTI 88 (insn_list:REG_DEP_ANTI 89 (insn_list 91 (nil)))))))
    (expr_list:REG_DEAD (reg:CC 100)
        (nil)))
;; End of basic block 6

(note/i 93 92 139 0 NOTE_INSN_BLOCK_BEG)

;; Start of basic block 7, registers live: 1 [1] 31 [31] 85 98
(note 139 93 94 [bb 7] NOTE_INSN_BASIC_BLOCK)

(insn/i 94 139 95 (set (reg/v:SI 101)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (nil))
;; End of basic block 7

(note/i 95 94 97 "" NOTE_INSN_LOOP_BEG)

;; Start of basic block 8, registers live: 1 [1] 31 [31] 85 98 101
(code_label/i 97 95 140 48 "" [num uses: 1])

(note 140 97 99 [bb 8] NOTE_INSN_BASIC_BLOCK)

(note/i 99 140 100 "" NOTE_INSN_DELETED)

(note/i 100 99 98 "" NOTE_INSN_LOOP_CONT)

(insn/i 98 100 102 (set (reg/v:SI 101)
        (plus:SI (reg/v:SI 101)
            (const_int 1 [0x1]))) 52 {*addsi3_internal1} (nil)
    (nil))

(insn/i 102 98 103 (parallel[ 
            (set (reg:CC 102)
                (compare:CC (lshiftrt:SI (reg/v:SI 98)
                        (const_int 1 [0x1]))
                    (const_int 0 [0x0])))
            (set (reg/v:SI 98)
                (lshiftrt:SI (reg/v:SI 98)
                    (const_int 1 [0x1])))
        ] ) 215 {lshrsi3_no_power+4} (nil)
    (nil))

(jump_insn/i 103 102 104 (set (pc)
        (if_then_else (ne (reg:CC 102)
                (const_int 0 [0x0]))
            (label_ref 97)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 98 (insn_list 102 (nil)))
    (expr_list:REG_DEAD (reg:CC 102)
        (nil)))
;; End of basic block 8

(note/i 104 103 141 "" NOTE_INSN_LOOP_END)

;; Start of basic block 9, registers live: 1 [1] 31 [31] 85 101
(note 141 104 108 [bb 9] NOTE_INSN_BASIC_BLOCK)

(insn/i 108 141 109 (set (mem:SI (reg/v:SI 85) 0)
        (reg/v:SI 101)) 512 {movsi+1} (nil)
    (expr_list:REG_DEAD (reg/v:SI 101)
        (nil)))
;; End of basic block 9

(note/i 109 108 110 0 NOTE_INSN_BLOCK_END)

;; Start of basic block 10, registers live: 1 [1] 31 [31] 85
(code_label/i 110 109 142 46 "" [num uses: 1])

(note 142 110 111 [bb 10] NOTE_INSN_BASIC_BLOCK)

(note/i 111 142 112 0 NOTE_INSN_BLOCK_END)

(insn/i 112 111 113 (set (reg:SI 103)
        (mem:SI (reg/v:SI 85) 0)) 512 {movsi+1} (nil)
    (expr_list:REG_EQUIV (mem:SI (reg/v:SI 85) 0)
        (nil)))

(insn/i 113 112 114 (set (reg:SI 104)
        (plus:SI (reg:SI 103)
            (const_int 1 [0x1]))) 52 {*addsi3_internal1} (insn_list 112 (nil))
    (expr_list:REG_EQUIV (mem:SI (reg/v:SI 85) 0)
        (expr_list:REG_DEAD (reg:SI 103)
            (nil))))

(insn/i 114 113 148 (set (mem:SI (reg/v:SI 85) 0)
        (reg:SI 104)) 512 {movsi+1} (insn_list:REG_DEP_ANTI 112 (insn_list 113 (nil)))
    (expr_list:REG_DEAD (reg/v:SI 85)
        (expr_list:REG_DEAD (reg:SI 104)
            (nil))))
;; End of basic block 10

(note 148 114 115 "" NOTE_INSN_DELETED)

(note/i 115 148 122 0 NOTE_INSN_BLOCK_END)

(note 122 115 123 0 NOTE_INSN_BLOCK_END)

(note 123 122 0 0 NOTE_INSN_BLOCK_END)


```
## cou9C22.TMP.greg
```text

;; Function void fn_80081088(CSoundsData *, unsigned int, int *, int *)

;; 14 regs to allocate: 94 102 90 98 93 101 88 83 92 86 84 100 85 87
;; 83 conflicts: 83 84 85 86 87 88 1
;; 83 preferences: 4
;; 84 conflicts: 83 84 85 86 87 88 90 91 92 93 94 95 96 98 99 100 0 1 4 6 9
;; 84 preferences: 5
;; 85 conflicts: 83 84 85 86 87 88 90 91 92 93 94 95 96 98 99 100 101 102 103 104 0 1 4 9
;; 85 preferences: 6
;; 86 conflicts: 83 84 85 86 87 88 91 0 1 4
;; 87 conflicts: 83 84 85 86 87 88 90 91 92 93 94 95 99 0 1 4 9
;; 88 conflicts: 83 84 85 86 87 88 1
;; 90 conflicts: 84 85 87 90 91 92 93 94 0 1
;; 91 conflicts: 84 85 86 87 90 91 92 0 1
;; 92 conflicts: 84 85 87 90 91 92 0 1
;; 93 conflicts: 84 85 87 90 93 94 1
;; 94 conflicts: 84 85 87 90 93 94 1
;; 95 conflicts: 84 85 87 95 98 99 100 0 1 9
;; 96 conflicts: 84 85 96 98 99 100 0 1 9
;; 98 conflicts: 84 85 95 96 98 99 100 101 102 0 1 9
;; 99 conflicts: 84 85 87 95 96 98 99 100 0 1 9
;; 100 conflicts: 84 85 95 96 98 99 100 0 1 9
;; 101 conflicts: 85 98 101 102 1
;; 102 conflicts: 85 98 101 102 1
;; 103 conflicts: 85 103 1 9
;; 104 conflicts: 85 104 1 9

Spilling for insn 46.
Spilling for insn 65.
Spilling for insn 71.
Spilling for insn 89.
Spilling for insn 108.
Spilling for insn 114.
;; Register dispositions:
83 in 4  84 in 5  85 in 6  86 in 9  87 in 10  88 in 68  
90 in 9  91 in 0  92 in 68  93 in 11  94 in 68  95 in 9  
96 in 9  98 in 11  99 in 0  100 in 68  101 in 9  102 in 68  
103 in 9  104 in 9  

;; Hard regs used:  0 4 5 6 9 10 11 68

(note 2 0 3 "" NOTE_INSN_DELETED)

(note 3 2 132 "" NOTE_INSN_DELETED)

;; Start of basic block 0, registers live: 1 [1] 4 [4] 5 [5] 6 [6]
(note 132 3 7 [bb 0] NOTE_INSN_BASIC_BLOCK)

(note 7 132 12 "" NOTE_INSN_DELETED)

(note 12 7 13 "" NOTE_INSN_FUNCTION_BEG)

(note 13 12 15 "" NOTE_INSN_DELETED)

(note 15 13 16 0 NOTE_INSN_BLOCK_BEG)

(note 16 15 20 "" NOTE_INSN_DELETED)

(note 20 16 25 "" NOTE_INSN_DELETED)

(note 25 20 9 "" NOTE_INSN_DELETED)

(note 9 25 11 "" NOTE_INSN_DELETED)

(note 11 9 19 "" NOTE_INSN_DELETED)

(insn 19 11 23 (set (reg/v:SI 9 r9)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (nil))

(insn 23 19 26 (set (reg/v:SI 10 r10)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (nil))

(insn 26 23 27 (parallel[ 
            (set (reg:CC 68 cr0)
                (compare:CC (reg:SI 4 r4)
                    (const_int 0 [0x0])))
            (set (reg/v:SI 4 r4)
                (reg:SI 4 r4))
        ] ) 514 {movhi-1} (nil)
    (nil))

(jump_insn 27 26 28 (set (pc)
        (if_then_else (eq (reg:CC 68 cr0)
                (const_int 0 [0x0]))
            (label_ref 36)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 9 (insn_list:REG_DEP_ANTI 11 (insn_list:REG_DEP_ANTI 19 (insn_list:REG_DEP_ANTI 23 (insn_list 26 (nil))))))
    (nil))
;; End of basic block 0

(note 28 27 30 "" NOTE_INSN_DELETED)

(note 30 28 133 "" NOTE_INSN_DELETED)

;; Start of basic block 1, registers live: 1 [1] 83 84 85
(note 133 30 34 [bb 1] NOTE_INSN_BASIC_BLOCK)

(note 34 133 32 "" NOTE_INSN_DELETED)

(insn 32 34 35 (set (reg/v:SI 10 r10)
        (lshiftrt:SI (reg/v:SI 4 r4)
            (const_int 16 [0x10]))) 211 {lshrsi3_no_power} (nil)
    (nil))

(insn 35 32 36 (parallel[ 
            (set (reg/v:SI 9 r9)
                (and:SI (reg/v:SI 4 r4)
                    (const_int 65535 [0xffff])))
            (clobber (scratch:CC))
        ] ) 121 {andsi3} (nil)
    (nil))
;; End of basic block 1

;; Start of basic block 2, registers live: 1 [1] 84 85 86 87
(code_label 36 35 134 38 "" [num uses: 1])

(note 134 36 38 [bb 2] NOTE_INSN_BASIC_BLOCK)

(note 38 134 42 "" NOTE_INSN_DELETED)

(note 42 38 43 "" NOTE_INSN_DELETED)

(note 43 42 44 0 NOTE_INSN_BLOCK_BEG)

(note/i 44 43 47 0 NOTE_INSN_BLOCK_BEG)

(note/i 47 44 45 0 NOTE_INSN_BLOCK_BEG)

(insn/i 45 47 48 (set (reg:SI 0 r0)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (expr_list:REG_EQUIV (const_int 0 [0x0])
        (nil)))

(insn/i 48 45 46 (parallel[ 
            (set (reg:CC 68 cr0)
                (compare:CC (reg/v:SI 9 r9)
                    (const_int 0 [0x0])))
            (set (reg/v:SI 9 r9)
                (reg/v:SI 9 r9))
        ] ) 514 {movhi-1} (nil)
    (nil))

(insn/i 46 48 49 (set (mem:SI (reg/v:SI 5 r5) 0)
        (reg:SI 0 r0)) 512 {movsi+1} (insn_list 45 (nil))
    (nil))

(jump_insn/i 49 46 50 (set (pc)
        (if_then_else (eq (reg:CC 68 cr0)
                (const_int 0 [0x0]))
            (label_ref 67)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 45 (insn_list:REG_DEP_ANTI 46 (insn_list 48 (nil))))
    (nil))
;; End of basic block 2

(note/i 50 49 135 0 NOTE_INSN_BLOCK_BEG)

;; Start of basic block 3, registers live: 1 [1] 84 85 87 90
(note 135 50 51 [bb 3] NOTE_INSN_BASIC_BLOCK)

(insn/i 51 135 52 (set (reg/v:SI 11 r11)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (nil))
;; End of basic block 3

(note/i 52 51 54 "" NOTE_INSN_LOOP_BEG)

;; Start of basic block 4, registers live: 1 [1] 84 85 87 90 93
(code_label/i 54 52 136 41 "" [num uses: 1])

(note 136 54 56 [bb 4] NOTE_INSN_BASIC_BLOCK)

(note/i 56 136 57 "" NOTE_INSN_DELETED)

(note/i 57 56 55 "" NOTE_INSN_LOOP_CONT)

(insn/i 55 57 59 (set (reg/v:SI 11 r11)
        (plus:SI (reg/v:SI 11 r11)
            (const_int 1 [0x1]))) 52 {*addsi3_internal1} (nil)
    (nil))

(insn/i 59 55 60 (parallel[ 
            (set (reg:CC 68 cr0)
                (compare:CC (lshiftrt:SI (reg/v:SI 9 r9)
                        (const_int 1 [0x1]))
                    (const_int 0 [0x0])))
            (set (reg/v:SI 9 r9)
                (lshiftrt:SI (reg/v:SI 9 r9)
                    (const_int 1 [0x1])))
        ] ) 215 {lshrsi3_no_power+4} (nil)
    (nil))

(jump_insn/i 60 59 61 (set (pc)
        (if_then_else (ne (reg:CC 68 cr0)
                (const_int 0 [0x0]))
            (label_ref 54)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 55 (insn_list 59 (nil)))
    (nil))
;; End of basic block 4

(note/i 61 60 137 "" NOTE_INSN_LOOP_END)

;; Start of basic block 5, registers live: 1 [1] 84 85 87 93
(note 137 61 65 [bb 5] NOTE_INSN_BASIC_BLOCK)

(insn/i 65 137 66 (set (mem:SI (reg/v:SI 5 r5) 0)
        (reg/v:SI 11 r11)) 512 {movsi+1} (nil)
    (nil))
;; End of basic block 5

(note/i 66 65 67 0 NOTE_INSN_BLOCK_END)

;; Start of basic block 6, registers live: 1 [1] 84 85 87
(code_label/i 67 66 138 39 "" [num uses: 1])

(note 138 67 68 [bb 6] NOTE_INSN_BASIC_BLOCK)

(note/i 68 138 72 0 NOTE_INSN_BLOCK_END)

(note/i 72 68 79 0 NOTE_INSN_BLOCK_END)

(note 79 72 81 0 NOTE_INSN_BLOCK_END)

(note 81 79 85 "" NOTE_INSN_DELETED)

(note 85 81 86 "" NOTE_INSN_DELETED)

(note 86 85 87 0 NOTE_INSN_BLOCK_BEG)

(note/i 87 86 90 0 NOTE_INSN_BLOCK_BEG)

(note/i 90 87 69 0 NOTE_INSN_BLOCK_BEG)

(insn/i 69 90 88 (set (reg:SI 9 r9)
        (mem:SI (reg/v:SI 5 r5) 0)) 512 {movsi+1} (nil)
    (expr_list:REG_EQUIV (mem:SI (reg/v:SI 5 r5) 0)
        (nil)))

(insn/i 88 69 91 (set (reg:SI 0 r0)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (expr_list:REG_EQUIV (const_int 0 [0x0])
        (nil)))

(insn/i 91 88 70 (parallel[ 
            (set (reg:CC 68 cr0)
                (compare:CC (reg/v:SI 10 r10)
                    (const_int 0 [0x0])))
            (set (reg/v:SI 11 r11)
                (reg/v:SI 10 r10))
        ] ) 514 {movhi-1} (nil)
    (nil))

(insn/i 70 91 71 (set (reg:SI 9 r9)
        (plus:SI (reg:SI 9 r9)
            (const_int 1 [0x1]))) 52 {*addsi3_internal1} (insn_list 69 (nil))
    (expr_list:REG_EQUIV (mem:SI (reg/v:SI 5 r5) 0)
        (nil)))

(insn/i 71 70 89 (set (mem:SI (reg/v:SI 5 r5) 0)
        (reg:SI 9 r9)) 512 {movsi+1} (insn_list:REG_DEP_ANTI 69 (insn_list 70 (nil)))
    (nil))

(insn/i 89 71 92 (set (mem:SI (reg/v:SI 6 r6) 0)
        (reg:SI 0 r0)) 512 {movsi+1} (insn_list:REG_DEP_OUTPUT 71 (insn_list:REG_DEP_ANTI 69 (insn_list 88 (nil))))
    (nil))

(jump_insn/i 92 89 93 (set (pc)
        (if_then_else (eq (reg:CC 68 cr0)
                (const_int 0 [0x0]))
            (label_ref 110)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 69 (insn_list:REG_DEP_ANTI 70 (insn_list:REG_DEP_ANTI 71 (insn_list:REG_DEP_ANTI 88 (insn_list:REG_DEP_ANTI 89 (insn_list 91 (nil)))))))
    (nil))
;; End of basic block 6

(note/i 93 92 139 0 NOTE_INSN_BLOCK_BEG)

;; Start of basic block 7, registers live: 1 [1] 85 98
(note 139 93 94 [bb 7] NOTE_INSN_BASIC_BLOCK)

(insn/i 94 139 95 (set (reg/v:SI 9 r9)
        (const_int 0 [0x0])) 512 {movsi+1} (nil)
    (nil))
;; End of basic block 7

(note/i 95 94 97 "" NOTE_INSN_LOOP_BEG)

;; Start of basic block 8, registers live: 1 [1] 85 98 101
(code_label/i 97 95 140 48 "" [num uses: 1])

(note 140 97 99 [bb 8] NOTE_INSN_BASIC_BLOCK)

(note/i 99 140 100 "" NOTE_INSN_DELETED)

(note/i 100 99 98 "" NOTE_INSN_LOOP_CONT)

(insn/i 98 100 102 (set (reg/v:SI 9 r9)
        (plus:SI (reg/v:SI 9 r9)
            (const_int 1 [0x1]))) 52 {*addsi3_internal1} (nil)
    (nil))

(insn/i 102 98 103 (parallel[ 
            (set (reg:CC 68 cr0)
                (compare:CC (lshiftrt:SI (reg/v:SI 11 r11)
                        (const_int 1 [0x1]))
                    (const_int 0 [0x0])))
            (set (reg/v:SI 11 r11)
                (lshiftrt:SI (reg/v:SI 11 r11)
                    (const_int 1 [0x1])))
        ] ) 215 {lshrsi3_no_power+4} (nil)
    (nil))

(jump_insn/i 103 102 104 (set (pc)
        (if_then_else (ne (reg:CC 68 cr0)
                (const_int 0 [0x0]))
            (label_ref 97)
            (pc))) 763 {jump-4} (insn_list:REG_DEP_ANTI 98 (insn_list 102 (nil)))
    (nil))
;; End of basic block 8

(note/i 104 103 141 "" NOTE_INSN_LOOP_END)

;; Start of basic block 9, registers live: 1 [1] 85 101
(note 141 104 108 [bb 9] NOTE_INSN_BASIC_BLOCK)

(insn/i 108 141 109 (set (mem:SI (reg/v:SI 6 r6) 0)
        (reg/v:SI 9 r9)) 512 {movsi+1} (nil)
    (nil))
;; End of basic block 9

(note/i 109 108 110 0 NOTE_INSN_BLOCK_END)

;; Start of basic block 10, registers live: 1 [1] 85
(code_label/i 110 109 142 46 "" [num uses: 1])

(note 142 110 111 [bb 10] NOTE_INSN_BASIC_BLOCK)

(note/i 111 142 112 0 NOTE_INSN_BLOCK_END)

(insn/i 112 111 113 (set (reg:SI 9 r9)
        (mem:SI (reg/v:SI 6 r6) 0)) 512 {movsi+1} (nil)
    (expr_list:REG_EQUIV (mem:SI (reg/v:SI 6 r6) 0)
        (nil)))

(insn/i 113 112 114 (set (reg:SI 9 r9)
        (plus:SI (reg:SI 9 r9)
            (const_int 1 [0x1]))) 52 {*addsi3_internal1} (insn_list 112 (nil))
    (expr_list:REG_EQUIV (mem:SI (reg/v:SI 6 r6) 0)
        (nil)))

(insn/i 114 113 148 (set (mem:SI (reg/v:SI 6 r6) 0)
        (reg:SI 9 r9)) 512 {movsi+1} (insn_list:REG_DEP_ANTI 112 (insn_list 113 (nil)))
    (nil))
;; End of basic block 10

(note 148 114 115 "" NOTE_INSN_DELETED)

(note/i 115 148 122 0 NOTE_INSN_BLOCK_END)

(note 122 115 123 0 NOTE_INSN_BLOCK_END)

(note 123 122 149 0 NOTE_INSN_BLOCK_END)

(note 149 123 0 "" NOTE_INSN_DELETED)


```
