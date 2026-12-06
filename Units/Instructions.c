proc UNKNOWN stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.pref_flags], 0
        mov           [edx + Instructions.opcode], UNKNOWN_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags], FLAG_IMM
        ret
endp

proc PREF_66 stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_66
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_67 stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_67
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_REPE stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_REPE
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_REPNE stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_REPNE
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_LOCK stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_LOCK
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_CS stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_PREF_CS
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_SS stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_PREF_SS
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_DS stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_PREF_DS
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_ES stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_PREF_ES
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_FS stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_PREF_FS
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc PREF_GS stru, bt
        mov           edx, [stru]
        mov           eax, FLAG_PREF_GS
        or            [edx + Instructions.pref_flags], ax
        ret
endp

proc GRP_80 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags], FLAG_IMM or FLAG_MODRM

.EndProc:
        ret
endp

proc GRP_81 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags], FLAG_IMM or FLAG_MODRM

.EndProc:
        ret
endp

proc GRP_83 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        cmp           cx, 0000_0001b
        je            .Unknown
        cmp           cx, 0000_0100b
        je            .Unknown
        cmp           cx, 0000_0110b
        je            .Unknown
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags], FLAG_IMM or FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc GRP_D0 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], ROL_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        cmp           cx, 0000_0000_0000_0110b
        je            .Unknown
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],1
        mov           [edx + Instructions.flags],FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc GRP_D1 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], ROL_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        cmp           cx, 0000_0000_0000_0110b
        je            .Unknown
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],1
        mov           [edx + Instructions.flags],FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc GRP_D2 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], ROL_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        cmp           cx, 0000_0000_0000_0110b
        je            .Unknown
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], REG_CL or FIN_BIT
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc GRP_D3 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], ROL_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        cmp           cx, 0000_0000_0000_0110b
        je            .Unknown
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], REG_CL or FIN_BIT
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc GRP_F6 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], TEST_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        cmp           cx, 0000_0000_0000_0001b
        je            .Unknown
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_MODRM
        cmp           cx, 0
        jnz           .Opt1
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        or            [edx + Instructions.flags],FLAG_IMM
        jmp           .EndProc

.Opt1:
        mov           [edx + Instructions.optype2], 0
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc GRP_F7 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], TEST_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        cmp           cx, 0000_0000_0000_0001b
        je            .Unknown
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_MODRM
        cmp           cx, 0
        jnz           .Opt1
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        or            [edx + Instructions.flags],FLAG_IMM
        jmp           .EndProc

.Opt1:
        mov           [edx + Instructions.optype2], 0
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc GRP_FE stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], INC_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, 0000_0000_0000_0110b
        test          cx, cx
        jnz           .Unknown
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc GRP_FF stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], INC_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           cx, MASK_MOD
        cmp           cx, 1100_0000b
        jz            .Unknown
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, MASK_OPER
        cmp           ecx, 0000_0000_0000_0111b
        jz            .Unknown
        cmp           cx, 0000_0011b
        jne           .Jmp
        mov           cx, 0000_0010b
        jmp           .Op

.Jmp:
        cmp           cx, 0000_0101b
        jne           .Op
        mov           cx, 0000_0100b
.Op:
        add           [edx + Instructions.opcode], cx
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc ADD_00 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM
        ret
endp

proc ADD_01 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM
        ret
endp

proc ADD_02 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM
        ret
endp

proc ADD_03 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM
        ret
endp

proc ADD_04 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], REG_AL or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags], FLAG_IMM
        ret
endp

proc ADD_05 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADD_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags], FLAG_IMM
        ret
endp

proc OR_08 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], OR_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags], FLAG_MODRM
        ret
endp

proc OR_09 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], OR_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc OR_0A stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], OR_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc OR_0B stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], OR_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc OR_0C stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], OR_OPCODE
        mov           [edx + Instructions.optype1], REG_AL or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc OR_0D stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], OR_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc ADC_10 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADC_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc ADC_11 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADC_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc ADC_12 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADC_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc ADC_13 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADC_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc ADC_14 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADC_OPCODE
        mov           [edx + Instructions.optype1], REG_AL or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc ADC_15 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], ADC_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc SBB_18 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SSB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc SBB_19 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SSB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc SBB_1A stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SSB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc SBB_1B stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SSB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc SBB_1C stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SSB_OPCODE
        mov           [edx + Instructions.optype1], REG_AL or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc SBB_1D stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SSB_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc AND_20 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], AND_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc AND_21 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], AND_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc AND_22 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], AND_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc AND_23 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], AND_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc AND_24 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], AND_OPCODE
        mov           [edx + Instructions.optype1], REG_AL or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc AND_25 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], AND_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc SUB_28 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SUB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc SUB_29 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SUB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc SUB_2A stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SUB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc SUB_2B stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SUB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc SUB_2C stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SUB_OPCODE
        mov           [edx + Instructions.optype1], REG_AL or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc SUB_2D stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SUB_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc XOR_30 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], XOR_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc XOR_31 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], XOR_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc XOR_32 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], XOR_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc XOR_33 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], XOR_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc XOR_34 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], XOR_OPCODE
        mov           [edx + Instructions.optype1], REG_AL or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc XOR_35 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], XOR_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc CMP_38 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CMP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc CMP_39 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CMP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc CMP_3A stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CMP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc CMP_3B stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CMP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc CMP_3C stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CMP_OPCODE
        mov           [edx + Instructions.optype1], REG_AL or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc CMP_3D stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CMP_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc PUSH_SEG stru, bt
        mov           ecx, [bt]
        and           ecx, 0011_1000b
        shr           ecx, 3
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], PUSH_OPCODE
        mov           [edx + Instructions.optype1], SIZE_16 or SEGMENT_REG
        or            byte[edx + Instructions.optype1], cl
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp


proc PUSH_REG stru, bt
        mov           ecx, [bt]
        and           ecx, 0000_0111b
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], PUSH_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        or            byte[edx + Instructions.optype1], cl
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc POP_SEG stru, bt
        mov           ecx, [bt]
        and           ecx, 0011_1000b
        shr           ecx, 3
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], POP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_16 or SEGMENT_REG
        or            byte[edx + Instructions.optype1], cl
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc POP_REG stru, bt
        mov           ecx, [bt]
        and           ecx, 0000_0111b
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], POP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        or            byte[edx + Instructions.optype1], cl
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc INC_REG stru, bt
        mov           ecx, [bt]
        and           ecx, 0000_0111b
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], INC_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        or            byte[edx + Instructions.optype1], cl
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret

endp

proc DEC_REG stru, bt
        mov           ecx, [bt]
        and           ecx, 0000_0111b
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], DEC_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        or            byte[edx + Instructions.optype1], cl
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc XCHG_86 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], XCHG_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc XCHG_87 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], XCHG_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc XCHG_AX stru, bt
        mov           ecx, [bt]
        mov           edx, [stru]
        and           ecx, 0000_0111b
        test          ecx, ecx
        jz            .Nop
        mov           [edx + Instructions.opcode], XCHG_OPCODE
        mov           [edx + Instructions.optype1], REG_AX or FIN_BIT
        mov           [edx + Instructions.optype2], REGISTER or SIZE_DEF
        or            byte[edx + Instructions.optype2], cl
        jmp           .EndProc

.Nop:
        mov           [edx + Instructions.opcode], NOP_OPCODE
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0

.EndProc:
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc MOV_88 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], MOV_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc MOV_89 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], MOV_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc MOV_8A stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], MOV_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype2], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc MOV_8B stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], MOV_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc MOV_C6 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], MOV_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, 0000_0000_0000_0111b
        test          ecx, ecx
        jnz           .Unknown
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_MODRM or FLAG_IMM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc MOV_C7 stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], MOV_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, 0000_0000_0000_0111b
        test          ecx, ecx
        jnz           .Unknown
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_MODRM or FLAG_IMM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc MOV_REG_CONST stru, bt
        mov           ecx, [bt]
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], MOV_OPCODE
        and           ecx, 0000_0111b
        mov           [edx + Instructions.optype1], REGISTER
        or            byte[edx + Instructions.optype1], cl
        mov           ecx, [bt]
        and           ecx, 0000_1000b
        cmp           ecx, 0000_0000b
        jne           @F
        or            [edx + Instructions.optype1], SIZE_8
        mov           [edx + Instructions.optype2], SIZE_8 or CONST
        jmp           .EndProc
@@:
        or            [edx + Instructions.optype1], SIZE_DEF
        mov           [edx + Instructions.optype2], SIZE_DEF or CONST

.EndProc:
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc RET_C3 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], RET_OPCODE
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc MOV_8E stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], MOV_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, 0000_0000_0000_0100b
        test          ecx, ecx
        jnz           .Unknown
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, 0000_0000_0000_0011b
        mov           [edx + Instructions.optype2], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype1], cx
        or            [edx + Instructions.optype1], SIZE_16 or SEGMENT_REG or FIN_BIT
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc MOV_8C stru, bt
        mov           edx, [stru]
        test          byte[edx + Instructions.flags], FLAG_POST_PROCESS
        jnz           .PostProcess
        mov           [edx + Instructions.opcode], MOV_OPCODE
        mov           [edx + Instructions.optype1], REGISTER
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM or FLAG_POST_PROCESS
        jmp           .EndProc

.PostProcess:
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, 0000_0000_0000_0100b
        test          ecx, ecx
        jnz           .Unknown
        movzx         ecx, word[edx + Instructions.optype1]
        and           ecx, 0000_0000_0000_0011b
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], cx
        or            [edx + Instructions.optype2], SIZE_16 or SEGMENT_REG or FIN_BIT
        mov           [edx + Instructions.optype3], 0
        ;mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_MODRM
        jmp           .EndProc

.Unknown:
        stdcall       UNKNOWN, [stru], [bt]

.EndProc:
        ret
endp

proc INT_CD stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], INT_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc INT_CC stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], INT_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],3
        ret
endp

proc MOVSB_A4 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], MOVSB_OPCODE
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc MOVSW_A5 stru, bt
        mov           edx, [stru]
        cmp           [flag], MODE_16
        jne           .size32
        mov           [edx + Instructions.opcode], MOVSW_OPCODE
        jmp           @F

.size32:
        mov           [edx + Instructions.opcode], MOVSD_OPCODE

@@:
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc CMPSB_A6 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CMPSB_OPCODE
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc CMPSW_A7 stru, bt
        mov           edx, [stru]
        cmp           [flag], MODE_16
        jne           .size32
        mov           [edx + Instructions.opcode], CMPSW_OPCODE
        jmp           @F

.size32:
        mov           [edx + Instructions.opcode], CMPSD_OPCODE

@@:
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc SCASB_AE stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], SCASB_OPCODE
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc SCASW_AF stru, bt
        mov           edx, [stru]
        cmp           [flag], MODE_16
        jne           .size32
        mov           [edx + Instructions.opcode], SCASW_OPCODE
        jmp           @F

.size32:
        mov           [edx + Instructions.opcode], SCASD_OPCODE

@@:
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc LODSB_AC stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], LODSB_OPCODE
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc LODSW_AD stru, bt
        mov           edx, [stru]
        cmp           [flag], MODE_16
        jne           .size32
        mov           [edx + Instructions.opcode], LODSW_OPCODE
        jmp           @F

.size32:
        mov           [edx + Instructions.opcode], LODSD_OPCODE

@@:
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc STOSB_AA stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], STOSB_OPCODE
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc STOSW_AB stru, bt
        mov           edx, [stru]
        cmp           [flag], MODE_16
        jne           .size32
        mov           [edx + Instructions.opcode], STOSW_OPCODE
        jmp           @F

.size32:
        mov           [edx + Instructions.opcode], STOSD_OPCODE
@@:
        mov           [edx + Instructions.optype1], 0
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        ret
endp

proc JMP_E9 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JMP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],3
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JMP_EA stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JMP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_32 or CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JMP_EB stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JMP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JZ_74 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JZ_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JL_7C stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JL_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JLE_7E stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JLE_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JB_72 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JB_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JBE_76 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JBE_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JP_7A stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JO_70 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JO_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JS_78 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JS_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JNZ_75 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JNZ_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JGE_7D stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JGE_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JG_7F stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JG_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JAE_73 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JAE_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JA_77 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JA_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JNP_7B stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JNP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JNO_71 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JNO_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JNS_79 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JNS_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc LOOP_E2 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], LOOP_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc LOOPZ_E1 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], LOOPZ_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc LOOPNZ_E0 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], LOOPNZ_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc JCXZ_E3 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], JCXZ_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or CONST or SIGN_CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],2
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc CALL_E8 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CALL_OPCODE
        mov           [edx + Instructions.optype1], SIZE_16 or CONST
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],3
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc CALL_9A stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], CALL_OPCODE
        cmp           [flag], MODE_16
        jne           .size32
        mov           [edx + Instructions.optype1], SIZE_32 or CONST
        jmp           @F

.size32:
        mov           [edx + Instructions.optype1], SIZE_48 or CONST

@@:
        mov           [edx + Instructions.optype2], 0
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.const],0
        mov           [edx + Instructions.flags],FLAG_IMM
        ret
endp

proc TEST_84 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], TEST_OPCODE
        mov           [edx + Instructions.optype1], SIZE_8 or MEMORY
        mov           [edx + Instructions.optype2], SIZE_8 or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp

proc TEST_85 stru, bt
        mov           edx, [stru]
        mov           [edx + Instructions.opcode], TEST_OPCODE
        mov           [edx + Instructions.optype1], SIZE_DEF or MEMORY
        mov           [edx + Instructions.optype2], SIZE_DEF or REGISTER
        mov           [edx + Instructions.optype3], 0
        mov           [edx + Instructions.flags],FLAG_MODRM
        ret
endp