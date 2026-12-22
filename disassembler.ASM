        include '\encoding\win1251.inc'
        include '\win32w.inc'

        format PE GUI 4.0
        entry WinMain

        include         'Units\Instructions.h'
        include         'Units\window.h'

MODE_16           =      0000_0001b
MODE_32           =      0000_0010b
MASK_MODE         =      0000_0011b

REGISTER          =      0000_0000b
MEMORY            =      0010_0000b
CONST             =      0011_0000b
SEGMENT_REG       =      0000_1000b

SIGN_CONST        =      0000_1000_0000_0000b
FIN_BIT           =      0001_0000_0000_0000b
CONST_2           =      0010_0000_0000_0000b

SIZE_8            =      0000_0001_0000_0000b
SIZE_DEF          =      0000_0010_0000_0000b
SIZE_16           =      0000_0011_0000_0000b
SIZE_32           =      0000_0100_0000_0000b
SIZE_48           =      0000_0101_0000_0000b

REG_AL            =      0000_0001_0000_0000b
REG_AX            =      0000_0010_0000_0000b
REG_CL            =      0000_0001_0000_0001b
REG_DX            =      0000_0011_0000_0010b

FLAG_MODRM        =      0000_0001b
FLAG_IMM          =      0000_0010b
FLAG_POST_PROCESS =      0000_0100b
FLAG_MOFFS        =      0000_1000b

MASK_OPER         =      0000_0111b
MASK_SEGREG       =      0000_1000b
MASK_OPTYPE       =      0011_0000b
MASK_MOD          =      1100_0000b
MASK_SIZE         =      0000_0111_0000_0000b

MASK_REG          =      0011_1000b
MASK_MEM          =      0000_0111b

MASK_BP           =      0000_0110b
MASK_EBP          =      0000_0101b
MASK_SIB          =      0000_0100b

MASK_INDEX        =      0011_1000b
MASK_BASE         =      0000_0111b
MASK_SS           =      1100_0000b

FLAG_66           =      0000_0000_0000_0001b
FLAG_67           =      0000_0000_0000_0010b

FLAG_REPE         =      0000_0000_0000_0100b
FLAG_REPNE        =      0000_0000_0000_1000b
FLAG_LOCK         =      0000_0000_0001_0000b
MASK_GR1          =      0000_0000_0001_1100b

FLAG_PREF_ES      =      0000_0000_0010_0000b
FLAG_PREF_CS      =      0000_0000_0100_0000b
FLAG_PREF_SS      =      0000_0000_1000_0000b
FLAG_PREF_DS      =      0000_0001_0000_0000b
FLAG_PREF_FS      =      0000_0010_0000_0000b
FLAG_PREF_GS      =      0000_0100_0000_0000b
MASK_GR2          =      0000_0111_1110_0000b


section '.code' code readable writeable executable

proc WinMain
        invoke        GetCommandLine
        invoke        CommandLineToArgvW, eax, .argvNum
        mov           ebx, eax
        push          eax
        mov           [flag], MODE_16
        mov           esi, 1

        cmp           [.argvNum], 4
        ja            .EndProc
        je            .withMode
        cmp           [.argvNum], 3
        je            .conDef
        stdcall       Window
        jmp           .EndProc

.withMode:
        mov           ecx, [ebx+4*esi]
        stdcall       wStringToNum, ecx
        inc           esi
        cmp           eax, 16
        je            .conDef
        cmp           eax, 32
        jne           .EndProc
        mov           [flag], MODE_32

.conDef:
        mov           eax, [ebx+4*esi]
        inc           esi
        mov           [FileBin], eax
        mov           eax, [ebx+esi*4]
        mov           [FileTxt], eax
        invoke        CreateFile, [FileTxt], GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL, NULL
        mov           ebx, eax
        invoke        WriteFile, eax , bom, 2,.nBytes, NULL
        stdcall       Start, ebx

.EndProc:
        invoke        GetProcessHeap
        invoke        HeapFree, eax, 0, [Mas]
        pop           eax
        invoke        LocalFree, eax
        invoke        ExitProcess, 0

.argvNum                      dd      ?
.nBytes                       dd      ?
endp

proc Start handle
        stdcall       ReadFileProc, [FileBin]
        mov           edi, eax
        test          edi,  edi
        jz            .EndProc
        mov           ecx, eax
        mov           ebx, [Mas]
        add           ecx, ebx

.loop:
        push          ecx
        stdcall       Avto, ebx, Inst, ecx
        mov           ebx, eax
        stdcall       WriteFileProc, Inst, [handle]
        pop           ecx
        cmp           ebx, ecx
        jb            .loop

.EndProc:
        ret
endp

proc wStringToNum uses ebx esi, string
        xor           edx, edx
        xor           eax, eax
        mov           ecx, 10
        mov           esi,[string]
        cmp           word[esi], 0
        je            .EndProc

@@:
        lodsw
        sub           ax, "0"
        cmp           word[esi], 0
        je            @F
        mul           ecx
        add           edx, eax
        jmp           @B

@@:
        add           edx, eax

.EndProc:
        xchg          eax, edx
        ret

endp

proc ReadFileProc uses ebx, NameBIN
        invoke        CreateFile,[NameBIN], GENERIC_READ , FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL
        push          eax
        push          eax
        invoke        GetFileSize, eax, NULL
        mov           ebx, eax
        add           ebx, 16
        mov           [.FileSize], eax
        invoke        GetProcessHeap
        invoke        HeapAlloc, eax, HEAP_ZERO_MEMORY, ebx
        mov           [Mas], eax
        pop           eax
        invoke        ReadFile, eax, [Mas], [.FileSize],.nBytes, NULL
        pop           eax
        invoke        CloseHandle, eax

.EndProc:
        mov           eax, [.FileSize]
        ret

.FileSize                     dd      0
.nBytes                       dd      ?

endp

proc WriteFileProc uses ebx, stru, handle
        mov           ebx, [stru]
        movzx         edi, word[ebx + Instructions.pref_flags]
        test          edi, MASK_GR1
        jz            .Opcode
        test          edi, FLAG_LOCK
        jz            .repe
        mov           eax, LOCK_OPCODE
        jmp           @F

.repe:
        test          edi, FLAG_REPE
        jz            .repne
        mov           eax, REPE_OPCODE
        jmp           @F

.repne:
        mov           eax, REPNE_OPCODE

@@:
        shl           eax, 4
        add           eax, T4
        stdcall       WriteStr,eax,[handle]
        stdcall       WriteStr, space, [handle]

.Opcode:
        movzx         eax, word[ebx + Instructions.opcode]
        push          eax
        shl           eax, 4
        add           eax, T4
        stdcall       WriteStr,eax,[handle]
        stdcall       WriteStr, space, [handle]

.Operand:
        cmp           [ebx + Instructions.optype1], 0
        je            @F
        stdcall       OpPrint,dword[ebx + Instructions.optype1], [handle], [stru]

@@:
        cmp           [ebx + Instructions.optype2], 0
        je            @F
        stdcall       WriteStr, comma, [handle]
        stdcall       OpPrint,dword[ebx + Instructions.optype2], [handle], [stru]

@@:
        cmp           [ebx + Instructions.optype3], 0
        je            @F
        stdcall       WriteStr, comma, [handle]
        stdcall       OpPrint,dword[ebx + Instructions.optype3], [handle], [stru]

@@:
        pop           eax
        cmp           eax, UNKNOWN_OPCODE
        jne           .EndProc
        stdcall       WriteStr, semicl, [handle]
        mov           edx,[ebx + Instructions.const]
        mov           [letter], dx
        stdcall       WriteStr, letter, [handle]

.EndProc:
        stdcall       WriteStr, entstr, [handle]
        ret

endp

proc OpPrint uses edi ebx, optype,handle, stru
        mov           edi, [stru]
        movzx         ebx, word[edi + Instructions.pref_flags]
        movzx         eax, word[optype]
        and           eax, MASK_OPTYPE
        cmp           eax, REGISTER
        jne           .Mem
        test          ebx, FLAG_66
        jz            @F
        xor           [flag], MASK_MODE
        stdcall       RegPrint, [optype], [handle], [stru]
        xor           [flag], MASK_MODE
        jmp           .EndProc

@@:
        stdcall       RegPrint, [optype], [handle], [stru]
        jmp           .EndProc

.Mem:
        cmp           eax, MEMORY
        jne           .Const
        movzx         eax, word[optype]
        and           eax, MASK_SIZE
        cmp           eax, SIZE_8
        je            .size8
        cmp           eax, SIZE_16
        je            .size16
        cmp           eax, SIZE_32
        je            .size32

        test          ebx, FLAG_66
        jz            .memdef
        xor           [flag], MASK_MODE

.memdef:
        cmp           [flag], MODE_16
        jne           .memdef32
        stdcall       WriteStr,wstr,[handle]
        jmp           @F

.memdef32:
        stdcall       WriteStr,dstr,[handle]

@@:
        test          ebx, FLAG_66
        jz            @F
        xor           [flag], MASK_MODE
        jmp           @F

.size8:
        stdcall       WriteStr,bstr,[handle]
        jmp           @F

.size16:
        stdcall       WriteStr,wstr,[handle]
        jmp           @F

.size32:
        stdcall       WriteStr,dstr,[handle]

@@:
        stdcall       WriteStr,opbr,[handle]
        test          ebx, FLAG_67
        jz            @F
        xor           [flag], MASK_MODE
        stdcall       MemPrint, [optype], [handle], [stru]
        xor           [flag], MASK_MODE
        stdcall       WriteStr,clbr,[handle]
        jmp           .EndProc

@@:
        stdcall       MemPrint, [optype], [handle], [stru]
        stdcall       WriteStr,clbr,[handle]
        jmp           .EndProc

.Const:
        test          ebx, FLAG_66
        jz            @F
        xor           [flag], MASK_MODE
        stdcall       ConstPrint, [optype], [handle], [stru]
        xor           [flag], MASK_MODE
        jmp           .EndProc

@@:
        stdcall       ConstPrint, [optype], [handle], [stru]

.EndProc:
        ret
endp

proc ConstPrint uses ebx , optype, handle, stru
        mov           ebx, [stru]
        movzx         edx, word[optype]
        test          edx, CONST_2
        jz            @F
        mov           eax, [ebx + Instructions.const2]
        jmp           .CheckSign

@@:
        mov           eax, [ebx + Instructions.const]

.CheckSign:
        test          edx, SIGN_CONST
        jz            .NotSign
        cmp           [flag], MODE_16
        je            .Size16S
        jmp            .Size32

.NotSign:
        and           edx, MASK_SIZE
        cmp           edx, SIZE_8
        jne           .Size16
        stdcall       HexPrint, eax, oneb, 2
        stdcall       WriteStr,oneb,[handle]
        jmp           .EndProc

.Size16:
        cmp           edx, SIZE_16
        je            .Size16S
        cmp           edx, SIZE_32
        je            .Jmpfar
        cmp           edx, SIZE_48
        je            .Jmpfar
        cmp           [flag], MODE_16
        jne           .Size32

.Size16S:
        stdcall       HexPrint, eax, twob, 4
        stdcall       WriteStr,twob,[handle]
        jmp           .EndProc

.Jmpfar:
        push          edx
        movzx         eax, word[ebx + Instructions.const2]
        stdcall       HexPrint, eax, twob, 4
        stdcall       WriteStr,twob,[handle]
        stdcall       WriteStr,colon,[handle]
        pop           edx
        mov           eax, [ebx + Instructions.const]
        cmp           edx, SIZE_32
        je            .Size16S

.Size32:
        stdcall       HexPrint, eax, fourb, 8
        stdcall       WriteStr,fourb,[handle]

.EndProc:
        ret
endp

proc RegPrint uses ebx, optype, handle, stru
        movzx         eax, word[optype]
        mov           ebx, eax
        and           ax, MASK_OPER
        shl           ax, 3

        and           ebx, MASK_SEGREG
        cmp           ebx, SEGMENT_REG
        je            .SegReg

        movzx         ebx, word[optype]
        and           ebx, MASK_SIZE
        cmp           ebx, SIZE_8
        jne           .sizedef
        add           eax, T2
        jmp           .EndProc

.sizedef:
        cmp           ebx, SIZE_DEF
        je            .mode
        cmp           ebx, SIZE_16
        je            .size16
        jmp           .size32

.mode:
        cmp           [flag], MODE_16
        jne           .size32
.size16:
        add           eax, T3
        jmp           .EndProc

.size32:
        add           eax, T7
        jmp           .EndProc

.SegReg:
        add           eax, T6

.EndProc:
        stdcall       WriteStr,eax,[handle]
        ret
endp

proc MemPrint uses ebx esi, optype, handle, stru
        mov           ebx, [stru]
        movzx         eax, word[ebx + Instructions.pref_flags]
        test          eax, MASK_GR2
        jz            .nopref
        xor           edx, edx
        test          eax, FLAG_PREF_ES
        jnz           @F
        inc           edx
        test          eax, FLAG_PREF_CS
        jnz           @F
        inc           edx
        test          eax, FLAG_PREF_SS
        jnz           @F
        inc           edx
        test          eax, FLAG_PREF_DS
        jnz           @F
        inc           edx
        test          eax, FLAG_PREF_FS
        jnz           @F
        inc           edx

@@:
        shl           edx, 3
        add           edx, T6
        stdcall       WriteStr, edx, [handle]
        stdcall       WriteStr, colon, [handle]
.nopref:

        mov           edx, 12
        movzx         eax, word[optype]
        and           ax, MASK_MOD or MASK_OPER
        cmp           [flag], MODE_16
        jne           .cmpEBP
        cmp           ax, MASK_BP
        jne           .wrtReg
        jmp           @F

.cmpEBP:
        cmp           ax, MASK_EBP
        jne           .cmpSIB

@@:
        mov           eax, [ebx + Instructions.memSh]
        jmp           .Continue

.cmpSIB:
        and           eax, MASK_OPER
        cmp           ax, MASK_SIB
        jne           .wrtReg

.sib:
        movzx         eax, byte[ebx + Instructions.SIBbyte]
        and           ax, MASK_BASE
        movzx         esi, word[optype]
        and           esi, MASK_MOD
        cmp           esi, 0000_0000b
        jne           .base
        cmp           ax, MASK_EBP
        je            .index

.base:
        shl           eax, 3
        add           eax, T7
        stdcall       WriteStr, eax, [handle]

.index:
        movzx         eax, byte[ebx + Instructions.SIBbyte]
        and           ax, MASK_INDEX
        shr           eax, 3
        cmp           ax, MASK_SIB
        je            .sibmem

        movzx         eax, word[optype]
        and           ax, MASK_MOD
        cmp           ax, 0000_0000b
        jne           .hasbase

        movzx         eax, byte[ebx + Instructions.SIBbyte]
        and           ax, MASK_BASE
        cmp           ax, MASK_EBP
        je            .nobase

.hasbase:
        stdcall       WriteStr, plus, [handle]

.nobase:
        movzx         eax, byte[ebx + Instructions.SIBbyte]
        and           ax, MASK_INDEX
        add           eax, T7
        stdcall       WriteStr,eax,[handle]

        movzx         eax, byte[ebx + Instructions.SIBbyte]
        and           ax, MASK_SS
        cmp           ax, 0000_0000b
        je            .memsh
        cmp           ax, 0100_0000b
        je            .ss2
        cmp           ax, 1000_0000b
        je            .ss4
        mov           eax, 8
        jmp           .wrtSS

.ss2:
        mov           eax, 2
        jmp           .wrtSS

.ss4:
        mov           eax, 4

.wrtSS:
        stdcall       HexPrint, eax, scale, 1
        stdcall       WriteStr,scale,[handle]
        jmp           .memsh


.wrtReg:
        movzx         eax, word[optype]
        and           ax, MASK_OPER
        cmp           [flag], MODE_16
        je            .reg16
        shl           eax, 3
        add           eax, T7
        stdcall       WriteStr,eax,[handle]
        jmp           .memsh

.reg16:
        mul           edx
        add           eax, T5
        stdcall       WriteStr,eax,[handle]

.memsh:
        cmp           [ebx + Instructions.memSh], 0
        jz            .EndProc
        test          [ebx + Instructions.memSh], $80000000
        jz            .umem
        stdcall       WriteStr, minus, [handle]
        mov           eax, [ebx + Instructions.memSh]
        neg           eax
        jmp           .Continue

.umem:
        stdcall       WriteStr, plus, [handle]
        mov           eax, [ebx + Instructions.memSh]
        jmp           .Continue


.sibmem:
        movzx         eax, word[optype]
        and           ax, MASK_MOD
        cmp           ax, 0000_0000b
        jne           .memsh
        movzx         eax, byte[ebx + Instructions.SIBbyte]
        and           ax, MASK_BASE
        cmp           ax, MASK_EBP
        jne           .EndProc
        mov           eax, [ebx + Instructions.memSh]

.Continue:
        cmp           [flag], MODE_16
        jne           @F
        stdcall       HexPrint, eax, twob, 4
        stdcall       WriteStr,twob,[handle]
        jmp           .EndProc

@@:
        stdcall       HexPrint, eax, fourb, 8
        stdcall       WriteStr,fourb,[handle]

.EndProc:
        ret
endp

proc HexPrint uses ebx esi, numHex, string, num
        mov           esi, [string]
        mov           ebx, [numHex]
        mov           ecx, [num]

@@:
        mov           ax, bx
        and           al, 0000_0000_0000_1111b
        cmp           al, $0A
        sbb           al, $69
        das
        xor           ah, ah
        mov           [esi+ecx*2], ax
        ror           ebx, 4
        loop          @B
        ret
endp

proc WriteStr uses ebx, str, handle
        mov           ebx, [str]
        mov           eax, [handle]
        cmp           eax, [edithWnd]
        je            .WriteToWindow

.WriteToFile:
        xor           ecx, ecx
.loop:
        mov           dx, [ebx + ecx*2]
        test          dx, dx
        je            .EndProc
        lea           edx, [ebx + ecx*2]
        push          ecx
        invoke        WriteFile, [handle],edx, 2,.nBytes, NULL
        pop           ecx
        inc           ecx
        jmp           .loop

.WriteToWindow:
        invoke        SendMessage, [handle], EM_SETSEL, -1, -1
        invoke        SendMessage, [handle], EM_REPLACESEL,FALSE, ebx
.EndProc:
        ret

.nBytes                       dd      ?
endp

proc Avto uses esi ebx edi, start, stru, endMas

        locals
         prefSt        dd      ?
        endl

        mov           esi, [start]
        movzx         ebx, byte[esi]
        mov           edi, [stru]
        push          edi
        xor           eax, eax
        mov           ecx, sizeof.Instructions / 4
        rep           stosd
        pop           edi
        jmp           .Opcode

.Unknown:
        push          edi
        xor           eax, eax
        mov           ecx, sizeof.Instructions / 4
        rep           stosd
        pop           edi
        mov           esi, [start]
        stdcall       UNKNOWN, [stru], [esi]
        jmp           .StateModRM

.Opcode:
        cmp           [T1 + ebx*4], 0
        je            .Unknown
        movzx         ecx, word[edi + Instructions.pref_flags]
        and           ecx, FLAG_66
        push          ecx
        jz            @F
        xor           [flag], MASK_MODE
@@:
        xor           eax, eax
        stdcall       [T1 + ebx*4], [stru], [esi]
        pop           ecx
        test          ecx, ecx
        jz            @F
        xor           [flag], MASK_MODE
@@:
        mov           [prefSt], esi
        cmp           eax, 0
        jz            @F
        inc           esi
        movzx         ebx, byte[esi]
        jmp           .Opcode

@@:
        cmp           [edi + Instructions.opcode], UNKNOWN_OPCODE
        je            .StateModRM
        inc           esi

.StateModRM:
        movzx         edx, [edi + Instructions.flags]
        test          edx, FLAG_MODRM
        jz            .StateMoffs
        test          [edi + Instructions.pref_flags], FLAG_67
        jz            @F
        xor           [flag],MASK_MODE
        stdcall       ModRM, esi, [stru]
        xor           [flag], MASK_MODE
        add           esi, eax
        jmp           .StateMoffs

@@:
        stdcall       ModRM, esi, [stru]
        add           esi, eax

.StateMoffs:
        movzx         edx, [edi + Instructions.flags]
        test          edx, FLAG_MOFFS
        jz            .StateConst
        test          [edi + Instructions.pref_flags], FLAG_67
        jz            @F
        xor           [flag], MASK_MODE
        stdcall       Moffs, esi, [stru]
        xor           [flag], MASK_MODE
        add           esi, eax
        jmp           .StateConst

@@:
        stdcall       Moffs, esi, [stru]
        add           esi, eax

.StateConst:
        movzx         edx, [edi + Instructions.flags]
        test          edx, FLAG_IMM
        jz            .PostProcess
        test          [edi + Instructions.pref_flags], FLAG_66
        jz            @F
        xor           [flag], MASK_MODE
        stdcall       Const, esi, [stru]
        xor           [flag], MASK_MODE
        add           esi, eax
        jmp           .PostProcess

@@:
        stdcall       Const, esi, [stru]
        add           esi, eax

.PostProcess:
        movzx         edx, [edi + Instructions.flags]
        test          edx, FLAG_POST_PROCESS
        jz            .EndProc
        mov           esi, [prefSt]
        jmp           .Opcode

.EndProc:
        cmp           esi, [endMas]
        jle           .End
        mov           esi, [start]
        jmp           .Unknown

.End:
        mov           eax, esi
        ret

endp

proc Moffs uses ebx esi, bt, stru
        mov           esi, [bt]
        mov           ebx, [stru]
        mov           edx, Instructions.optype1
        movzx         eax, word[ebx + edx]
        and           eax, MASK_OPTYPE
        cmp           eax, MEMORY
        je            @F
        mov           edx, Instructions.optype2
@@:
        cmp           [flag], MODE_16
        jne           .moffs32
        or            word[ebx + edx], MASK_BP
        movzx         eax, word[esi]
        mov           [ebx + Instructions.memSh], eax
        mov           eax, 2
        jmp           .EndProc

.moffs32:
        or            word[ebx + edx], MASK_EBP
        mov           eax, dword[esi]
        mov           [ebx + Instructions.memSh], eax
        mov           eax, 4

.EndProc:
        ret
endp

proc Const uses ebx esi edi, bt, stru

        locals
         numBt        db      0
        endl

        mov           esi, [bt]
        mov           ebx, [stru]
        movzx         eax, word[ebx + Instructions.optype1]
        mov           edi, eax
        and           edi, MASK_OPTYPE
        cmp           edi, CONST
        jne           .optp2
        stdcall       ReadOneConst, esi, [stru], eax
        add           esi, eax
        add           [numBt],al

.optp2:
        movzx         eax, word[ebx + Instructions.optype2]
        mov           edi, eax
        and           edi, MASK_OPTYPE
        cmp           edi, CONST
        jne           .opt3
        stdcall       ReadOneConst, esi, [stru], eax
        add           esi, eax
        add           [numBt],al

.opt3:
        movzx         eax, word[ebx + Instructions.optype3]
        mov           edi, eax
        and           edi, MASK_OPTYPE
        cmp           edi, CONST
        jne           .EndProc
        stdcall       ReadOneConst, esi, [stru], eax
        add           esi, eax
        add           [numBt],al

.EndProc:
        movzx         eax, byte[numBt]
        ret
endp

proc ReadOneConst uses ebx esi, bt, stru, optype
mov           esi, [bt]
        mov           ebx, [stru]
        mov           edx, [optype]
        mov           eax, edx
        and           ax, MASK_SIZE
        cmp           ax, SIZE_8
        je            .size8
        cmp           ax, SIZE_16
        je            .size16
        cmp           ax, SIZE_32
        je            .size32
        cmp           ax, SIZE_48
        je            .size48

        cmp           [flag], MODE_16
        je            .size16
        mov           eax, dword[esi]
        mov           ecx, 4
        jmp           .Store

.size8:
        movsx         eax, byte[esi]
        mov           ecx, 1
        jmp           .Store

.size16:
        movzx         eax, word[esi]
        mov           ecx, 2
        jmp           .Store

.size32:
        movzx         eax, word[esi]
        movzx         ecx, word[esi + 2]
        mov           [ebx + Instructions.const2], ecx
        mov           ecx, 4
        jmp           .Store

.size48:
        mov           eax, dword[esi]
        movzx         ecx, word[esi + 4]
        mov           [ebx + Instructions.const2], ecx
        mov           ecx, 6

.Store:
        test          edx, CONST_2
        jz            @F
        mov           [ebx + Instructions.const2], eax
        jmp           .EndProc
@@:
        add           [ebx + Instructions.const], eax

.EndProc:
        mov           eax, ecx
        ret
endp

proc ModRM uses ebx esi, bt, stru

        locals
         numBt        db      ?
        endl

        mov           [numBt], 1
        mov           esi, [bt]
        movzx         eax, byte[esi]
        mov           ebx, [stru]
        movzx         edx,word[ebx + Instructions.optype1]
        and           edx, FIN_BIT
        test          edx, edx
        jnz           .Op2
        stdcall       ProcOp, [stru], esi, Instructions.optype1
        add           [numBt], al

.Op2:
        movzx         edx,word[ebx + Instructions.optype2]
        test          edx, edx
        jz            .EndProc
        and           edx, FIN_BIT
        test          edx, edx
        jnz           .EndProc
        movzx         edx,word[ebx + Instructions.optype2]
        and           edx, MASK_OPTYPE
        cmp           edx, CONST
        je            .EndProc
        stdcall       ProcOp, [stru], esi, Instructions.optype2
        add           [numBt], al

.EndProc:
        movzx         eax, byte[numBt]
        ret
endp

proc ProcOp uses ebx esi edi, stru, bt, optypeN

        locals
         numBt        db      0
        endl

        mov           esi, [bt]
        movzx         eax, byte[esi]
        mov           ebx, [stru]
        mov           edi, [optypeN]
        movzx         edx, word[ebx + edi]
        and           edx, MASK_OPTYPE
        cmp           edx, REGISTER
        jne           .memory
        mov           ecx, eax
        and           ecx, MASK_MOD
        and           eax, MASK_REG
        shr           eax, 3
        or            eax, ecx
        and           word[ebx + edi],MASK_SIZE or MASK_OPTYPE
        or            [ebx + edi], ax
        jmp           .EndProc

.memory:
        push          eax
        and           eax, MASK_MOD
        cmp           eax, 0000_0000b
        jne           .mod01
        pop           eax
        and           eax, MASK_MOD or MASK_MEM
        and           word[ebx + edi], MASK_SIZE or MASK_OPTYPE
        or            [ebx + edi], ax
        and           eax, MASK_MEM
        cmp           [flag], MODE_16
        jne           .mod00_32
        cmp           eax, MASK_BP
        jne           .nomemsh
        jmp           .disp16

.mod00_32:
        cmp           eax, MASK_SIB
        je            .sib
        cmp           eax, MASK_EBP
        jne           .nomemsh
        jmp           .disp32

.nomemsh:
        mov           [ebx + Instructions.memSh], 0
        jmp           .EndProc

.sib:
        movzx         eax, word[ebx + edi]
        and           eax, MASK_MOD
        inc           esi
        movzx         ecx, byte[esi]
        mov           byte[ebx + Instructions.SIBbyte], cl
        inc           [numBt]

        cmp           eax, 0000_0000b
        jne           @F
        and           ecx, MASK_BASE
        cmp           ecx, MASK_EBP
        je            .disp32
        jmp           .nomemsh

@@:
        cmp           eax, 0100_0000b
        je            .disp8
        cmp           eax, 1000_0000b
        je            .disp32
        jmp           .EndProc

.mod01:
        cmp           eax, 0100_0000b
        jne           .mod10
        pop           eax
        and           eax, MASK_MOD or MASK_MEM
        and           word[ebx + edi],MASK_SIZE or MASK_OPTYPE
        or            [ebx + edi], ax
        cmp           [flag], MODE_16
        jne           .mod01_32
        jmp           .disp8

.mod01_32:
        and           eax, MASK_MEM
        cmp           eax, MASK_SIB
        jne           .disp8
        jmp           .sib

.mod10:
        cmp           eax, 1000_0000b
        jne           .mod11
        pop           eax
        and           eax, MASK_MOD or MASK_MEM
        and           word[ebx + edi],MASK_SIZE or MASK_OPTYPE
        or            [ebx + edi], ax
        cmp           [flag], MODE_16
        jne           .mod10_32
        jmp           .disp16

.mod10_32:
        and           eax, MASK_MEM
        cmp           eax, MASK_SIB
        jne           .disp32
        jmp           .sib

.mod11:
        pop           eax
        and           eax, MASK_MOD or MASK_MEM
        and           word[ebx + edi], MASK_SIZE
        or            word[ebx + edi], REGISTER
        or            [ebx + edi], ax
        jmp           .EndProc

.disp8:
        inc           esi
        movsx         ecx, byte[esi]
        mov           [ebx + Instructions.memSh], ecx
        inc           [numBt]
        jmp           .EndProc

.disp16:
        inc           esi
        movsx         ecx, word[esi]
        mov           [ebx + Instructions.memSh], ecx
        add           [numBt], 2
        jmp           .EndProc

.disp32:
        inc           esi
        mov           ecx,[esi]
        mov           [ebx + Instructions.memSh], ecx
        add           [numBt], 4

.EndProc:
        movzx         eax,byte[numBt]
        ret
endp


        include       'Units\Instructions.c'
        include         'Units\window.c'

section '.data' data readable writeable

        include         'Units\window.di'
        include         'Units\window.du'

fourb                        du      "$00000000",0
twob                         du      "$0000",0
oneb                         du      "$00", 0
scale                        du      "*0",0
bom                          dw      $FEFF
opbr                         du      "[",0
clbr                         du      "]",0
minus                        du      "-",0
plus                         du      "+",0
comma                        du      ", ",0
space                        du      " ",0
semicl                       du      "; ",0
colon                        du      ":",0
letter                       du      " ", 0
bstr                         du      "byte",0
wstr                         du      "word",0
dstr                         du      "dword",0
entstr                       dw      13, 10,0
T1                           dd      ADD_00,ADD_01,ADD_02,ADD_03,ADD_04,ADD_05,PUSH_SEG,POP_SEG,OR_08,OR_09,OR_0A,OR_0B,OR_0C,OR_0D,PUSH_SEG,POP_SEG,\
                                     ADC_10,ADC_11,ADC_12,ADC_13,ADC_14,ADC_15,PUSH_SEG,POP_SEG,SBB_18,SBB_19,SBB_1A,SBB_1B,SBB_1C,SBB_1D,PUSH_SEG,POP_SEG,\
                                     AND_20,AND_21,AND_22,AND_23,AND_24,AND_25,PREF_ES,DAA_27,SUB_28,SUB_29,SUB_2A,SUB_2B,SUB_2C,SUB_2D,PREF_CS,DAS_2F,\
                                     XOR_30,XOR_31,XOR_32,XOR_33,XOR_34,XOR_35,PREF_SS,AAA_37,CMP_38,CMP_39,CMP_3A,CMP_3B,CMP_3C,CMP_3D,PREF_DS,AAS_3F,\
                                     8 dup INC_REG,8 dup DEC_REG,8 dup PUSH_REG,8 dup POP_REG,\
                                     PUSHA_60,POPA_61,BOUND_62,ARPL_63,PREF_FS,PREF_GS,PREF_66,PREF_67,PUSH_68,IMUL_69,PUSH_6A,IMUL_6B,INSB_6C,INS_6D,OUTSB_6E,OUTS_6F,\
                                     JO_70,JNO_71,JB_72,JAE_73,JZ_74,JNZ_75,JBE_76,JA_77,JS_78,JNS_79,JP_7A,JNP_7B,JL_7C,JGE_7D,JLE_7E,JG_7F,\
                                     GRP_80,GRP_81,GRP_82,GRP_83,TEST_84,TEST_85,XCHG_86,XCHG_87,MOV_88,MOV_89, MOV_8A, MOV_8B,MOV_8C,LEA_8D,MOV_8E,GRP_8F,\
                                     8 dup XCHG_AX,CBW_98,CWD_99,CALL_9A,WAIT_9B,PUSHF_9C,POPF_9D,SAHF_9E,LAHF_9F,\
                                     MOV_A0,MOV_A1,MOV_A2,MOV_A3,MOVSB_A4,MOVSW_A5,CMPSB_A6,CMPSW_A7,TEST_A8,TEST_A9,STOSB_AA,STOSW_AB,LODSB_AC,LODSW_AD,SCASB_AE,SCASW_AF,\
                                     16 dup MOV_REG_CONST,GRP_C0,GRP_C1,RET_C2,RET_C3,LES_C4,LDS_C5,MOV_C6,MOV_C7,ENTER_C8,LEAVE_C9,RET_CA,RET_CB,INT_CC,INT_CD,INTO_CE,IRET_CF,\
                                     GRP_D0,GRP_D1,GRP_D2,GRP_D3,12 dup 0,\
                                     LOOPNZ_E0,LOOPZ_E1,LOOP_E2,JCXZ_E3,IN_E4,IN_E5,OUT_E6,OUT_E7,CALL_E8,JMP_E9,JMP_EA,JMP_EB,IN_EC,IN_ED,OUT_EE,OUT_EF,\
                                     PREF_LOCK,0,PREF_REPNE,PREF_REPE,HLT_F4,CMC_F5,GRP_F6,GRP_F7,CLC_F8,STC_F9,CLI_FA,STI_FB,CLD_FC,STD_FD,GRP_FE,GRP_FF
T2                           du      "al",0,0,"cl",0,0,"dl",0,0,"bl",0,0,"ah",0,0,"ch",0,0,"dh",0,0,"bh",0,0
T3                           du      "ax",0,0,"cx",0,0,"dx",0,0,"bx",0,0,"sp",0,0,"bp",0,0,"si",0,0,"di",0,0
T4                           du      "db",6 dup 0,"add",5 dup 0,"or",6 dup 0,"adc",5 dup 0,"sbb",5 dup 0,"and",5 dup 0,"sub",5 dup 0,"xor",5 dup 0,"cmp",5 dup 0,"rol",5 dup 0,"ror",5 dup 0,"rcl",5 dup 0,"rcr",5 dup 0,\
                                     "shl",5 dup 0,"shr",5 dup 0,"xchg",4 dup 0,"sar",5 dup 0,"test",4 dup 0,"nop",5 dup 0,"not",5 dup 0,"neg",5 dup 0,"mul",5 dup 0,"imul",4 dup 0,"div",5 dup 0,"idiv",4 dup 0,"inc",\
                                     5 dup 0,"dec",5 dup 0,"call",4 dup 0,"ret",5 dup 0,"jmp",5 dup 0,"int",5 dup 0,"push",4 dup 0,"pop",5 dup 0,"mov",5 dup 0,"repe",4 dup 0,"repne",0,0,0,"movsb",0,0,0,"movsw",0,0,0,"cmpsb",0,0,0,\
                                     "cmpsw",0,0,0,"scasb",0,0,0,"scasw",0,0,0,"lodsb",0,0,0,"lodsw",0,0,0,"stosb",0,0,0,"stosw",0,0,0,"lock",4 dup 0,"jz",6 dup 0,"jl",6 dup 0,"jle",5 dup 0,"jb",6 dup 0,"jbe",5 dup 0,\
                                     "jp",6 dup 0,"jo",6 dup 0,"js",6 dup 0,"jnz",5 dup 0,"jge",5 dup 0,"jg",6 dup 0,"jae",5 dup 0,"ja",6 dup 0,"jnp",5 dup 0,"jno",5 dup 0,"jns",5 dup 0,"loop",4 dup 0,"loopz",0,0,0,"loopnz",0,0,\
                                     "jcxz",4 dup 0, "movsd",0,0,0,"cmpsd",0,0,0,"scasd",0,0,0,"lodsd",0,0,0,"stosd",0,0,0,"leave",0,0,0,"daa",5 dup 0,"das", 5 dup 0,"aaa", 5 dup 0, "aas", 5 dup 0, "pusha",0,0,0,"pushad",0,0,\
                                     "popa",0,0,0,0,"popad",0,0,0,"bound",0,0,0,"arpl",0,0,0,0,"insb",0,0,0,0,"insw",0,0,0,0,"insd",0,0,0,0,"outsb",0,0,0,"outsw",0,0,0,"outsd",0,0,0,"lea",5 dup 0,"cbw",5 dup 0, "cwde",0,0,0,0,\
                                     "cwd",5 dup 0,"cdq", 5 dup 0,"wait",0,0,0,0,"pushf",0,0,0,"pushfd",0,0,"popf",0,0,0,0,"popfd",0,0,0,"sahf",0,0,0,0,"lahf",0,0,0,0,"les",5 dup 0,"lds",5 dup 0,"into",0,0,0,0,"iret",0,0,0,0,\
                                     "in",6 dup 0,"out",5 dup 0,"hlt",5 dup 0, "cmc",5 dup 0,"clc",5 dup 0,"stc",5 dup 0,"cli",5 dup 0,"sti",5 dup 0,"cld",5 dup 0,"std",5 dup 0,"enter",0,0,0,"jecxz",0,0,0, "retf",0,0,0,0,"iretd",0,0,0
T5                           du      "bx+si",0,"bx+di",0,"bp+si",0,"bp+di",0,"si",0,0,0,0,"di",0,0,0,0,"bp",0,0,0,0,"bx",0,0,0,0
T6                           du      "es",0,0,"cs",0,0,"ss",0,0,"ds",0,0, "fs", 0,0, "gs",0,0
T7                           du      "eax",0,"ecx",0,"edx",0,"ebx",0,"esp",0,"ebp",0,"esi",0,"edi",0
flag                         dw      ?
Mas                          dd      ?
Inst                         Instructions

section '.idata' data import readable writeable

library kernel, 'kernel32.dll',\
        shell, 'shell32.dll',\
        user, 'user32.dll',\
        gdi, 'GDI32.DLL',\
        comdlg, 'comdlg32.dll'
  
import kernel,\
            GetProcessHeap, 'GetProcessHeap',\
            HeapAlloc,  'HeapAlloc',\
            HeapFree, 'HeapFree',\
            CreateFile, 'CreateFileW',\
            GetFileSize, 'GetFileSize',\
            ReadFile, 'ReadFile',\
            WriteFile, 'WriteFile',\
            CloseHandle, 'CloseHandle',\
            GetCommandLine, 'GetCommandLineW',\
            LocalFree, 'LocalFree',\
            GetModuleHandle,'GetModuleHandleW',\
            ExitProcess, 'ExitProcess'

import shell,\
            CommandLineToArgvW, 'CommandLineToArgvW'

import user,\
            RegisterClass,'RegisterClassW',\
            CreateWindowEx,'CreateWindowExW',\
            DefWindowProc,'DefWindowProcW',\
            LoadCursor,'LoadCursorW',\
            LoadMenu,'LoadMenuW',\
            GetMessage,'GetMessageW',\
            DispatchMessage,'DispatchMessageW',\
            GetClientRect,'GetClientRect',\
            SendMessage,'SendMessageW',\
            MoveWindow,'MoveWindow',\
            SetFocus,'SetFocus',\
            TranslateMessage,'TranslateMessage',\
            GetWindowTextLength , 'GetWindowTextLengthW',\
            GetWindowText, 'GetWindowTextW',\
            CheckMenuRadioItem, 'CheckMenuRadioItem',\
            GetMenu, 'GetMenu',\
            PostQuitMessage,'PostQuitMessage'

import gdi,\
            CreateFont,'CreateFontW',\
            DeleteObject,'DeleteObject'

import comdlg,\
            GetOpenFileName, 'GetOpenFileNameW'

section '.rsrc' resource data readable
directory RT_MENU,menus

resource menus,\
           IDR_MENU,LANG_ENGLISH+SUBLANG_DEFAULT,main_menu

  menu main_menu
       menuitem '&File',0,MFR_POPUP
                menuitem '&Input',IDM_INPUT
                menuitem 'Output',IDM_OUTPUT,MFR_END
       menuitem '&Mode',0,MFR_POPUP
                menuitem '&16-bit',IDM_MODE_16,
                menuitem '&32-bit', IDM_MODE_32,MFR_END
       menuitem '&Exit',IDM_EXIT, MFR_END