;       FILE:   DEMO28.ASM
;       DATE:   2-14-2000

;       DEVICE  OLDREV  ; for old revision
        DEVICE  SX28AC, BANKS8,
        DEVICE  OSCHS3 , TURBO    ;;, WATCHDOG
        ID      'Demo28'
        RESET   INI



DIRT    EQU 0H

PSW     EQU 3H
;PORTA
JA0     EQU 0
JA1     EQU 1
JA2     EQU 2
PULSE   EQU 3

;PORTB
NC0     EQU 0
NC1     EQU 1
NC2     EQU 2
NC3     EQU 3
NC4     EQU 4
NC5     EQU 5
NC6     EQU 6
NC7     EQU 7

;FLAGA
COMM_F  EQU 0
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
DATAL   EQU     0AH     ;
R0      EQU     0BH     ;
R1      EQU     0CH     ;
R2      EQU     0DH     ;
R3      EQU     0EH     ;
R4      EQU     0FH

TESTF   EQU     10H     ;
PULSH1  EQU     11H
PULSH0  EQU     12H     ;
PULSL2  EQU     13H     ;
PULSL1  EQU     14H     ;
PULSL0  EQU     15H     ;
LOOP_CNT        EQU     16H     ;
LOOP_LIM        EQU     17H     ;
RAND_CNT        EQU     18H     ;
RAND_LIM        EQU     19H     ;
PGM_CNT         EQU     1AH     ;
RANDK           EQU     1BH
TESTD           EQU     1CH

PH00    EQU     30H
PH01    EQU     31H
PL00    EQU     32H
PL01    EQU     33H
PL02    EQU     34H

PH10    EQU     35H
PH11    EQU     36H
PL10    EQU     37H
PL11    EQU     38H
PL12    EQU     39H

PH20    EQU     3AH
PH21    EQU     3BH
PL20    EQU     3CH
PL21    EQU     3DH
PL22    EQU     3EH




PH30    EQU     50H
PH31    EQU     51H
PL30    EQU     52H
PL31    EQU     53H
PL32    EQU     54H

PH40    EQU     55H
PH41    EQU     56H
PL40    EQU     57H
PL41    EQU     58H
PL42    EQU     59H

PH50    EQU     5AH
PH51    EQU     5BH
PL50    EQU     5CH
PL51    EQU     5DH
PL52    EQU     5EH

PH60    EQU     70H
PH61    EQU     71H
PL60    EQU     72H
PL61    EQU     73H
PL62    EQU     74H

RAND0_ADR       EQU 76H


;====================================================================
; Program Begin
;====================================================================

        ORG 1
INT_PRG:
        NOP
        NOP
        INC TESTF
        MOV M,#09H              ;WAKEUP/INTERRUPT FLAG
        MOV W,#00H
        MOV !RB,W
        NOP
        NOP
        NOP
        RETI

; Subroutine

DATAADR_TBL:
        ADD PC,W
        RETW 31H
        RETW 36H
        RETW 3BH
        RETW 50H
        RETW 55H
        RETW 5AH
        RETW 70H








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


; Subroutine

;====================================================================
; Main Program
;====================================================================

INI:
        CLR FSR
        CLR FLAGA
        MOV W,#0FH              ;IO DIRECTION MOD
        MOV W,#00000011B        ;0:OUTPUT 1:INPUT
        MOV !RA,W
        MOV W,#11111111B
        MOV RB,W
        MOV W,#11111111B
        MOV !RB,W
        MOV W,#00000000B
        MOV !RC,W

        MOV M,#0EH              ;PULL HIGH MODE
        MOV W,#11111111B        ; 0: ENABLE 1:DISABLE
        MOV !RB,W
        MOV W,#11111111B
        MOV !RC,W
        MOV W,#11111111B
        MOV !RA,W

        MOV M,#0DH              ;TTL/CMOS SELECT MODE
        MOV W,#0FFH             ;0:CMOS 1:TTL
        MOV !RA,W
        MOV !RB,W
        MOV !RC,W

        MOV M,#0CH              ;SCHMITT SELECT MODE
        MOV W,#00H              ;0:ENABLE 1:DISABLE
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


        MOV     W,#0C4H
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








;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHK_PRG:                   ;;
        CLR PUSH_CNT0      ;;
        CLR PUSH_CNT1      ;;
        CLR R0             ;;
        CLR R1             ;;
        CLR R2             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSHI00:                   ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
PUSHI:                     ;;
        NOP                ;;
        NOP                ;;
        SB RA,PULSE        ;;
        JMP PUSLO          ;;
PUSHI1:                    ;;
        INC PUSH_CNT0      ;;
        SNB PSW.2          ;;
        INC PUSH_CNT1      ;;
        ;;;;;;;;;;;;;;;;;;;;;
        MOV W,PUSLK0       ;;
        ADD R0,W           ;;
        MOV W,PUSLK1       ;;
        SNB PSW.0          ;;
        MOV W,++PULSK1     ;;
        ADD R1,W           ;;
        ;;;;;;;;;;;;;;;;;;;;;
        CLRB PSW.2         ;;
        SNB PSW.0          ;;
        INC R2             ;;
        SNB PSW,0          ;;
        DEC R2             ;;
        ;;;;;;;;;;;;;;;;;;;;;
        SNB RA.COMP        ;;
        JMP VOLT_ERR       ;;
        ;;;;;;;;;;;;;;;;;;;;;
        MOV W,PUSH_CNT0    ;;
        XOR W,PUSHK0       ;;
        SB PSW.2           ;;
        JMP PUSHI00        ;;
        MOV W,PUSH_CNT1    ;;
        XOR W,PUSHK1       ;;
        SB PSW.2           ;;
        JMP PUSHI          ;;
        JMP WIDTH_ERR      ;;
        ;;;;;;;;;;;;;;;;;;;;;
        CLR PUSL_CNT0      ;;
        CLR PUSL_CNT1      ;;
        ;;;;;;;;;;;;;;;;;;;;;
PUSL:                      ;;
        SNB RA,PULSE       ;;
        JMP PUSL_END       ;;
        INC PUSL_CNT0      ;;
        SNB PSW.Z          ;;
        INC PUSL_CNT1      ;;
        SNB PSW.Z          ;;
        DEC PUSL_CNT2      ;;
        ;;;;;;;;;;;;;;;;;;;;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        NOP                ;;
        JMP PUSL           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSL_END:
        MOV W,R1
        SUB W,PULS_CNT0
        MOV W,R2
        SB PSW,0
        MOV W,++R2
        SUB W,PULS_CNT1
        SB PSW,0
        JMP DUTY_ERR
        CLR R0
        CLR R1
        CLR R2
        CLR PUSH_CNT0
        CLR PUSH_CNT1
        JMP PUSHI





WIDTH_ERR:
        NOP
        JMP PUSW_ERR
VOLT_ERR:
        NOP
        JMP VOLT_ERR
DUTY_ERR:
        NOP
        JMP DUTY_ERR






        SETB RA.JA2
        SETB RA.PULSE
        CLRB FLAGA.COMM_F
        JMP CHK_START
DLY10US:
        MOV W,#10
        MOV R0,W
DLY10US1:
        DECSZ R0
        JMP DLY10US1
        RET


WAIT_COMM:
        CALL DLY10US
        SNB RA.JA1
        JMP WAIT_COMM
        CALL DLY10US
        SNB RA.JA1
        JMP WAIT_COMM
        CLRB RA.JA2

COMM_PRG:
        CLRB RA.JA2
        MOV W,#30H
        MOV FSR,W
        MOV W,#76
        MOV R1,W
COMM1:
        SNB RA.JA1
        JMP CHK_START
        SNB RA.JA0
        JMP COMM1
        MOV W,RB
        MOV DIRT,W
        INC FSR
        SETB FSR.4
COMM2:
        SNB RA.JA1
        JMP CHK_START
        CALL DLY10US
        SB RA.JA0
        JMP COMM2
        CALL DLY10US
        DECSZ R1
        JMP COMM1

        MOV W,#30H
        MOV FSR,W
        CLR R2
        CLR R3
        MOV W,#74
        MOV R1,W
COMM3:
        MOV W,DIRT
        ADD R2,W
        SNB PSW.0
        INC R3
        INC FSR
        SETB FSR.4
        DECSZ R1
        JMP COMM3
        MOV W,R2
        XOR W,DIRT
        SB PSW.2
        JMP COMM_ERR
        INC FSR
        SETB FSR.4
        MOV W,R3
        XOR W,DIRT
        SB PSW.2
        JMP COMM_ERR
        SETB RA.JA2
        JMP INIT_COMM
COMM_ERR:
        CALL DLY10US
        SB RA.JA1
        JMP COMM_ERR
        CALL DLY10US
        SB RA.JA1
        JMP COMM_ERR
        JMP CHK_START

INIT_COMM:
        MOV FSR,#30H
        MOV W,DIRT
        CLR FSR
        MOV PGM_CNT,W
        CLR R0
        MOV W,#18
        MOV R1,W
        MOV W,#77H
        MOV FSR,W
INIT_COMM1:
        MOV W,DIRT
        SNB PSW.2
        JMP INIT_COMM2
        INC R0
        INC FSR
        SETB FSR.4
        INC FSR
        SETB FSR.4
        DECSZ R1
        JMP INIT_COMM1
INIT_COMM2:
        CLR FSR
        MOV W,R0
        MOV RAND_LIM,W
        SETB FLAGA.COMM_F
INIT_COMM3:
        CALL DLY10US
        SB RA.JA1
        JMP INIT_COMM3
        CALL DLY10US
        SB RA.JA1
        JMP INIT_COMM3

CHK_START:
        SETB RA.JA2
        SETB RA.PULSE
        CALL DLY10US
        SB RA.JA1
        JMP COMM_PRG
        CALL DLY10US
        SB RA.JA1
        JMP COMM_PRG
        SB FLAGA.COMM_F
        JMP CHK_START
        MOV W,RB
        XOR W,#49H
        SB PSW.2
        JMP CHK_START
        CLR FSR
        MOV W,#250
        MOV LOOP_CNT,W
        MOV RAND_CNT,W
        CLR LOOP_LIM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSGEN:                         ;;
        NOP
        SB RA.JA1               ;;
        JMP CHK_START           ;;
        MOV W,RB                ;;
        XOR W,#49H              ;;
        SB PSW.2                ;;
        JMP CHK_START           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV W,#8                ;;
        MOV W,PGM_CNT-W         ;;
        SNB 03.0                ;;
        CLR PGM_CNT             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV W,#7                ;;
        XOR W,PGM_CNT           ;;
        SNB STATUS.2            ;;
        JMP PUSRAND             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        NOP                     ;;9
        NOP                     ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        NOP                     ;;1
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        MOV W,PGM_CNT           ;;
        MOV RANDK,W             ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;31
PUSGEN1:                        ;;
        CALL DATAADR_TBL        ;;
        MOV FSR,W               ;;
        MOV W,DIRT              ;;
        MOV R0,W                ;;
        INC FSR                 ;;
        MOV W,DIRT              ;;
        MOV R1,W                ;;
        INC FSR                 ;;
        MOV W,DIRT              ;;
        MOV R2,W                ;;
        INC FSR                 ;;
        MOV W,DIRT              ;;
        MOV R3,W                ;;
        INC FSR                 ;;
        MOV W,DIRT              ;;
        MOV R4,W                ;;
        INC FSR                 ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        BANK 0                  ;;
        MOV W,R0                ;;
        MOV PULSH0,W            ;;
        MOV W,R1                ;;
        MOV PULSH1,W            ;;
        MOV W,R2                ;;
        MOV PULSL0,W            ;;
        MOV W,R3                ;;
        MOV PULSL1,W            ;;
        MOV W,R4                ;;
        MOV PULSL2,W            ;;
        JMP PUSGEN2             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSRAND:                                ;;
        INC LOOP_CNT                    ;;
        MOV W,LOOP_LIM                  ;;
        MOV W,LOOP_CNT-W                ;;
        SB PSW.0                        ;;
        JMP PUSRAND2                    ;;7
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CLR LOOP_CNT                    ;;6
        INC RAND_CNT                    ;;
        MOV W,RAND_LIM                  ;;
        MOV W,RAND_CNT-W                ;;
        SNB PSW.0                       ;;
        CLR RAND_CNT                    ;;11
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV W,#RAND0_ADR                ;;
        ADD W,RAND_CNT
        ADD W,RAND_CNT                  ;;
        MOV FSR,W                       ;;
        MOV R0,W                        ;;
        MOV W,DIRT                      ;;
        CLR FSR                         ;;
        MOV RANDK,W                       ;;20
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV W,R0                        ;;
        MOV FSR,W                       ;;
        INC FSR                         ;;
        SETB FSR.4                      ;;
        MOV W,DIRT                      ;;
        CLR FSR                         ;;
        MOV LOOP_LIM,W                     ;;
        MOV W,#6                        ;;
        MOV W,RANDK-W                   ;;
        SNB PSW.0                       ;;
        CLR RANDK                       ;;27
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV W,RANDK                     ;;
        JMP PUSGEN1                     ;;31
PUSRAND2:                               ;;
        NOP                             ;;8
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        NOP                             ;;
        MOV W,RANDK                     ;;
        JMP PUSGEN1                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;








PUSGEN2:
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV W,PULSH1            ;;1
        MOV R1,W                ;;1
        MOV W,PULSH0            ;;1
        MOV R0,W                ;;1
        MOV W,R1                ;;1
        SNB STATUS.2            ;;1
        JMP PUSGEN2B            ;;1 9
        NOP                     ;;1
        NOP                     ;;1
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSGEN2A:                       ;;
        MOV W,RANDK             ;;
        MOV RC,W                ;;
        JMP PUSGENH1            ;;
PUSGEN2B:                       ;;
        MOV W,RANDK             ;;
        MOV RC,W                ;;
        JMP PUSGENH3            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSGENH1:                       ;;
        CLRB RA.PULSE           ;;1
        MOV W,#99               ;;
        MOV R0,W                ;;
PUSGENH2:                       ;;
        CLR !WDT                ;;
        DECSZ R0                ;;
        JMP PUSGENH2            ;;
        DECSZ R1                ;;
        JMP PUSGENH1            ;;
        MOV W,PULSH0            ;;
        MOV R0,W                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSGENH3:                       ;;
        CLRB RA.PULSE           ;;
        NOP                     ;;
PUSGENH4:                       ;;
        CLR !WDT                ;;1
        DECSZ R0                ;;1
        JMP PUSGENH4            ;;3
PUSGENL1:                       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        SETB RA.PULSE           ;;
        SETB RA.PULSE
        MOV W,PULSL2            ;;
        MOV R2,W                ;;
        MOV W,PULSL1            ;;
        MOV R1,W                ;;5
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV W,R2                ;;
        OR W,R1                 ;;
        SB STATUS.2             ;;
        JMP PUSGEN1A            ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        JMP PUSGENL4            ;;17
PUSGEN1A:                       ;;
        MOV W,R1                ;;12
        SB STATUS.2             ;;
        INC R2                  ;;
        JMP PUSGENL2B           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSGENL2:                       ;;
        NOP                     ;;
        NOP                     ;;
PUSGENL2A:                      ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
PUSGENL2B:                      ;;
        MOV W,#98               ;;
        MOV R0,W                ;;
PUSGENL3:                       ;;
        CLR !WDT                ;;
        DECSZ R0                ;;
        JMP PUSGENL3            ;;
        DECSZ R1                ;;
        JMP PUSGENL2            ;;
        DECSZ R2                ;;
        JMP PUSGENL2A           ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        NOP                     ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
PUSGENL4:                       ;;
        MOV W,PULSL0            ;;
        MOV R0,W                ;;
PUSGENL5:                       ;;
        CLR !WDT                ;;
        DECSZ R0                ;;
        JMP PUSGENL5            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        JMP PUSGEN





        END                     ; End of program


