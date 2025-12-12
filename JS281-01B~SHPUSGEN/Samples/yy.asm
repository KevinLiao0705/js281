;       FILE:   DEMO28.ASM
;       DATE:   2-14-2000

;       DEVICE  OLDREV  ; for old revision
        DEVICE  SX28AC, BANKS8,
        DEVICE  OSCHS3 , TURBO    ;;, WATCHDOG
        ID      'Demo28'
        RESET   INI
;OPTION=7F6


DIRT    EQU 0H
PSW     EQU 3H

;PORTA
;V0     EQU 0
;A1     EQU 1
;A2     EQU 2
;ULSE   EQU 3

;PORTB
D0      EQU 0
D1      EQU 1
D7      EQU 2
D8      EQU 3
D15     EQU 4
ADDLD   EQU 5
LRSEL   EQU 6
;       EQU 7

;PORTC
DASELA  EQU 0
DASELB  EQU 1
DACLK   EQU 2
DALD    EQU 3
OUTCLK  EQU 4
OUTEN   EQU 5
;RSEL   EQU 6
;       EQU 7






;FLAGA
ENABLE_F EQU 0
;C1     EQU 1
;C2     EQU 2
;C3     EQU 3
;C4     EQU 4
;C5     EQU 5
;C6     EQU 6
;C7     EQU 7


; Define Symbols
FLAGA   EQU     8
DATAH   EQU     9
R5      EQU     0AH     ;
R0      EQU     0BH     ;
R1      EQU     0CH     ;
R2      EQU     0DH     ;
R3      EQU     0EH     ;
R4      EQU     0FH




;====================================================================
; Program Begin
;====================================================================

        ORG 0
        JMP INI

; Subroutine

;====================================================================
; Main Program
;====================================================================

INI:
        CLR FSR
        CLR FLAGA
        MOV M,#0FH              ;IO DIRECTION MOD
        MOV W,#00001111B        ;0:OUTPUT 1:INPUT
        MOV !RA,W
        MOV W,#11111111B
        MOV !RB,W
        MOV W,#00111111B
        MOV RC,W
        MOV W,#00000000B
        MOV !RC,W

        MOV M,#0EH              ;PULL HIGH MODE
        MOV W,#00000000B        ; 0: ENABLE 1:DISABLE
        MOV !RB,W
        MOV W,#00000000B
        MOV !RC,W
        MOV W,#11110000B
        MOV !RA,W

        MOV M,#0DH              ;TTL/CMOS SELECT MODE
        MOV W,#0FFH             ;0:CMOS 1:TTL
        MOV !RA,W
        MOV !RB,W
        MOV !RC,W

        MOV M,#0CH              ;SCHMITT SELECT MODE
        MOV W,#0FFH             ;0:ENABLE 1:DISABLE
        MOV !RB,W
        MOV !RC,W

        MOV M,#0AH              ;WAKEUP/INTERRUPT EDGE
        MOV W,#11111111B        ;O:RISING 1:FALLING
        MOV !RB,W

        MOV M,#09H              ;WAKEUP/INTERRUPT FLAG
        MOV W,#00H
        MOV !RB,W

        MOV M,#0BH              ;WAKEUP/INTERRUPT ENABLE MODE
        MOV W,#11111111B        ;0:ENABLE 1:DISABLE
        MOV !RB,W


        MOV     W,#0CFH
        MOV     !OPTION,W       ;BIT7 0:01H ADDRESS W
                                ;     1:01H ADDRESS RTCC
                                ;BIT6 0 RTCC INTERRUPT ENABLE
                                ;     1 RTCC INTERRUPT DISABLE
                                ;BIT5 0:RTCC SOURCE SELECT INTERNAL OSC
                                ;     1:RTCC SOURCE SELECT OUTSIDE PIN
                                ;BIT4 RTCC EDGE SELECT 0;RISING 1:FALLING
                                ;BIT3 PRESCALER ASSIGN
                                ;     0:TO RTCC 1:TO WDT
                                ;BIT012 PRESCAL DIVIDER RATIO


        SETB RC.OUTEN
        SETB RC.OUTCLK
        CLRB RC.DASELA
        CLRB RC.DASELB
        SETB RC.DALD
        SETB RC.DACLK
        CLRB FLAGA.ENABLE_F
        MOV W,#250
        CALL DLYMX
        JMP MAIN

DLYMX:
        MOV R2,W
DLYMX3:
        MOV W,#100
        MOV R1,W
DLYMX2:
        MOV W,#8     ;1000 CYCLE
        MOV R0,W
DLYMX1:
        CLR !WDT     ;1
        DECSZ R0     ;1
        JMP DLYMX1   ;3
        DECSZ R1
        JMP DLYMX2
        DECSZ R2
        JMP DLYMX3
        RET

MAIN:
        CLR !WDT
        SETB RC.OUTEN
        SETB RC.OUTCLK
        CLRB RC.DASELA
        CLRB RC.DASELB
        SETB RC.DALD
        SETB RC.DACLK
CHKLOW:
        CLR !WDT
        SNB RB.ADDLD
        JMP CHKLOW
        SNB RB.LRSEL
        JMP CHKLOW
        SNB RB.ADDLD
        JMP CHKLOW
        SNB RB.LRSEL
        JMP CHKLOW
        SNB RB.ADDLD
        JMP CHKLOW
        SNB RB.LRSEL
        JMP CHKLOW
        SNB RB.ADDLD
        JMP CHKLOW
        SNB RB.LRSEL
        JMP CHKLOW
        SNB RB.ADDLD
        JMP CHKLOW
        SNB RB.LRSEL
        JMP CHKLOW
CHKHI:
        SNB RB.LRSEL
        JMP CHKADD
CHKHI1:
        SB RB.ADDLD
        JMP CHKHI
        MOV W,RB
        MOV R0,W
        AND W,#00010011B
        XOR W,#00000001B
        SB PSW.2
        JMP CHKLOW
;B
        SNB R0.2
        SETB RC.DASELB
        SNB R0.3
        SETB RC.DASELA
        SB FLAGA.ENABLE_F
        JMP CHKLOW
        NOP
        NOP
        NOP
        NOP
        ;;;;;;;;;;;;;;;;;;;;;;;
;C
        CLRB RC.DALD
        NOP
        NOP
        NOP
        NOP
        NOP
        NOP
        NOP
        NOP
        NOP
        ;;;;;;;;;;;;;;;;;;;;;;;
;D
        SETB RC.DALD
        NOP
        NOP
;1
        CLRB RC.OUTCLK
        CLRB RC.OUTEN
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;2
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;3
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;4
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;5
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;6
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;7
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;8
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;9
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;10
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;11
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;12
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;13
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;14
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;15
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        SETB RC.DACLK
;16
        CLRB RC.OUTCLK
        NOP
        NOP
        NOP
        CLRB RC.DACLK
        SETB RC.OUTCLK
        NOP
        NOP
        NOP
        NOP
;;;;;;;;;;;;;;;;;;;;;;;
        NOP
        NOP
        NOP
        NOP
        NOP
        SETB RC.OUTEN
        JMP MAIN

CHKADD:
        MOV W,RB
        AND W,#00011111B
        XOR W,#00010010B
        SNB PSW.2
        SETB FLAGA.ENABLE_F
        SB PSW.2
        CLRB FLAGA.ENABLE_F
CHKADD1:
        SNB RB.LRSEL
        JMP CHKADD1
        JMP CHKHI1












        END                     ; End of program


