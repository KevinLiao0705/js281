
NOKEY_CNT_K     EQU 3
YESKEY_CNT_K    EQU 1
PUSH_CNT_K      EQU 30


SOL_CNT_EADR    EQU 0010H

PRG_00A_EADR    EQU 0012H
PRG_00B_EADR    EQU 0013H
PRG_01A_EADR    EQU 0014H
PRG_01B_EADR    EQU 0015H
PRG_02A_EADR    EQU 0016H
PRG_02B_EADR    EQU 0017H
PRG_03A_EADR    EQU 0018H
PRG_03B_EADR    EQU 0019H
PRG_04A_EADR    EQU 001AH
PRG_04B_EADR    EQU 001BH
PRG_05A_EADR    EQU 001CH
PRG_05B_EADR    EQU 001DH

PRG_06A_EADR    EQU 001EH
PRG_06B_EADR    EQU 001FH
PRG_07A_EADR    EQU 0020H
PRG_07B_EADR    EQU 0021H
PRG_08A_EADR    EQU 0022H
PRG_08B_EADR    EQU 0023H
PRG_09A_EADR    EQU 0024H
PRG_09B_EADR    EQU 0025H
PRG_10A_EADR    EQU 0026H
PRG_10B_EADR    EQU 0027H
PRG_11A_EADR    EQU 0028H
PRG_11B_EADR    EQU 0029H

PRG_12A_EADR    EQU 002AH
PRG_12B_EADR    EQU 002BH
PRG_13A_EADR    EQU 002CH
PRG_13B_EADR    EQU 002DH
PRG_14A_EADR    EQU 002EH
PRG_14B_EADR    EQU 002FH
PRG_15A_EADR    EQU 0030H
PRG_15B_EADR    EQU 0031H
PRG_16A_EADR    EQU 0032H
PRG_16B_EADR    EQU 0033H
PRG_17A_EADR    EQU 0034H
PRG_17B_EADR    EQU 0035H


VALU_BASE_EADR  EQU 0100H ; 100

SOL_W1_EADR     EQU 0100H
SOL_C1_EADR     EQU 0102H
SOL_V1_EADR     EQU 0104H

SOL_W2_EADR     EQU 0106H
SOL_C2_EADR     EQU 0108H
SOL_V2_EADR     EQU 010AH

SOL_W3_EADR     EQU 010CH
SOL_C3_EADR     EQU 010EH
SOL_V3_EADR     EQU 0110H

SOL_W4_EADR     EQU 0112H
SOL_C4_EADR     EQU 0114H
SOL_V4_EADR     EQU 0116H

SOL_W5_EADR     EQU 0118H
SOL_C5_EADR     EQU 011AH
SOL_V5_EADR     EQU 011CH

SOL_W6_EADR     EQU 011EH
SOL_C6_EADR     EQU 0120H
SOL_V6_EADR     EQU 0122H


TUN_WDNLIM_EADR EQU 0124H
TUN_WUPLIM_EADR EQU 0126H

TUN_CDNLIM_EADR EQU 0128H
TUN_CUPLIM_EADR EQU 012AH

TUN_VDNLIM_EADR EQU 012CH
TUN_VUPLIM_EADR EQU 012EH

TUN_W_EADR      EQU 0130H
TUN_C_EADR      EQU 0132H
TUN_V_EADR      EQU 0134H


AD1ZERO_EADR    EQU 0200H
AD1GAIN_EADR    EQU 0202H
AD2ZERO_EADR    EQU 0204H
AD2GAIN_EADR    EQU 0206H
AD3ZERO_EADR    EQU 0208H
AD3GAIN_EADR    EQU 020AH
AD4ZERO_EADR    EQU 020CH
AD4GAIN_EADR    EQU 020EH
AD5ZERO_EADR    EQU 0210H
AD5GAIN_EADR    EQU 0212H
AD6ZERO_EADR    EQU 0214H
AD6GAIN_EADR    EQU 0216H


PARA00_EADR     EQU 0300H
PARA01_EADR     EQU 0302H
PARA02_EADR     EQU 0304H
PARA03_EADR     EQU 0306H


LCDCSB1_ADDR    EQU B8FFH    ;10111110,11111111  CS6
LCDCSB0_ADDR    EQU B8FEH    ;10111110,11111110  CS6

LCDCSA1_ADDR    EQU BFFFH    ;10111111,11111111  CS7
LCDCSA0_ADDR    EQU BFFEH    ;10111111,11111110  CS7

KEYCS0_ADDR     EQU BEF9H    ;10111110,11111001  CS0
KEYCS1_ADDR     EQU BFF9H    ;10111111,11111001  CS1
KEYCS2_ADDR     EQU BEFBH    ;10111110,11111011  CS2
KEYCS3_ADDR     EQU BFFBH    ;10111111,11111011  CS3
OUTCS0_ADDR     EQU BEFCH    ;10111110,11111100  CS2
OUTCS1_ADDR     EQU BFFDH    ;10111111,11111101  CS3


PUSV_ADDR       EQU 77FFH    ;01110111,11111111  PUS VOLTAGE
PUSCPU_ADDR     EQU 6FFFH    ;01101111,11111111


;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;ES             REG P0.0    ;PIN39
;UZ             REG P0.1    ;PIN38
;CLK            REG P0.2    ;PIN37
;IO             REG P0.3    ;PIN36
;RST            REG P0.4    ;PIN35
;SB             REG P0.5    ;PIN34
;CL             REG P0.6    ;PIN33
;DA             REG P0.7    ;PIN32

LED             REG P1.0    ;PIN1
EWP             REG P1.1    ;PIN2
SCL             REG P1.2    ;PIN3
SDAB            REG P1.3    ;PIN4
ADS0            REG P1.4    ;PIN5
ADS1            REG P1.5    ;PIN6
ADS2            REG P1.6    ;PIN7
BUZ             REG P1.7    ;PIN8

;CLI            REG P2.0    ;PIN22
;WPBI           REG P2.1    ;PIN23
;DABI           REG P2.2    ;PIN24
;IO             REG P2.3    ;PIN25
;RST            REG P2.4    ;PIN26
ADCS            REG P2.5    ;PIN27
;CL             REG P2.6    ;PIN28
;DA             REG P2.7    ;PIN29

ADRC            REG P3.0    ;PIN10  ;RXD
;WPB            REG P3.1    ;PIN11  ;TXD
JA0             REG P3.2    ;PIN12  ;INT0
RADI_OUT        REG P3.3    ;PIN13  ;INT1
JA2             REG P3.4    ;PIN14  ;T0
JA1             REG P3.5    ;PIN15  ;T1
ADCE            REG P3.6    ;PIN16  ;WR
;DA             REG P3.7    ;PIN17  ;RD


VSWR0		EQU 08H
VSWR1		EQU 09H

WIDTH_L         EQU 10H
WIDTH_H         EQU 11H
CYCLE_L         EQU 12H
CYCLE_H         EQU 13H
VOLT_L          EQU 14H
VOLT_H          EQU 15H
FREQ_L          EQU 16H
FREQ_H          EQU 17H
ADBUF0          EQU 18H
ADBUF1          EQU 19H
ADBUF2          EQU 1AH
ADBUF3          EQU 1BH
ADBUF4          EQU 1CH
ADBUF5          EQU 1DH
ADBUF6          EQU 1EH
ADBUF7          EQU 1FH



EE_F            REG 20H.0
OVER_F          REG 20H.1
OPPO_F          REG 20H.2
PUSH_F          REG 20H.3
PUSH2_F         REG 20H.4
PULSEON_F       REG 20H.5
SETWCV_F        REG 20H.6
WSOL_F          REG 20H.7

LCDAB_F         REG 21H.0
PSBEGIN_F       REG 21H.1
MM_F            REG 21H.2
;USH_F          REG 21H.3
;USH2_F         REG 21H.4
;ULSEON_F       REG 21H.5
;ETWCV_F        REG 21H.6
;SOL_F          REG 21H.7


;PON_W           REG 24H.0
;S01_W           REG 24H.1
;S02_W           REG 24H.2
;S03_W           REG 24H.3
;S04_W           REG 24H.4
;S05_W           REG 24H.5
;S06_W           REG 24H.6
;POFF_W          REG 24H.7


;WUP_W           REG 25H.0
;WDN_W           REG 25H.1
;CUP_W           REG 25H.2
;CDN_W           REG 25H.3
;VUP_W           REG 25H.4
;VDN_W           REG 25H.5
;ESC_W           REG 25H.6
;MOD_W           REG 25H.7


;SPRG_W           REG 26H.0
;ENT_W           REG 26H.1  ;2
;RL_W            REG 26H.2  ;3
;RR_W            REG 26H.3  ;4
;UP_W            REG 26H.4  ;5
;ADD_W           REG 26H.5
;DN_W            REG 26H.6
;DEC_W           REG 26H.7


;CH0_W           REG 27H.0
;CH1_W           REG 27H.1
;SOL_W           REG 27H.2
;TUN_W           REG 27H.3
;PRG_W          REG 27H.4
;;W30            REG 27H.5
;;W31            REG 27H.6
;;W32            REG 27H.7



SOL_W           REG 24H.0
S01_W           REG 24H.1
S02_W           REG 24H.2
S03_W           REG 24H.3
S04_W           REG 24H.4
S05_W           REG 24H.5
S06_W           REG 24H.6
TUN_W           REG 24H.7


WUP_W           REG 25H.0
WDN_W           REG 25H.1
CUP_W           REG 25H.2
CDN_W           REG 25H.3
VUP_W           REG 25H.4
VDN_W           REG 25H.5
MOD_W           REG 25H.6
ENT_W           REG 25H.7


UP_W            REG 26H.0
ADD_W           REG 26H.1  ;2
DN_W            REG 26H.2  ;3
DEC_W           REG 26H.3  ;4
RL_W            REG 26H.4  ;5
RR_W            REG 26H.5
ESC_W           REG 26H.6
SPRG_W          REG 26H.7


CH0_W           REG 27H.0
CH1_W           REG 27H.1
PON_W           REG 27H.2
POFF_W          REG 27H.3
PRG_W           REG 27H.4
;W30            REG 27H.5
;W31            REG 27H.6
;W32            REG 27H.7


;LEDB0
;DUTY1_L         REG 28H.0
;DUTY4_L         REG 28H.1
;DUTY2_L         REG 28H.2
;DUTY5_L         REG 28H.3
;DUTY3_L         REG 28H.4
;DUTY6_L         REG 28H.5
;RYA_L           REG 28H.6
;RYB_L           REG 28H.7



;LEDB1
;MOD0_L          REG 29H.0
;MOD1_L          REG 29H.1
;MOD2_L          REG 29H.2
;YA_L           REG 29H.3
;RYA             REG 29H.4
;RYB             REG 29H.5
;YB             REG 29H.6
;PCS1_L         REG 29H.7

;LEDB0
MOD0_L          REG 28H.0
DUTY1_L         REG 28H.1
DUTY2_L         REG 28H.2
DUTY3_L         REG 28H.3
DUTY4_L         REG 28H.4
DUTY5_L         REG 28H.5
DUTY6_L         REG 28H.0
MOD1_L          REG 28H.7



;LEDB1
RYA_L           REG 29H.0
RYB_L           REG 29H.1
MOD2_L          REG 29H.2
VSWR_OUT        REG 29H.3
RYA             REG 29H.4
RYB             REG 29H.5
;YB             REG 29H.6
;PCS1_L         REG 29H.7








FLAGA           EQU 20H
FLAGB           EQU 21H
FLAGC           EQU 22H
FLAGD           EQU 23H
KEY0            EQU 24H
KEY1            EQU 25H
KEY2            EQU 26H
KEY3            EQU 27H
LEDB0           EQU 28H
LEDB1           EQU 29H
VSWR2           EQU 2AH
VSWR3           EQU 2BH
MBUF0           EQU 2CH
MBUF1           EQU 2DH
MBUF2           EQU 2EH
MBUF3           EQU 2FH


EEADR0          EQU 30H
EEADR1          EQU 31H
LCDX            EQU 32H
LCDY            EQU 33H
KEY_TEMP        EQU 34H
NOKEY_CNT       EQU 35H
YESKEY_CNT      EQU 36H
SH_CNT          EQU 37H
SH_BUF          EQU 38H
SH_BUF0         EQU 39H
SH_BUF1         EQU 3AH
MOD_CNT         EQU 3BH
PUSH_CNT        EQU 3CH
PULSE_MOD       EQU 3DH
PULSE_CNT       EQU 3EH
RADI            EQU 3FH

DISP4           EQU 40H
DISP3           EQU 41H
DISP2           EQU 42H
DISP1           EQU 43H
DISP0           EQU 44H
LIMA0           EQU 45H
LIMA1           EQU 46H
LIMB0           EQU 47H
LIMB1           EQU 48H
INIA0           EQU 49H
INIA1           EQU 4AH
SPRG_CNT        EQU 4BH
AD_CNT          EQU 4CH
CHKSUM0         EQU 4DH
CHKSUM1         EQU 4EH
VSWRSH          EQU 4FH

AD1VALU0        EQU 50H
AD1VALU1        EQU 51H

AD2VALU0        EQU 52H
AD2VALU1        EQU 53H

AD3VALU0        EQU 54H
AD3VALU1        EQU 55H

AD4VALU0        EQU 56H
AD4VALU1        EQU 57H

AD5VALU0        EQU 58H
AD5VALU1        EQU 59H

AD6VALU0        EQU 5AH
AD6VALU1        EQU 5BH


KK0             EQU 5CH
KK1             EQU 5DH
KK2             EQU 5EH
KK3             EQU 5FH
KK4             EQU 60H
KK5             EQU 61H
KK6             EQU 62H
KK7             EQU 63H
KK8             EQU 64H
KK9             EQU 65H
LED_CNT         EQU 66H




STACK_K         EQU 68H






	SYMBOLS ON
	ORG 00H
	JMP START
;;      ORG 03H
;;      JMP INT0_PRG
;;      ORG 0BH
;;      JMP TIME0_PRG
;;      ORG 13H
;;      JMP INT1_PRG
;;      ORG 1BH
;;      JMP TIME1_PRG
;;      ORG 23H
;;      JMP RTX_PRG


NOPPI:
	NOP
	RET
SET_PUSV:
	MOV R1,#0
	JZ SET_PUSV0
	PUSH A
	MOV EEADR0,#<PARA01_EADR
	MOV EEADR1,#>PARA01_EADR
	CALL RBT64
	POP B
	MUL AB
	MOV R1,A
	MOV R2,B
	MOV R3,#128
	CALL D2D_1D
	MOV A,R1
	PUSH A
	MOV EEADR0,#<PARA00_EADR
	MOV EEADR1,#>PARA00_EADR
	CALL RBT64
	POP A
	ADD A,R0
	MOV R1,A
SET_PUSV0:
	MOV R3,#8
SET_PUSV1:
	MOV A,R1
	RRC A
	MOV R1,A
	MOV A,R2
	RLC A
	MOV R2,A
	DJNZ R3,SET_PUSV1
	MOV A,R2
	MOV DPTR,#PUSV_ADDR
	MOVX @DPTR,A
	CLR JA2
	SETB JA2
	CLR JA2
	SETB JA2
	CLR JA2
	SETB JA2
	RET


START:
	NOP
	NOP
	NOP
	MOV SP,#STACK_K
	CALL NOPPW
	CALL NOPPI
	CALL NOPPM
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;HHGG:
;	MOV VSWR0,#100
;	MOV VSWR1,#0
;	MOV VSWR2,#16
;	MOV VSWR3,#0
;	JMP TEST_VSWR
;VSWR_END:
;	NOP
;	NOP
;	JMP HHGG
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV FLAGA,#0
	MOV FLAGB,#0
	MOV LEDB0,#0
	MOV LEDB1,#0
	SETB RYA
	SETB RYB
	CLR RADI_OUT
	CALL NOPPH
	CALL NOPP2
	CALL NOPPK
TEST1:
	MOV A,#100
 ;      CALL SET_PUSV
 ;      JMP TEST1
;       CALL ADFILT
;       NOP
;       JMP TEST1


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL INIT_LCD                 ;;
	CLR OPPO_F                    ;;
	CALL DISP_TITLE               ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN_INIT:                            ;;
;	CALL DLYMS
;	CPL LED
;	JMP MAIN_INIT


	MOV EEADR0,#<PARA02_EADR      ;;
	MOV EEADR1,#>PARA02_EADR      ;;
	CALL RBT64                    ;;
	MOV RADI,A                    ;;
				      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV EEADR0,#<PARA03_EADR      ;;
	MOV EEADR1,#>PARA03_EADR      ;;
	CALL RBT64                    ;;
	MOV VSWRSH,A                  ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV PULSE_MOD,#0              ;;
	MOV EEADR0,#<SOL_CNT_EADR     ;;
	MOV EEADR1,#>SOL_CNT_EADR     ;;
	CALL RBT64                    ;;
	MOV PULSE_CNT,A               ;;
	MOV A,PULSE_CNT               ;;
	CLR C                         ;;
	SUBB A,#6                     ;;
	JC $+5                        ;;
	MOV PULSE_CNT,#0              ;;
	MOV PULSE_CNT,#0
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL GET_SOL                  ;;
	JMP MAIN                      ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
COMMSEG:                              ;;
	CALL RBT64                    ;;
	PUSH A                        ;;
	CALL RBT64                    ;;
	MOV R2,A                      ;;
	POP A                         ;;
	MOV R1,A                      ;;
	MOV R3,#100                   ;;
	CALL D2D_1D                   ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,R4                      ;;
	JNZ COMMSEG1                  ;;
	MOV R4,#100                   ;;
	DEC R1                        ;;
COMMSEG1:                             ;;
	MOV A,R4                      ;;
	CALL OUTDATA                  ;;
	CALL DLYMS                    ;;
	MOV A,R1                      ;;
	CALL OUTDATA                  ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL RBT64                    ;;
	MOV R4,A                      ;;
	CALL RBT64                    ;;
	MOV R5,A                      ;;
	MOV A,R4                      ;;
	CLR C                         ;;
	SUBB A,#25                    ;;
	MOV R4,A                      ;;
	MOV A,R5                      ;;
	SUBB A,#0                     ;;
	MOV R5,A                      ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,R4                      ;;
	MOV R1,A                      ;;
	MOV A,R5                      ;;
	MOV R2,A                      ;;
	MOV R3,#100                   ;;
	CALL D2D_1D                   ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,R1                      ;;
	MOV R5,A                      ;;
	MOV A,R2                      ;;
	MOV R6,A                      ;;
	MOV A,R4                      ;;
	JNZ COMMSEG2                  ;;
	MOV R4,#100                   ;;
	MOV A,R1                      ;;
	CLR C                         ;;
	SUBB A,#1                     ;;
	MOV R5,A                      ;;
	MOV A,R2                      ;;
	SUBB A,#0                     ;;
	MOV R6,A                      ;;
COMMSEG2:                             ;;
	MOV A,R4                      ;;
	CALL OUTDATA                  ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL DLYMS                    ;;
	MOV A,R5                      ;;
	CALL OUTDATA                  ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL RBT64                    ;;
	MOV A,R6                      ;;
        CALL OUTDATA                  ;;
	RET                           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

NOPPH:
	NOP
        NOP
        RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
COMM:                                 ;;
	MOV DPTR,#PUSCPU_ADDR         ;;
        CLR A                         ;;
	MOVX @DPTR,A                  ;;
        CALL DLYMS                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CLR JA1                       ;;
	MOV CHKSUM0,#0                ;;
	MOV CHKSUM1,#0                ;;
COMM0:                                ;;
        CALL DLYMS                    ;;
	JB JA2,COMM0                  ;;
        CALL DLYMS                    ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV B,PULSE_CNT               ;;
	MOV A,PULSE_MOD               ;;
        CJNE A,#1,$+6                 ;;
        MOV B,#6                      ;;
	CJNE A,#2,$+6                 ;;
	MOV B,#7                      ;;
        MOV A,B                       ;;
	CALL OUTDATA                  ;;
        CALL DLYMS                    ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV EEADR0,#<VALU_BASE_EADR   ;;
        MOV EEADR1,#>VALU_BASE_EADR   ;;
	MOV R7,#6                     ;;
COMM1:                                ;;
	CALL COMMSEG                  ;;
	CALL RBT64                    ;;
        DJNZ R7,COMM1                 ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        CALL OUTDATA                  ;;NO USE
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV EEADR0,#<TUN_W_EADR       ;;
	MOV EEADR1,#>TUN_W_EADR       ;;
        CALL COMMSEG                  ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL DLYMS                    ;;NO USE
	CLR A                         ;;
        CALL OUTDATA                  ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV EEADR0,#<PRG_00A_EADR     ;;
	MOV EEADR1,#>PRG_00A_EADR     ;;
        MOV R7,#36                    ;;
COMM2:                                ;;
	CALL RBT64                    ;;
	CALL OUTDATA                  ;;
	DJNZ R7,COMM2                 ;;
	CALL DLYMS                    ;;
        MOV A,CHKSUM0                 ;;
	CALL OUTDATA1                 ;;
        CALL DLYMS                    ;;
        MOV A,CHKSUM1                 ;;
        CALL OUTDATA1                 ;;
	MOV R4,#0                     ;;
COMM3:                                ;;
        CALL DLYMS                    ;;
	JB JA2,COMM4                  ;;
	MOV DPTR,#PUSCPU_ADDR         ;;
        CLR A                         ;;
	MOVX @DPTR,A                  ;;
        SETB JA1                      ;;
	CALL DLY01S                   ;;
        JMP COMM                      ;;
COMM4:                                ;;
	MOV DPTR,#PUSCPU_ADDR         ;;
	CLR A                         ;;
	MOVX @DPTR,A                  ;;
	CALL DLYMS                    ;;
        SETB JA1                      ;;
	CALL DLYMS                    ;;
        RET                           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

OUTDATA:
        PUSH A
        ADD A,CHKSUM0
	MOV CHKSUM0,A
	CLR A
        ADDC A,CHKSUM1
	MOV CHKSUM1,A
        POP A
OUTDATA1:
        MOV DPTR,#PUSCPU_ADDR
        MOVX @DPTR,A
	NOP
	NOP
	CLR JA0
	CALL DLYMS
        SETB JA0
	RET






;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN:                                 ;;
        MOV A,#0
	CALL SET_PUSV


	CLR LCDAB_F                   ;;
	CALL CLRSCR                   ;;
	CALL DISP_METERS              ;;
	CALL DISP_METERV              ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	SETB LCDAB_F                  ;;
	CALL CLRSCR                   ;;
	CALL DISP_PULSEA              ;;UP LINE
	CALL DISP_PULSEB              ;;DISP FONT
	CALL DISP_PULSEC1             ;;WIDTH
	CALL DISP_PULSEC2             ;;CYCLE
	CALL DISP_PULSEC3             ;;VOLT
	CALL DISP_PULSEC4             ;;FREQ
	CALL DISP_DUTY                ;;DUTY
	JMP MAIN_LOOP
MAIN_LOOPB:
	CALL BEEP
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN_LOOP:                      ;;
	INC LED_CNT             ;;
	MOV A,LED_CNT           ;;
	ANL A,#00111111B        ;;
	JNZ $+4                 ;;
	CPL LED                 ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL DISPLED            ;;
	CALL ADFILT             ;;
	CLR LCDAB_F             ;;
	CALL DISP_METERV        ;;
	SETB LCDAB_F            ;;
	MOV A,#1                ;;
	CALL DLYMX              ;;
	CALL KEYBO              ;;
	JNB CH0_W,$+6           ;;
	LJMP CH0_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB CH1_W,$+6           ;;
	LJMP CH1_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB MOD_W,$+6           ;;
	LJMP SETA_PRG           ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JB PSBEGIN_F,SSS
	SETB PSBEGIN_F          ;;<<
	LJMP PON_PRG            ;;<<<
SSS:
	JNB PON_W,$+6           ;;
	LJMP PON_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB POFF_W,$+6          ;;
	LJMP POFF_PRG           ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB SOL_W,$+6           ;;
	LJMP SOL_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB TUN_W,$+6           ;;
	LJMP TUN_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB PRG_W,$+6           ;;
	LJMP PRG_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,PULSE_MOD         ;;
	JNZ MAIN_LOOP0          ;;
	JNB S01_W,$+6           ;;
	LJMP S01_PRG            ;;
	JNB S02_W,$+6           ;;
	LJMP S02_PRG            ;;
	JNB S03_W,$+6           ;;
	LJMP S03_PRG            ;;
	JNB S04_W,$+6           ;;
	LJMP S04_PRG            ;;
	JNB S05_W,$+6           ;;
	LJMP S05_PRG            ;;
	JNB S06_W,$+6           ;;
	LJMP S06_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN_LOOP0:                     ;;
	MOV A,PULSE_MOD         ;;
	XRL A,#1                ;;
	JNZ MAIN_LOOP1          ;;
	JNB WUP_W,$+6           ;;
	LJMP WUP_PRG            ;;
	JNB WDN_W,$+6           ;;
	LJMP WDN_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB CUP_W,$+6           ;;
	LJMP CUP_PRG            ;;
	JNB CDN_W,$+6           ;;
	LJMP CDN_PRG            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB VUP_W,$+6           ;;
	LJMP VUP_PRG            ;;
	JNB VDN_W,$+6           ;;
	LJMP VDN_PRG            ;;
MAIN_LOOP1:                     ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,PULSE_MOD         ;;
	XRL A,#2                ;;
	JZ $+5                  ;;
	LJMP MAIN_LOOP          ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB SPRG_W,$+6          ;;
	LJMP SPRG_PRG           ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,SH_CNT            ;;
	JNZ $+5                 ;;
	LJMP MAIN_LOOP          ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB RL_W,$+6            ;;
	LJMP SPRG_RL            ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB RR_W,$+6            ;;
        LJMP SPRG_RR            ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
        JNB ADD_W,$+6           ;;
        LJMP SPRG_ADD           ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
	JNB DEC_W,$+6           ;;
        LJMP SPRG_DEC           ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
	JMP MAIN_LOOP           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

CH0_PRG:
        JB PUSH2_F,$+5
	CPL RYA
	JMP MAIN_LOOPB
CH1_PRG:
	JB PUSH2_F,$+5
	CPL RYB
	JMP MAIN_LOOPB

PMODLED_TBL:
	INC A
	MOVC A,@A+PC
	RET
	DB 00000001B ;0
	DB 00000010B ;1
	DB 00000100B ;2

PCNTLED_TBL:
	INC A
	MOVC A,@A+PC
	RET
	DB 00000010B ;0
	DB 00000100B ;1
	DB 00001000B ;2
	DB 00010000B ;3
	DB 00100000B ;4
	DB 01000000B ;5

DISPLED:
	CLR MOD0_L
	CLR MOD1_L
	CLR MOD2_L
	MOV A,PULSE_MOD
	CJNE A,#0,$+5
	SETB MOD0_L
	CJNE A,#1,$+5
	SETB MOD1_L
	CJNE A,#2,$+5
	SETB MOD2_L


	MOV C,RYA
	CPL C
	MOV RYA_L,C
	MOV C,RYB
	CPL C
	MOV RYB_L,C

	MOV A,LEDB0
	ANL A,#10000001B
	MOV LEDB0,A
	MOV A,PULSE_MOD
	JNZ DISPLED1
	MOV A,PULSE_CNT
	CALL PCNTLED_TBL
	ORL A,LEDB0
	MOV LEDB0,A
DISPLED1:
	MOV DPTR,#OUTCS0_ADDR
	MOV A,LEDB0
	MOVX @DPTR,A
	MOV DPTR,#OUTCS1_ADDR
	MOV A,LEDB1
	MOVX @DPTR,A
	RET





SPRG_RL:
        DEC SH_CNT
        MOV A,SH_CNT
        CLR C
	SUBB A,#1
        JNC $+7
        MOV SH_CNT,SPRG_CNT
	DEC SH_CNT
	CALL DISP_PRGV
        JMP MAIN_LOOPB

SPRG_RR:
	INC SH_CNT
        MOV A,SH_CNT
        CLR C
	SUBB A,SPRG_CNT
	JC $+5
	MOV SH_CNT,#1
        CALL DISP_PRGV
        JMP MAIN_LOOPB

SPRG_ADD:
        MOV R1,#0C0H
        MOV A,SH_CNT
	DEC A
        ADD A,R1
        MOV R1,A
	MOV B,#6
	JNB ACC.0,$+6
        MOV B,#100
        INC @R1
        MOV A,@R1
	CLR C
        SUBB A,B
        JC $+4
	MOV @R1,#0
	CALL DISP_PRGV
	JMP MAIN_LOOPB

SPRG_DEC:
	MOV R1,#0C0H
        MOV A,SH_CNT
        DEC A
        ADD A,R1
	MOV R1,A
        MOV B,#6
        JNB ACC.0,$+6
	MOV B,#100
	DEC @R1
        MOV A,@R1
        CLR C
        SUBB A,B
	JC $+5
        MOV @R1,B
        DEC @R1
	CALL DISP_PRGV
	JMP MAIN_LOOPB







PON_PRG:
	SETB PULSEON_F
	CALL DISP_PULSEA
	MOV A,VOLT_L
	CALL SET_PUSV
	CALL COMM
	MOV DPTR,#PUSCPU_ADDR         ;;
	MOV A,#49H                            ;;
	MOVX @DPTR,A                  ;;
	JMP MAIN_LOOPB
POFF_PRG:
	CLR PULSEON_F
	CALL DISP_PULSEA
	MOV DPTR,#PUSCPU_ADDR         ;;
	MOV A,#0
	MOVX @DPTR,A                          ;;
	MOV A,#0
	CALL SET_PUSV
	JMP MAIN_LOOPB

SOL_PRG:
	MOV PULSE_MOD,#0
	CALL GET_SOL
	CALL DISP_PULSEA
	CALL DISP_PULSEB
	CALL DISP_PULSEC1
	CALL DISP_PULSEC2
	CALL DISP_PULSEC3
	CALL DISP_PULSEC4
	CALL DISP_DUTY
	JMP MAIN_LOOPB

TUN_PRG:
	MOV PULSE_MOD,#1
	CALL GET_TUN
	CALL DISP_PULSEA
	CALL DISP_PULSEB
	CALL DISP_PULSEC1
	CALL DISP_PULSEC2
	CALL DISP_PULSEC3
	CALL DISP_PULSEC4

	CALL DISP_DUTY
	JMP MAIN_LOOPB


GET_SOL:
        MOV EEADR0,#<SOL_W1_EADR
        MOV EEADR1,#>SOL_W1_EADR
        MOV A,PULSE_CNT
        MOV B,#6
	MUL AB
	ADD A,EEADR0
	MOV EEADR0,A
        MOV A,EEADR1
        ADDC A,B
	MOV EEADR1,A
        CALL RBT64
        MOV WIDTH_L,A
        CALL RBT64
	MOV WIDTH_H,A
        CALL RBT64
        MOV CYCLE_L,A
	CALL RBT64
	MOV CYCLE_H,A
        CALL RBT64
        MOV VOLT_L,A
        CALL RBT64
        MOV VOLT_H,A
        RET

GET_TUN:
	MOV EEADR0,#<TUN_W_EADR
	MOV EEADR1,#>TUN_W_EADR
        CALL RBT64
        MOV WIDTH_L,A
	CALL RBT64
        MOV WIDTH_H,A
        CALL RBT64
        MOV CYCLE_L,A
        CALL RBT64
        MOV CYCLE_H,A
        CALL RBT64
	MOV VOLT_L,A
	CALL RBT64
        MOV VOLT_H,A
        RET



SPRG_PRG:
	MOV A,PULSE_MOD
	XRL A,#2
	JZ $+5
        LJMP MAIN_LOOPB
        MOV A,SH_CNT
	JZ SPRG_PRG1
        CALL SAVE_PRGV
        MOV SH_CNT,#0
        CALL DISP_PRGV
        JMP MAIN_LOOPB
SPRG_PRG1:
        MOV SH_CNT,#1
	CALL DISP_PRGV
	JMP MAIN_LOOPB


PRG_PRG:
        MOV PULSE_MOD,#2
        MOV SH_CNT,#0
        CALL DISP_PULSEA
	CALL LOAD_PRGV
	CALL DISP_PRGV
	JMP MAIN_LOOPB




S01_PRG:
        MOV PULSE_CNT,#0
        SETB WSOL_F
        CALL GET_SOL
        CALL DISP_PULSEA
	CALL DISP_PULSEC1
	CALL DISP_PULSEC2
        CALL DISP_PULSEC3
        CALL DISP_PULSEC4
        CALL DISP_DUTY
        JMP MAIN_LOOPB
S02_PRG:
        MOV PULSE_CNT,#1
	SETB WSOL_F
	CALL GET_SOL
	CALL DISP_PULSEA
        CALL DISP_PULSEC1
	CALL DISP_PULSEC2
	CALL DISP_PULSEC3
        CALL DISP_PULSEC4
        CALL DISP_DUTY
        JMP MAIN_LOOPB
S03_PRG:
        MOV PULSE_CNT,#2
        SETB WSOL_F
	CALL GET_SOL
	CALL DISP_PULSEA
        CALL DISP_PULSEC1
	CALL DISP_PULSEC2
        CALL DISP_PULSEC3
        CALL DISP_PULSEC4
        CALL DISP_DUTY
        JMP MAIN_LOOPB
S04_PRG:
	MOV PULSE_CNT,#3
	SETB WSOL_F
        CALL GET_SOL
        CALL DISP_PULSEA
	CALL DISP_PULSEC1
	CALL DISP_PULSEC2
        CALL DISP_PULSEC3
        CALL DISP_PULSEC4
        CALL DISP_DUTY
        JMP MAIN_LOOPB
S05_PRG:
	MOV PULSE_CNT,#4
	SETB WSOL_F
        CALL GET_SOL
        CALL DISP_PULSEA
        CALL DISP_PULSEC1
	CALL DISP_PULSEC2
        CALL DISP_PULSEC3
        CALL DISP_PULSEC4
	CALL DISP_DUTY
	JMP MAIN_LOOPB
S06_PRG:
        MOV PULSE_CNT,#5
        SETB WSOL_F
	CALL GET_SOL
        CALL DISP_PULSEA
        CALL DISP_PULSEC1
	CALL DISP_PULSEC2
        CALL DISP_PULSEC3
        CALL DISP_PULSEC4
        CALL DISP_DUTY
	JMP MAIN_LOOPB

WUP_PRG:
        MOV A,PULSE_MOD
        XRL A,#1
        JZ $+5
        LJMP MAIN_LOOPB
        SETB SETWCV_F
	MOV EEADR0,#<TUN_WDNLIM_EADR
	MOV EEADR1,#>TUN_WDNLIM_EADR
	CALL RBT64
        MOV R2,A
        CALL RBT64
	MOV R3,A
        MOV EEADR0,#<TUN_WUPLIM_EADR
        MOV EEADR1,#>TUN_WUPLIM_EADR
        CALL RBT64
        MOV R4,A
        CALL RBT64
        MOV R5,A
	INC WIDTH_L
	MOV A,WIDTH_L
        JNZ $+4
        INC WIDTH_H


        MOV A,WIDTH_L
        CLR C
	SUBB A,R4
	MOV A,WIDTH_H
	SUBB A,R5
        JC WUP_PRG0
        MOV WIDTH_L,R4
	MOV WIDTH_H,R5
WUP_PRG0:
;       MOV EEADR0,#<TUN_W_EADR
;       MOV EEADR1,#>TUN_W_EADR
;       MOV A,R4
;       CALL WBT64
;       MOV A,R5
;       CALL WBT64
	CALL DISP_PULSEC1
        CALL DISP_PULSEC4
        CALL DISP_DUTY
        JMP MAIN_LOOPB
WUP_PRG1:
        MOV WIDTH_L,R4
        MOV WIDTH_H,R5
	CALL DISP_PULSEC1
	CALL DISP_PULSEC4
	CALL DISP_DUTY
        JMP MAIN_LOOPB
WDN_PRG:
	MOV A,PULSE_MOD
        XRL A,#1
        JZ $+5
        LJMP MAIN_LOOPB
        SETB SETWCV_F
        MOV EEADR0,#<TUN_WDNLIM_EADR
        MOV EEADR1,#>TUN_WDNLIM_EADR
	CALL RBT64
	MOV R2,A
        CALL RBT64
        MOV R3,A
        MOV EEADR0,#<TUN_WUPLIM_EADR
        MOV EEADR1,#>TUN_WUPLIM_EADR
        CALL RBT64
        MOV R4,A
	CALL RBT64
	MOV R5,A

        MOV A,R2
        CLR C
	SUBB A,WIDTH_L
        MOV A,R3
        SUBB A,WIDTH_H
        JNC WDN_PRG1
        MOV A,WIDTH_L
        CLR C
        SUBB A,#1
	MOV WIDTH_L,A
	MOV A,WIDTH_H
        SUBB A,#0
        MOV WIDTH_H,A
        CALL DISP_PULSEC1
        CALL DISP_PULSEC4
        CALL DISP_DUTY
        JMP MAIN_LOOPB
WDN_PRG1:
	MOV WIDTH_L,R2
	MOV WIDTH_H,R3
        CALL DISP_PULSEC1
        CALL DISP_PULSEC4
	CALL DISP_DUTY
        JMP MAIN_LOOPB

CUP_PRG:
        MOV A,PULSE_MOD
        XRL A,#1
        JZ $+5
	LJMP MAIN_LOOPB
	SETB SETWCV_F
        MOV EEADR0,#<TUN_CUPLIM_EADR
        MOV EEADR1,#>TUN_CUPLIM_EADR
        CALL RBT64
        MOV R4,A
        CALL RBT64
        MOV R5,A
	MOV A,#10
	JB PUSH2_F,$+5
	MOV A,#1
        ADD A,CYCLE_L
        MOV CYCLE_L,A
	MOV A,CYCLE_H
        ADDC A,#0
        MOV CYCLE_H,A
        ;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,CYCLE_L
        CLR C
        SUBB A,R4
	MOV A,CYCLE_H
	SUBB A,R5
        JNC CUP_PRG1
	CALL DISP_PULSEC2
        CALL DISP_PULSEC4
        CALL DISP_DUTY
        JMP MAIN_LOOPB
CUP_PRG1:
	MOV CYCLE_L,R4
	MOV CYCLE_H,R5
	CALL DISP_PULSEC2
        CALL DISP_PULSEC4
        CALL DISP_DUTY
	JMP MAIN_LOOPB
CDN_PRG:
        MOV A,PULSE_MOD
        XRL A,#1
        JZ $+5
        LJMP MAIN_LOOPB
        SETB SETWCV_F
	MOV EEADR0,#<TUN_CDNLIM_EADR
	MOV EEADR1,#>TUN_CDNLIM_EADR
        CALL RBT64
        MOV R2,A
	CALL RBT64
        MOV R3,A
        MOV A,CYCLE_L
        CLR C
	JB PUSH2_F,$+5
	SUBB A,#1
	JNB PUSH2_F,$+5
        SUBB A,#10
        MOV CYCLE_L,A
	MOV A,CYCLE_H
        SUBB A,#0
        MOV CYCLE_H,A

        MOV A,CYCLE_L
        CLR C
        SUBB A,R2
	MOV A,CYCLE_H
	SUBB A,R3
        JC CDN_PRG1
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL DISP_PULSEC2
        CALL DISP_PULSEC4
        CALL DISP_DUTY
        JMP MAIN_LOOPB
CDN_PRG1:
	MOV CYCLE_L,R2
	MOV CYCLE_H,R3
	CALL DISP_PULSEC2
        CALL DISP_PULSEC4
	CALL DISP_DUTY
        JMP MAIN_LOOPB

VUP_PRG:
        MOV A,PULSE_MOD
        XRL A,#1
        JZ $+5
	LJMP MAIN_LOOPB
	SETB SETWCV_F
        MOV EEADR0,#<TUN_VDNLIM_EADR
        MOV EEADR1,#>TUN_VDNLIM_EADR
	CALL RBT64
        MOV R2,A
        CALL RBT64
        MOV R3,A
	MOV EEADR0,#<TUN_VUPLIM_EADR
	MOV EEADR1,#>TUN_VUPLIM_EADR
	CALL RBT64
        MOV R4,A
        CALL RBT64
	MOV R5,A


        MOV A,VOLT_L
        CLR C
        SUBB A,R4
        MOV A,VOLT_H
	SUBB A,R5
	JNC VUP_PRG1
        INC VOLT_L
        MOV A,VOLT_L
	JNZ $+4
        INC VOLT_H
        CALL DISP_PULSEC3
        JMP MAIN_LOOPB
VUP_PRG1:
	MOV VOLT_L,R4
	MOV VOLT_H,R5
        CALL DISP_PULSEC3
        JMP MAIN_LOOPB
VDN_PRG:
        MOV A,PULSE_MOD
        XRL A,#1
        JZ $+5
        LJMP MAIN_LOOPB
        SETB SETWCV_F
        MOV EEADR0,#<TUN_VDNLIM_EADR
	MOV EEADR1,#>TUN_VDNLIM_EADR
	CALL RBT64
        MOV R2,A
        CALL RBT64
	MOV R3,A
        MOV EEADR0,#<TUN_VUPLIM_EADR
        MOV EEADR1,#>TUN_VUPLIM_EADR
        CALL RBT64
	MOV R4,A
	CALL RBT64
	MOV R5,A

        MOV A,R2
	CLR C
        SUBB A,VOLT_L
        MOV A,R3
        SUBB A,VOLT_H
        JNC VDN_PRG1
        MOV A,VOLT_L
        CLR C
	SUBB A,#1
	MOV VOLT_L,A
        MOV A,VOLT_H
        SUBB A,#0
	MOV VOLT_H,A
        CALL DISP_PULSEC3
        JMP MAIN_LOOPB
VDN_PRG1:
	MOV VOLT_L,R2
	MOV VOLT_H,R3
        CALL DISP_PULSEC3
        JMP MAIN_LOOPB



INPUTADA:
        MOV DPTR,#DFFEH
        CLR ADRC
        MOVX @DPTR,A
        PUSH 7
	MOV R7,#20
	DJNZ R7,$
        POP 7

	SETB ADRC
        MOVX A,@DPTR
        SWAP A
        PUSH A
	ANL A,#0FH
	MOV R3,A
        POP A
        ANL A,#11110000B
        MOV R2,A

	MOV DPTR,#DFFFH
	MOVX A,@DPTR
	SWAP A
	ANL A,#00001111B
	ORL A,R2
	MOV R2,A
	RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADFILT:                         ;;
	INC AD_CNT              ;;
	MOV A,AD_CNT            ;;
	CLR C                   ;;
	SUBB A,#6               ;;
	JC $+5                  ;;
	MOV AD_CNT,#0           ;;
ADFILT_S:                       ;;
	MOV A,AD_CNT            ;;
	SWAP A                  ;;
	MOV R0,A                ;;
	MOV A,P1                ;;
	ANL A,#8FH              ;;
	ORL A,R0                ;;
	MOV P1,A                ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL INPUTADA           ;;
	CALL INPUTADA           ;;
	MOV ADBUF0,R2           ;;
	MOV ADBUF1,R3           ;;
	CALL INPUTADA           ;;
	MOV ADBUF2,R2           ;;
	MOV ADBUF3,R3           ;;
	CALL INPUTADA           ;;
	MOV ADBUF4,R2           ;;
	MOV ADBUF5,R3           ;;
	CALL INPUTADA           ;;
	MOV ADBUF6,R2           ;;
	MOV ADBUF7,R3           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADFILT00:                       ;;
	CLR C
	MOV A,ADBUF2
	SUBB A,ADBUF0
	MOV A,ADBUF3
	SUBB A,ADBUF1
        JNC ADFILT1
	MOV A,ADBUF0
	XCH A,ADBUF2
        XCH A,ADBUF0
        MOV A,ADBUF1
	XCH A,ADBUF3
        XCH A,ADBUF1
ADFILT1:
        CLR C
	MOV A,ADBUF4
	SUBB A,ADBUF2
        MOV A,ADBUF5
        SUBB A,ADBUF3
        JNC ADFILT2
	MOV A,ADBUF2
        XCH A,ADBUF4
        XCH A,ADBUF2
        MOV A,ADBUF3
        XCH A,ADBUF5
        XCH A,ADBUF3
ADFILT2:
	CLR C
	MOV A,ADBUF6
        SUBB A,ADBUF4
        MOV A,ADBUF7
	SUBB A,ADBUF5
        JNC ADFILT3
        MOV A,ADBUF4
        XCH A,ADBUF6
	XCH A,ADBUF4
	MOV A,ADBUF5
        XCH A,ADBUF7
        XCH A,ADBUF5
ADFILT3:
	CLR C
        MOV A,ADBUF4
        SUBB A,ADBUF2
        MOV A,ADBUF5
        SUBB A,ADBUF3
        JNC ADFILT4
        MOV A,ADBUF2
	XCH A,ADBUF4
	XCH A,ADBUF2
        MOV A,ADBUF3
        XCH A,ADBUF5
	XCH A,ADBUF3
ADFILT4:
        CLR C
        MOV A,ADBUF2
	SUBB A,ADBUF0
	MOV A,ADBUF3
        SUBB A,ADBUF1
        JNC ADFILT5
	MOV A,ADBUF0
	XCH A,ADBUF2
        XCH A,ADBUF0
        MOV A,ADBUF1
        XCH A,ADBUF3
        XCH A,ADBUF1
ADFILT5:
        MOV A,ADBUF2
	ADD A,ADBUF4
	MOV R2,A
        MOV A,ADBUF3
        ADDC A,ADBUF5
	MOV R3,A
        CLR C
        MOV A,R3
        RRC A
	MOV R3,A
	MOV A,R2
        RRC A
        MOV R2,A
	MOV A,AD_CNT
	CLR C
	RLC A
	ADD A,#AD1VALU0
	MOV R0,A
	MOV A,R2
	MOV @R0,A
	INC R0
	MOV A,R3
	MOV @R0,A
	RET








METER1_STR:
	DB 18,19,15,9,10,00H
METER1_STRE:
	DB "    kW",00H

METER2_STR:
	DB 20,21,9,10,00H
METER2_STRE:
	DB "   kW",00H

METER3_STR:
	DB 16,4,17,9,13,00H
METER3_STRE:
	DB "     W",00H
METER4_STR:
	DB 11,12,9,13,00H
METER4_STRE:
	DB "   mW",00H

METER5_STRA
	DB " TWTA ",00H
METER5_STRB:
	DB 9,13,00H
METER5_STRE:
	DB "    mW",00H

METER6_STR:
	DB 14,15,9,13,00H
METER6_STRE:
	DB "   mW",00H

VSWR_STR:
	DB "VSWR : ",00H

DISP_METERS:
	MOV LCDX,#0
	MOV LCDY,#0
	MOV DPTR,#METER1_STR
	CALL LCHSTR
	MOV DPTR,#METER1_STRE
	CALL ENSTR

	MOV LCDX,#17
	MOV LCDY,#0
	MOV DPTR,#METER2_STR
	CALL LCHSTR
	MOV DPTR,#METER2_STRE
	CALL ENSTR

	MOV LCDX,#0
	MOV LCDY,#16
	MOV DPTR,#METER3_STR
	CALL LCHSTR
	MOV DPTR,#METER3_STRE
	CALL ENSTR

	MOV LCDX,#17
	MOV LCDY,#16
	MOV DPTR,#METER4_STR
	CALL LCHSTR
	MOV DPTR,#METER4_STRE
	CALL ENSTR


	MOV LCDX,#0
	MOV LCDY,#32
	MOV DPTR,#METER5_STRA
	CALL ENSTR
	MOV DPTR,#METER5_STRB
	CALL LCHSTR
	MOV DPTR,#METER5_STRE
	CALL ENSTR

	MOV LCDX,#17
	MOV LCDY,#32
	MOV DPTR,#METER6_STR
	CALL LCHSTR
	MOV DPTR,#METER6_STRE
	CALL ENSTR

	MOV LCDX,#10
	MOV LCDY,#48
	MOV DPTR,#VSWR_STR
	CALL ENSTR

	RET

NOPPW:
	NOP
	RET



DISP_METERV:
	MOV A,AD_CNT
	CJNE A,#0,$+6
	LJMP DISP_ADCH0
	CJNE A,#1,$+6
	LJMP DISP_ADCH1
	CJNE A,#2,$+6
	LJMP DISP_ADCH2
	CJNE A,#3,$+6
	LJMP DISP_ADCH3
	CJNE A,#4,$+6
	LJMP DISP_ADCH4
	CJNE A,#5,$+6
	LJMP DISP_ADCH5
	RET
DISP_ADCH0:
	MOV LCDX,#10
	MOV LCDY,#0
	JMP DISP_ADCH
DISP_ADCH1:
	MOV LCDX,#25
	MOV LCDY,#0
	JMP DISP_ADCH
DISP_ADCH2:
	MOV LCDX,#10
	MOV LCDY,#16
	JMP DISP_ADCH
DISP_ADCH3:
	MOV LCDX,#25
	MOV LCDY,#16
	JMP DISP_ADCH
DISP_ADCH4:
	MOV LCDX,#10
	MOV LCDY,#32
	JMP DISP_ADCH
DISP_ADCH5:
	MOV LCDX,#25
	MOV LCDY,#32
	JMP DISP_ADCH



DISP_ADCH:
	MOV EEADR0,#<AD1ZERO_EADR
	MOV EEADR1,#>AD1ZERO_EADR
	MOV A,AD_CNT
	MOV B,#4
	MUL AB
	ADD A,EEADR0
	MOV EEADR0,A
	MOV A,B
	ADDC A,EEADR1
	MOV EEADR1,A
	CALL RBT64
	MOV R2,A
	CALL RBT64
	MOV R3,A


	MOV A,AD_CNT
	RL A
	ADD A,#AD1VALU0
	MOV R1,A
	MOV A,@R1
	MOV R0,A
	INC R1
	MOV A,@R1
	MOV R1,A

	MOV A,R0
	CLR C
	SUBB A,R2
	MOV R2,A
	MOV A,R1
	SUBB A,R3
	MOV R3,A
	JNC DISP_ADCH1A
	MOV R2,#0
	MOV R3,#0
DISP_ADCH1A:
	PUSH 2
	PUSH 3
	CALL RBT64
	MOV R2,A
	CALL RBT64
	MOV R3,A
	POP 1
	POP 0
	CALL M2D_2D
	MOV R4,#<1024
	MOV R5,#>1024
	CALL D4D_2D
	MOV A,AD_CNT
	CJNE A,#0,DISP_ADX0
			    ;<<<<<<<<<<
	MOV A,R1
	JNZ SETRADI

	MOV A,R0
	CLR C
	SUBB A,RADI
	JNC SETRADI
CLRRADI:
	CLR RADI_OUT
	JMP NNNN
SETRADI:
	SETB RADI_OUT
NNNN:
	MOV A,R0
	CLR C
	SUBB A,#<999
	MOV A,R1
	SUBB A,#>999
	JC DISP_ADX1
	MOV R0,#<999
	MOV R1,#>999
	JMP DISP_ADX1
DISP_ADX0:
	MOV A,R0
	CLR C
	SUBB A,#<99
	MOV A,R1
	SUBB A,#>99
	JC DISP_ADX1
	MOV R0,#<99
	MOV R1,#>99

DISP_ADX1:
	MOV A,AD_CNT
	CJNE A,#0,DISP_ADX2

	MOV VSWR0,R0
	MOV VSWR1,R1
DISP_ADX2:
	MOV A,AD_CNT
	XRL A,#1
	JZ $+5
	LJMP DISP_ADX3

	PUSH 0
	PUSH 1
;======================================
	MOV VSWR2,R0
	MOV VSWR3,R1

TEST_VSWR:
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,VSWR2
	ADD A,VSWR0
	MOV R0,A
	MOV A,VSWR3
	ADDC A,VSWR1
	MOV R1,A
	MOV R2,#100
	CALL M2D_1D
	MOV MBUF0,R0
	MOV MBUF1,R1
	MOV MBUF2,R2

	MOV A,VSWR2
	MOV B,#100
	MUL AB
	MOV R0,A
	MOV R1,B
	MOV A,VSWR0
	MOV B,#100
	MUL AB
	MOV R2,A
	MOV R3,B
	CALL M2D_2D
	CALL KK2P
	CLR C
	MOV A,R0
	RLC A
	MOV R0,A
	MOV A,R1
	RLC A
	MOV R1,A
	MOV A,R2
	RLC A
	MOV R2,A
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,R0
	ADD A,MBUF0
	MOV R0,A
	MOV A,R1
	ADDC A,MBUF1
	MOV R1,A
	MOV A,R2
	ADDC A,MBUF2
	MOV R2,A
	MOV R3,#0
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,VSWR0
	CLR C
	SUBB A,VSWR2
	MOV R4,A
	MOV R5,#0
	CALL D4D_2D

;;	JMP VSWR_END    ;<=========

	JMP VSWR_DISP1
;=============================================
	MOV A,VSWR0
	CLR C
	SUBB A,R0
	MOV R4,A
	MOV A,VSWR1
	SUBB A,R1
	MOV R5,A

	MOV A,R0
	ADD A,VSWR0
	MOV R0,A
	MOV A,R1
	ADDC A,VSWR1
	MOV R1,A

	MOV R2,#100
	CALL M2D_1D
	MOV R3,#0
	CALL D4D_2D
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
VSWR_DISP1:
	MOV A,R1
	JZ VSWR_DISP2
	SETB VSWR_OUT
	JMP VSWR_DISP3
VSWR_DISP2:
	MOV A,R0		  ;VSWR++
	CLR C
	SUBB A,VSWRSH
	JC $+4
	SETB VSWR_OUT
	JNC $+4
	CLR VSWR_OUT
VSWR_DISP3:
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,VSWR0
	CLR C
	SUBB A,#5
	JNC VSWR_DISP4
	MOV R0,#0
	MOV R1,#0
VSWR_DISP4:
	CALL L2D_4B

	MOV LCDX,#16
	MOV LCDY,#48


	MOV A,R2
	CALL ENNUM
	MOV A,#'.'
	CALL ENCHR
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM

	MOV LCDX,#25
	MOV LCDY,#0
	POP 1
	POP 0
DISP_ADX3:
	CALL L2D_4B
	MOV A,AD_CNT
	CJNE A,#0,DISP_ADCH1B
	MOV A,R2
	CALL ENNUM
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM
	RET
DISP_ADCH1B:
	CJNE A,#2,DISP_ADCH1C
	MOV A,R1
	CALL ENNUM
	MOV A,#'.'
	CALL ENCHR
	MOV A,R0
	CALL ENNUM
	RET
DISP_ADCH1C:
	CJNE A,#4,DISP_ADCH1D
	MOV A,#' '
	CALL ENCHR
DISP_ADCH1D:
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM
	RET


	;;;;;;;;;;;;;;;;;
	MOV R0,AD2VALU0
	MOV R1,AD2VALU1
	CALL L2D_4B
	MOV LCDX,#24
	MOV LCDY,#4
	MOV A,R3
	CALL ENNUM
	MOV A,R2
	CALL ENNUM
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM
	RET

	MOV R0,AD3VALU0
	MOV R1,AD3VALU1
	CALL L2D_4B
	MOV LCDX,#9
	MOV LCDY,#24
	MOV A,R3
	CALL ENNUM
	MOV A,R2
	CALL ENNUM
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM
	RET

	MOV R0,AD4VALU0
	MOV R1,AD4VALU1
	CALL L2D_4B
	MOV LCDX,#24
	MOV LCDY,#24
	MOV A,R3
	CALL ENNUM
	MOV A,R2
	CALL ENNUM
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM
	RET

	MOV R0,AD5VALU0
	MOV R1,AD5VALU1
	CALL L2D_4B
	MOV LCDX,#9
	MOV LCDY,#44
	MOV A,R3
	CALL ENNUM
	MOV A,R2
	CALL ENNUM
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM
	RET

	MOV R0,AD6VALU0
	MOV R1,AD6VALU1
	CALL L2D_4B
	MOV LCDX,#24
	MOV LCDY,#44
	MOV A,R3
	CALL ENNUM
	MOV A,R2
	CALL ENNUM
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM

	RET







DISP_PULSEC1:
	MOV LCDX,#5
	MOV LCDY,#16
	MOV R0,WIDTH_L
	MOV R1,WIDTH_H
	CALL L2D_5B
	CALL DISP5BP1
	RET
DISP_PULSEC2:
	MOV LCDX,#20
	MOV LCDY,#16
	MOV R0,CYCLE_L
	MOV R1,CYCLE_H
	MOV A,WIDTH_L
	ADD A,R0
	MOV R0,A
	MOV A,WIDTH_H
	ADDC A,R1
	MOV R1,A
	CALL L2D_5B
	CALL DISP5BP1
	RET
DISP_PULSEC3:
	MOV LCDX,#5
	MOV LCDY,#32
	MOV R0,VOLT_L
	MOV R1,VOLT_H
	CALL L2D_5B
	CALL DISP5BP1
	RET
DISP_PULSEC4:
	MOV R0,#80H
	MOV R1,#96H
	MOV R2,#98H
	MOV R3,#00H
	MOV A,WIDTH_L
	ADD A,CYCLE_L
	MOV R4,A
	MOV A,WIDTH_H
	ADDC A,CYCLE_H
	MOV R5,A
	CALL D4D_2D
	MOV LCDX,#20
	MOV LCDY,#32
	CALL L3D_6B
	CALL DISPST6B
	RET

DISP_PULSEB:
	MOV LCDX,#0
	MOV LCDY,#16
;	MOV A,#'H'
;	CALL ENCHR
	MOV DPTR,#WIDTH_STR
	CALL CHSTR
	MOV DPTR,#PULSEB1_STR
	CALL ENSTR

	MOV LCDX,#15
	MOV LCDY,#16
;	MOV A,#'L'
;	CALL ENCHR
;	MOV DPTR,#WIDTH_STR
;	CALL CHSTR
	MOV DPTR,#CYCLE_STR
	CALL CHSTR
	MOV DPTR,#PULSEB2_STR
	CALL ENSTR


	MOV LCDX,#0
	MOV LCDY,#32
	MOV DPTR,#VOLT_STR
	CALL CHSTR
	MOV DPTR,#PULSEB3_STR
	CALL ENSTR

	MOV LCDX,#15
	MOV LCDY,#32
	MOV DPTR,#FREQ_STR
	CALL CHSTR
	MOV DPTR,#PULSEB4_STR
	CALL ENSTR

	MOV LCDX,#0
	MOV LCDY,#48
	MOV A,#10
	CALL DARKTOX
	MOV DPTR,#DUTY_STR
	CALL ENSTR


	RET

DISP_PULSEA:
	CLR OPPO_F
	MOV A,PULSE_MOD
	CJNE A,#0,DISP_PULSEA1
	MOV LCDX,#0
	MOV LCDY,#0
	MOV A,#' '
	CALL ENCHR
	MOV DPTR,#SOLID_STR
	CALL LCHSTR
	MOV A,#' '
	CALL ENCHR
	MOV A,PULSE_CNT
	INC A
	CALL ENNUM
	JMP DISP_PULSEA3
DISP_PULSEA1:
	MOV A,PULSE_MOD
	CJNE A,#1,DISP_PULSEA2
	MOV LCDX,#0
	MOV LCDY,#0
	MOV A,#' '
	CALL ENCHR
	MOV DPTR,#TUNER_STR
	CALL LCHSTR
	MOV A,#' '
	CALL ENCHR
	MOV A,#' '
	CALL ENCHR
	JMP DISP_PULSEA3
DISP_PULSEA2:
	MOV LCDX,#0
	MOV LCDY,#0
	MOV A,#' '
	CALL ENCHR
	MOV DPTR,#PROG_STR
	CALL LCHSTR
DISP_PULSEA3:
	CLR OPPO_F
	MOV LCDX,#16
	MOV LCDY,#0
	MOV DPTR,#MSOUT_STR
	CALL LCHSTR




	CLR OPPO_F
	MOV LCDX,#24
	MOV LCDY,#0
	SETB OPPO_F
	JB PULSEON_F,$+5
	CLR OPPO_F
	MOV A,#' '
	CALL ENCHR
	MOV DPTR,#ON_STR
	JB PULSEON_F,$+6
	MOV DPTR,#OFF_STR
	CALL ENSTR
	MOV A,#' '
	CALL ENCHR
	CLR OPPO_F
	CALL DARK_END
	RET





KK2P:
	MOV KK0,R0
	MOV KK1,R1
	MOV KK2,R2
	MOV KK3,R3
	MOV KK4,#0
	MOV KK5,#0
	MOV KK6,#255
	MOV KK7,#255
	MOV A,#16
	MOV R7,A
KK2P1:
	MOV A,KK4
	ADD A,KK6
	MOV R0,A
	MOV A,KK5
	ADDC A,KK7
	RRC A
	MOV R1,A
	MOV A,R0
	RRC A
	MOV R0,A

	MOV R2,A
	MOV KK8,A
	MOV A,R1
	MOV R3,A
	MOV KK9,A

	CALL M2D_2D
	CALL COMP_KK
	DJNZ R7,KK2P1

	MOV R0,KK8
	MOV R1,KK9
	MOV R2,#0
	MOV R3,#0

	RET




COMP_KK:
	MOV A,R0
	CLR C
	SUBB A,KK0
	MOV A,R1
	SUBB A,KK1
	MOV A,R2
	SUBB A,KK2
	MOV A,R3
	SUBB A,KK3
	JC COMP_KK1
	MOV KK6,KK8
	MOV KK7,KK9
	RET
COMP_KK1:
	MOV KK4,KK8
	MOV KK5,KK9
	RET














MSOUT_STR:
 DB 3,4,9,10,00H

NOPP2:
	NOP
	NOP
	RET
DUTY_STR:
	DB 'DUTY = ',00H

DISP_DUTY:

	MOV LCDX,#0
        MOV LCDY,#48
        MOV A,#10
	CALL DARKTOX
        MOV DPTR,#DUTY_STR
        CALL ENSTR

        MOV R0,WIDTH_L
        MOV R1,WIDTH_H
        MOV R2,#<1000
        MOV R3,#>1000
	CALL M2D_2D
        MOV A,CYCLE_L
        ADD A,WIDTH_L
        MOV R4,A
        MOV A,CYCLE_H
        ADDC A,WIDTH_H
        MOV R5,A
	CALL D4D_2D

	MOV LCDY,#48
        MOV LCDX,#17
        CALL L2D_4B
	MOV A,R2
        JZ $+5
        LCALL ENNUM
        MOV A,R1
        CALL ENNUM
        MOV A,#'.'
        CALL ENCHR
        MOV A,R0
	CALL ENNUM
        MOV A,#'%'
        CALL ENCHR
        CALL DARK_END
        RET



CHK_LIM_PRGVA:
	MOV A,R0
        CLR C
        SUBB A,#6
	JC $+4
        MOV R0,#0
        RET

CHK_LIM_PRGVB:
        MOV A,R0
        CLR C
        SUBB A,#99
	JC $+4
        MOV R0,#1
        RET

SAVE_PRGV:
        MOV EEADR0,#<PRG_00A_EADR
        MOV EEADR1,#>PRG_00A_EADR
        CLR EWP
	MOV R1,#0C0H
	MOV R7,#18
SAVE_PRGV1:
        MOV A,@R1
	INC R1
        MOV R0,A
        PUSH 1
        CALL CHK_LIM_PRGVA
        MOV A,R0
        CALL WBT64
        POP 1
        MOV A,@R1
	INC R1
        MOV R0,A
        PUSH 1
        CALL CHK_LIM_PRGVB
        MOV A,R0
        CALL WBT64
        POP 1
        DJNZ R7,SAVE_PRGV1
	RET



LOAD_PRGV:
        MOV EEADR0,#<PRG_00A_EADR
        MOV EEADR1,#>PRG_00A_EADR
        MOV R1,#0C0H
        MOV R7,#18
LOAD_PRGV1:
        PUSH 1
        CALL RBT64
	CALL CHK_LIM_PRGVA
        POP 1
        MOV A,R0
        MOV @R1,A
        INC R1

        PUSH 1
        CALL RBT64
	CALL CHK_LIM_PRGVB
	POP 1
        MOV A,R0
        MOV @R1,A
	INC R1
        DJNZ R7,LOAD_PRGV1
        RET
DISP_PRGV:
        CLR F0
        MOV SPRG_CNT,#1
        MOV R1,#0C0H
        MOV R6,#3
	MOV SH_BUF,#0
DISP_PRGV1:
        MOV LCDX,#0
        MOV A,R6
        CJNE A,#3,$+6
        MOV LCDY,#16
        CJNE A,#2,$+6
        MOV LCDY,#32
	CJNE A,#1,$+6
	MOV LCDY,#48
        MOV R7,#6
DISP_PRGV2:
	JB F0,DISP_PRGV3
        INC SH_BUF
        CALL CHK_OPPO
        MOV A,@R1
        INC R1
        INC A
        CALL ENNUM
        CLR OPPO_F

        MOV A,#'x'
        CALL ENCHR

        INC SPRG_CNT

        INC SH_BUF
        CALL CHK_OPPO
	MOV A,@R1
	INC R1
	JNZ $+4
        SETB F0
	PUSH 1
        CALL L1D_3B
        MOV A,R1
        CALL ENNUM
        MOV A,R0
        CALL ENNUM
        CLR OPPO_F
        MOV A,#' '
	CALL ENCHR
        POP 1
        INC SPRG_CNT
        DJNZ R7,DISP_PRGV2
DISP_PRGV3:
        CALL DARK_END
        DJNZ R6,DISP_PRGV1
        RET

ON_STR:
	DB 'ON',00H
OFF_STR:
	DB 'OFF',00H



PULSEB1_STR:
        DB '       us ',00H
PULSEB2_STR:
        DB '       us ',00H
PULSEB3_STR:
        DB '        V  ',00H
PULSEB4_STR:
        DB '        HZ ',00H



DISP_TITLE:

	CLR LCDAB_F
	CALL CLRSCR
        MOV LCDX,#7
	MOV LCDY,#20
        MOV DPTR,#TITLE_STR
        CALL CHSTR
        SETB LCDAB_F
        CALL CLRSCR
        MOV LCDX,#7
        MOV LCDY,#20
        MOV DPTR,#TITLE_STR
	CALL CHSTR
	MOV A,#20
	CALL DLY01X
	RET




SETA_PRG:
;	JNB PULSEON_F,$+6
;	LJMP MAIN_LOOP
	CALL CLRSCR
	MOV SH_CNT,#0
SETA0:
	CALL BEEP
	CALL DISP_SETA
SETA1:
	MOV A,#10
	CALL DLYMX
	CALL KEYBO
	JNB ESC_W,$+6
	JMP MAIN_INIT
	JB UP_W,SETA_UP
	JB DN_W,SETA_DN
	JB ENT_W,SETA_ENT
	JMP SETA1
SETA_DN:
	INC SH_CNT
	MOV A,SH_CNT
	CLR C
        SUBB A,#3
        JC $+5
	MOV SH_CNT,#0
        JMP SETA0
SETA_UP:
        DEC SH_CNT
        MOV A,SH_CNT
        CLR C
        SUBB A,#3
        JC $+5
	MOV SH_CNT,#2
        JMP SETA0
SETA_ENT:
        MOV A,SH_CNT
	MOV SH_BUF0,A
        JMP KSET_PRG
NOPP1:
        NOP
	RET



KSET_PRG:
	MOV MOD_CNT,#0
	MOV SH_CNT,#0
        CALL CLRSCR
KSET0:
        CALL GET_LIMIT
	CALL GET_VALU_EADR
	CALL RBT64
	PUSH A
	CALL RBT64
	MOV R1,A
	POP A
	MOV R0,A
	CALL CHK_LIMIT
	CALL L2D_5B
	MOV DISP0,R0
	MOV DISP1,R1
	MOV DISP2,R2
	MOV DISP3,R3
	MOV DISP4,R4
	CALL DISP_KSET
	MOV A,SH_BUF0
	XRL A,#1
	JNZ KSET1
	CALL GETADCH


KSET1:

	CALL DISP_KSET1
	JB PUSH2_F,$+6
	LCALL BEEP
KSET2:
	MOV A,#10
	CALL DLYMX
	CALL KEYBO
	JB UP_W,KSET_UP
	JB DN_W,KSET_DN
	JB RL_W,KSET_RL
	JB RR_W,KSET_RR
	JB ESC_W,KSET_ESC
	JNB ADD_W,$+6
	LJMP KSET_ADD
	JNB DEC_W,$+6
	LJMP KSET_DEC
	JNB ENT_W,$+6
	LJMP KSET_ENT
	JNB MOD_W,$+6
	LJMP KSET_MOD
	JMP KSET2

KSET_ESC:
	MOV A,SH_BUF0
	MOV SH_CNT,A
	CALL CLRSCR
	JMP SETA0

KSET_DN:
	MOV SH_CNT,#0
	MOV A,SH_BUF0
	CALL MOD_LIM
	MOV B,A
	INC MOD_CNT
	MOV A,MOD_CNT
	CLR C
	SUBB A,B
	JC $+5
	MOV MOD_CNT,#0
	JMP KSET0
KSET_UP:
	MOV SH_CNT,#0
	MOV A,SH_BUF0
	CALL MOD_LIM
	MOV B,A
	DEC MOD_CNT
	MOV A,MOD_CNT
	CLR C
	SUBB A,B
	JC $+7
	DEC B
	MOV MOD_CNT,B
	JMP KSET0
KSET_RL:
	DEC SH_CNT
	MOV A,SH_CNT
	CLR C
	SUBB A,#6
	JC $+5
	MOV SH_CNT,#5
	JMP KSET1
KSET_RR:
	INC SH_CNT
	MOV A,SH_CNT
        CLR C
        SUBB A,#6
        JC $+5
	MOV SH_CNT,#0
        JMP KSET1
KSET_ADD:
	MOV A,SH_CNT
        JNZ KSET_ADD2
KSET_ADD1:
        INC DISP0
        MOV A,DISP0
	XRL A,#10
	JZ $+5
	LJMP KSET1
	MOV DISP0,#0
	INC DISP1
	MOV A,DISP1
	XRL A,#10
	JZ $+5
	LJMP KSET1
	MOV DISP1,#0
	INC DISP2
	MOV A,DISP2
	XRL A,#10
	JZ $+5
	LJMP KSET1
	MOV DISP2,#0
	INC DISP3
	MOV A,DISP3
	XRL A,#10
	JZ $+5
	LJMP KSET1
	MOV DISP3,#0
	INC DISP4
	MOV A,DISP4
	XRL A,#10
	JZ $+5
	LJMP KSET1
	MOV DISP4,#0
	JMP KSET1
KSET_ADD2:
	MOV A,#DISP4-1
	ADD A,SH_CNT
	MOV R0,A
	INC @R0
	MOV A,@R0
	XRL A,#10
	JZ $+5
	LJMP KSET1
	MOV @R0,#0
	JMP KSET1
KSET_DEC:
	MOV A,SH_CNT
	JNZ KSET_DEC2
KSET_DEC1:
	DEC DISP0
        MOV A,DISP0
        XRL A,#255
	JZ $+5
        LJMP KSET1
        MOV DISP0,#9
        DEC DISP1
        MOV A,DISP1
	XRL A,#255
        JZ $+5
        LJMP KSET1
	MOV DISP1,#9
        DEC DISP2
	MOV A,DISP2
        XRL A,#255
        JZ $+5
        LJMP KSET1
	MOV DISP2,#9
        DEC DISP3
        MOV A,DISP3
	XRL A,#255
        JZ $+5
        LJMP KSET1
	MOV DISP3,#9
        DEC DISP4
        MOV A,DISP4
        XRL A,#255
        JZ $+5
	LJMP KSET1
        MOV DISP4,#9
        JMP KSET1
KSET_DEC2:
        MOV A,#DISP4-1
	ADD A,SH_CNT
        MOV R0,A
        DEC @R0
        MOV A,@R0
	XRL A,#255
        JZ $+5
        LJMP KSET1
	MOV @R0,#9
        JMP KSET1

KSET_ENT:
        MOV R1,#DISP4
        CALL L5B_2D
        MOV A,R2
        CLR C
	SUBB A,LIMA0
        MOV A,R3
        SUBB A,LIMA1
	JC KSET_ENT1
        MOV A,LIMB0
	CLR C
        SUBB A,R2
        MOV A,LIMB1
        SUBB A,R3
	JC KSET_ENT1
        CALL GET_VALU_EADR
        CLR EWP
	MOV A,R2
        CALL WBT64
        JNC KSET_ENT0
	MOV A,R3
        CALL WBT64
        JNC KSET_ENT0
        SETB EWP
        JMP KSET_DN
KSET_ENT0:
        SETB EWP
        MOV LCDX,#3
	MOV LCDY,#40
        MOV DPTR,#WRITE_ERR_STR
	JMP KSET_ENT2
KSET_ENT1:
	MOV LCDX,#3
	MOV LCDY,#40
	MOV DPTR,#OVER_RANGE_STR
KSET_ENT2:
	CALL ENSTR
	CALL ERRBBB
	CALL CLRSCR
	JMP KSET0



KSET_MOD:
	MOV R1,#DISP4
	CALL L5B_2D
	MOV A,R2
	CLR C
	SUBB A,LIMA0
	MOV A,R3
	SUBB A,LIMA1
	JC KSET_MOD1
	MOV A,LIMB0
	CLR C
	SUBB A,R2
	MOV A,LIMB1
	SUBB A,R3
	JC KSET_MOD1
	CALL GET_VALU_EADR
	CLR EWP
	MOV A,R2
	CALL WBT64
	JNC KSET_MOD0
	MOV A,R3
	CALL WBT64
	JNC KSET_MOD0
	SETB EWP
	JMP KSET0
KSET_MOD0:
	SETB EWP
	MOV LCDX,#3
	MOV LCDY,#40
	MOV DPTR,#WRITE_ERR_STR
	JMP KSET_MOD2
KSET_MOD1:
	MOV LCDX,#3
	MOV LCDY,#40
	MOV DPTR,#OVER_RANGE_STR
KSET_MOD2:
	CALL ENSTR
	CALL ERRBBB
	CALL CLRSCR
	JMP KSET0






ERRBBB:
	CALL BEEP
        MOV A,#3
        CALL DLY01X
        CALL BEEP
        MOV A,#3
        CALL DLY01X
	CALL BEEP
        MOV A,#10
        CALL DLY01X
        RET

WRITE_ERR_STR:
	DB 'WRITE TO EEPROM ERROR !',00H
OVER_RANGE_STR:
        DB 'VALUE OVER THE RANGE !',00H

CHK_LIMIT:
        MOV A,R0
	CLR C
        SUBB A,LIMA0
	MOV A,R1
        SUBB A,LIMA1
        JC CHK_LIMIT1
        MOV A,LIMB0
        CLR C
        SUBB A,R0
	MOV A,LIMB1
        SUBB A,R1
        JC $+3
        RET
CHK_LIMIT1:
        MOV R0,INIA0
	MOV R1,INIA1
        RET






GET_VALU_EADR:
        MOV EEADR0,#<VALU_BASE_EADR
        MOV EEADR1,#>VALU_BASE_EADR
        MOV A,EEADR1
	ADDC A,SH_BUF0
        MOV EEADR1,A
	MOV A,MOD_CNT
        CLR C
        RL A
        ADD A,EEADR0
        MOV EEADR0,A
        MOV A,EEADR1
	ADDC A,#0
        MOV EEADR1,A
        RET



GET_LIMIT:
	CALL GET_KBAS_ADR
	CALL CHKSTR_END
        CALL CHKSTR_END
        CLR A
        MOVC A,@A+DPTR
        INC DPTR
        MOV LIMA1,A
	CLR A
        MOVC A,@A+DPTR
        INC DPTR
        MOV LIMA0,A
        CLR A
        MOVC A,@A+DPTR
	INC DPTR
        MOV LIMB1,A
        CLR A
	MOVC A,@A+DPTR
        INC DPTR
        MOV LIMB0,A
	CLR A
        MOVC A,@A+DPTR
	INC DPTR
        MOV INIA1,A
        CLR A
        MOVC A,@A+DPTR
        INC DPTR
        MOV INIA0,A
	RET
















RANGE_STR:
        DB 'RANGE:',00H
INITV_STR:
	DB 'INI.V:',00H



MOD_LIM:
        INC A
	MOVC A,@A+PC
        RET
        DB 27
	DB 12
        DB 8
A1_TBL:
	DW A1_K00
        DW A1_K01
	DW A1_K02
        DW A1_K03
        DW A1_K04
        DW A1_K05
        DW A1_K06
        DW A1_K07
	DW A1_K08
        DW A1_K09
        DW A1_K10
        DW A1_K11
        DW A1_K12
        DW A1_K13
	DW A1_K14
        DW A1_K15
        DW A1_K16
	DW A1_K17
        DW A1_K18
	DW A1_K19
	DW A1_K20
        DW A1_K21
	DW A1_K22
        DW A1_K23
        DW A1_K24
        DW A1_K25
        DW A1_K26

A2_TBL:
	DW A2_K00
        DW A2_K01
        DW A2_K02
        DW A2_K03
        DW A2_K04
	DW A2_K05
        DW A2_K06
        DW A2_K07
	DW A2_K08
        DW A2_K09
	DW A2_K10
	DW A2_K11
A3_TBL:
	DW A3_K00
	DW A3_K01
	DW A3_K02
        DW A3_K03
        DW A3_K04
        DW A3_K05
	DW A3_K06
        DW A3_K07

A1_K00:
	DB 'PULSE WIDTH OF STANDARD 1',00H
	DB '[ 0.1 us ]',00H
	DW 1
	DW 5000
	DW 10
A1_K01:
	DB 'CYCLE OF STANDARD 1',00H
	DB '[ 0.1 us ]',00H
	DW 26
	DW 60000
	DW 1000
A1_K02:
	DB 'VOLT OF STANDARD 1',00H
	DB '[ 0.1 V ]',00H
	DW 10
	DW 120
	DW 50

A1_K03:
        DB 'PULSE WIDTH OF STANDARD 2',00H
        DB '[ 0.1 us ]',00H
        DW 1
	DW 5000
        DW 10
A1_K04:
	DB 'CYCLE OF STANDARD 2',00H
        DB '[ 0.1 us ]',00H
        DW 26
	DW 60000
        DW 1000
A1_K05:
        DB 'VOLT OF STANDARD 2',00H
        DB '[ 0.1 V ]',00H
        DW 10
        DW 120
        DW 50

A1_K06:
	DB 'PULSE WIDTH OF STANDARD 3',00H
        DB '[ 0.1 us ]',00H
        DW 1
        DW 5000
	DW 10
A1_K07:
        DB 'CYCLE OF STANDARD 3',00H
	DB '[ 0.1 us ]',00H
        DW 26
        DW 60000
	DW 1000
A1_K08:
	DB 'VOLT OF STANDARD 3',00H
        DB '[ 0.1 V ]',00H
        DW 10
        DW 120
        DW 50

A1_K09:
        DB 'PULSE WIDTH OF STANDARD 4',00H
	DB '[ 0.1 us ]',00H
        DW 1
        DW 5000
        DW 10
A1_K10:
        DB 'CYCLE OF STANDARD 4',00H
        DB '[ 0.1 us ]',00H
	DW 26
        DW 60000
        DW 1000
A1_K11:
        DB 'VOLT OF STANDARD 4',00H
	DB '[ 0.1 V ]',00H
        DW 10
        DW 120
        DW 50


A1_K12:
        DB 'PULSE WIDTH OF STANDARD 5',00H
	DB '[ 0.1 us ]',00H
        DW 1
        DW 5000
        DW 10
A1_K13:
        DB 'CYCLE OF STANDARD 5',00H
        DB '[ 0.1 us ]',00H
	DW 26
        DW 60000
        DW 1000
A1_K14:
        DB 'VOLT OF STANDARD 5',00H
	DB '[ 0.1  V ]',00H
        DW 10
        DW 120
        DW 50

A1_K15:
	DB 'PULSE WIDTH OF STANDARD 6',00H
        DB '[ 0.1 us ]',00H
	DW 1
        DW 5000
        DW 10
A1_K16:
	DB 'CYCLE OF STANDARD 6',00H
        DB '[ 0.1 us ]',00H
        DW 26
	DW 60000
        DW 1000
A1_K17:
	DB 'VOLT OF STANDARD 6',00H
        DB '[ 0.1 V ]',00H
	DW 10
	DW 120
	DW 50

A1_K18:
        DB 'DOWN LIMIT OF PULSE WIDTH  ',00H
	DB '[ 0.1 us ]',00H
        DW 1
	DW 100
        DW 10

A1_K19:
	DB 'UP LIMIT OF PULSE WIDTH',00H
        DB '[ 0.1 us ]',00H
        DW 1
	DW 5000
        DW 1000

A1_K20:
        DB 'DOWN LIMIT OF PULSE CYCLE  ',00H
	DB '[ 0.1 us ]',00H
	DW 1
	DW 10000
        DW 100

A1_K21:
	DB 'UP LIMIT OF PULSE CYCLE',00H
        DB '[ 0.1 us ]',00H
	DW 100
        DW 60000
        DW 1000

A1_K22:
        DB 'DOWN LIMIT OF PULSE VOLT  ',00H
        DB '[ 0.1  V ]',00H
	DW 1
        DW 120
        DW 10

A1_K23:
	DB 'UP LIMIT OF PULSE VOLT ',00H
	DB '[ 0.1  V ]',00H
	DW 1
        DW 120
        DW 120


A1_K24:
	DB 'PULSE WIDTH OF TUNER   ',00H
        DB '[ 0.1 us ]',00H
        DW 10
        DW 100
	DW 20

A1_K25:
	DB 'PULSE CYCLE OF TUNER      ',00H
        DB '[ 0.1 us ]',00H
        DW 100
	DW 10000
        DW 500

A1_K26:
	DB 'PULSE VOLT OF TUNER    ',00H
	DB '[ 0.1  V ]',00H
	DW 10
	DW 150
	DW 100




A2_K00:
	DB 'TX OUTPUT ZERO         ',00H
	DB '          ',00H
	DW 0
	DW 4000
	DW 2048
A2_K01:
	DB 'TX OUTPUT GAIN         ',00H
	DB '          ',00H
	DW 1
	DW 65535
	DW 100
A2_K02:
	DB 'TX REV ZERO            ',00H
	DB '          ',00H
	DW 0
	DW 4000
	DW 2048
A2_K03:
	DB 'TX REV GAIN            ',00H
	DB '          ',00H
	DW 1
	DW 65535
	DW 100
A2_K04:
	DB 'TWT I/P ZERO           ',00H
	DB '          ',00H
	DW 0
	DW 4000
	DW 2048
A2_K05:
	DB 'TWT I/P GAIN           ',00H
	DB '          ',00H
	DW 1
	DW 65535
	DW 100
A2_K06:
	DB 'SYS I/P ZERO           ',00H
	DB '          ',00H
	DW 0
	DW 4000
	DW 2048
A2_K07:
	DB 'SYS I/P GAIN           ',00H
	DB '          ',00H
	DW 1
	DW 65535
	DW 100
A2_K08:
	DB 'DRIVER I/P ZERO        ',00H
	DB '          ',00H
	DW 0
	DW 4000
	DW 2048
A2_K09:
	DB 'DRIVER I/P GAIN        ',00H
	DB '          ',00H
	DW 1
	DW 65535
	DW 100
A2_K10:
	DB 'LOCAL I/P ZERO         ',00H
	DB '          ',00H
	DW 0
	DW 4000
	DW 2048
A2_K11:
	DB 'LOCAL I/P GAIN         ',00H
	DB '          ',00H
	DW 1
	DW 65535
	DW 100





A3_K00:
	DB 'PULSE AMP OFFSET',00H
	DB '          ',00H
	DW 0
	DW 300
	DW 0
A3_K01:
	DB 'PULSE AMP GAIN',00H
	DB '          ',00H
	DW 0
	DW 250
	DW 115
A3_K02:
	DB 'RADIATION THRESH',00H
	DB '         ',00H
	DW 0
	DW 250
	DW 50
A3_K03:
	DB 'VSWR THRESH',00H
	DB '          ',00H
	DW 0
	DW 250
	DW 6
A3_K04:
	DB '3 EXPRESS5',00H
	DB '          ',00H
	DW 0
	DW 9999
        DW 1000
A3_K05:
        DB '3 EXPRESS6',00H
        DB '          ',00H
	DW 0
	DW 9999
        DW 1000
A3_K06:
        DB '3 EXPRESS7',00H
        DB '          ',00H
        DW 0
	DW 9999
        DW 1000
A3_K07:
        DB '3 EXPRESS8',00H
	DB '          ',00H
        DW 0
	DW 9999
	DW 1000
CHKSTR_END:
        CLR A
	MOVC A,@A+DPTR
        INC DPTR
        JNZ CHKSTR_END
	RET
NOPPM:
	NOP
	RET

DISP_KSET:
	CLR OPPO_F
	MOV LCDX,#1
	MOV LCDY,#4
	MOV A,MOD_CNT
	INC A
	CALL ENDECB
	MOV A,#1
	CALL DARKX
	CALL GET_KBAS_ADR
	CALL ENSTR
	CALL DARK_END
	MOV LCDX,#20
	MOV LCDY,#40
	CALL ENSTR
	CALL DARK_END

	MOV A,#4
	CALL ADDDPTR
	CLR A
	MOVC A,@A+DPTR
	MOV R7,A
	INC DPTR
	CLR A
	MOVC A,@A+DPTR
	MOV R6,A
	INC DPTR

	MOV LCDX,#0
	MOV LCDY,#20
	MOV DPTR,#RANGE_STR
	CALL ENSTR
	MOV R0,LIMA0
	MOV R1,LIMA1
	CALL L2D_5B
	CALL DISPLS5B
	MOV A,#'-'
	CALL ENCHR
	MOV R0,LIMB0
	MOV R1,LIMB1
	CALL L2D_5B
	CALL DISPLS5B
	MOV A,#17
	CALL DARKTOX
	MOV DPTR,#INITV_STR
	CALL ENSTR
	MOV A,R6
	MOV R0,A
	MOV A,R7
	MOV R1,A
	CALL L2D_5B
	CALL DISPLS5B
	CALL DARK_END

	RET



GETADCH:
	MOV LCDX,#20
	MOV LCDY,#40
	MOV EEADR0,#<AD1ZERO_EADR
	MOV EEADR1,#>AD1ZERO_EADR
	MOV A,MOD_CNT
	CLR C
	RRC A
	MOV B,#4
	MUL AB
	ADD A,EEADR0
	MOV EEADR0,A
	MOV A,B
	ADDC A,EEADR1
	MOV EEADR1,A
	CALL RBT64
	MOV R2,A
	CALL RBT64
	MOV R3,A
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	PUSH 2
	PUSH 3
	MOV A,MOD_CNT
	CLR C
	RRC A
	MOV AD_CNT,A
	CALL ADFILT_S
	MOV A,R2
	MOV R0,A
	MOV A,R3
	MOV R1,A
	POP 3
	POP 2

	CLR MM_F
	MOV A,R0
	CLR C
	SUBB A,R2
	MOV R2,A
	MOV A,R1
	SUBB A,R3
	MOV R3,A
	JNC GETADCH1
	SETB MM_F
	CLR C
	CLR A
	SUBB A,R2
	MOV R2,A
	CLR A
	SUBB A,R3
	MOV R3,A
GETADCH1:
	PUSH 2
	PUSH 3
	CALL RBT64
	MOV R2,A
	CALL RBT64
	MOV R3,A
	POP 1
	POP 0
	CALL M2D_2D
	MOV R4,#<1024
	MOV R5,#>1024
	CALL D4D_2D
	CALL L2D_5B
	MOV A,#'-'
	JB MM_F,$+5
	MOV A,#'+'
	CALL ENCHR
	MOV A,R4
	CALL ENNUM
	MOV A,R3
	CALL ENNUM
	MOV A,R2
	CALL ENNUM
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM
	RET







DISP_KSET1:
	MOV LCDX,#12
	MOV LCDY,#40

	MOV SH_BUF,#1
	CALL CHK_OPPO
	MOV A,DISP4
	CALL ENNUM

	MOV SH_BUF,#2
	CALL CHK_OPPO
	MOV A,DISP3
	CALL ENNUM

	MOV SH_BUF,#3
	CALL CHK_OPPO
	MOV A,DISP2
	CALL ENNUM

	MOV SH_BUF,#4
	CALL CHK_OPPO
	MOV A,DISP1
	CALL ENNUM

	MOV SH_BUF,#5
	CALL CHK_OPPO
	MOV A,DISP0
	CALL ENNUM

	CLR OPPO_F

	MOV A,SH_BUF0
	XRL A,#1
	JZ $+3
	RET

	MOV LCDX,#2
	MOV LCDY,#40
	MOV A,MOD_CNT
	CLR C
	RRC A
	MOV AD_CNT,A
	CALL ADFILT_S
	MOV A,R2
	MOV R0,A
	MOV A,R3
	MOV R1,A
	CALL L2D_5B

	MOV A,R4
	CALL ENNUM
	MOV A,R3
	CALL ENNUM
	MOV A,R2
	CALL ENNUM
	MOV A,R1
	CALL ENNUM
	MOV A,R0
	CALL ENNUM

	RET




GET_KBAS_ADR:
	MOV DPTR,#A1_TBL
	MOV A,SH_BUF0
	CJNE A,#1,$+6
	MOV DPTR,#A2_TBL
	CJNE A,#2,$+6
	MOV DPTR,#A3_TBL
	MOV A,MOD_CNT
	RL A
	MOVC A,@A+DPTR
	MOV R3,A
	SETB C
	MOV A,MOD_CNT
	RLC A
	MOVC A,@A+DPTR
	MOV R2,A
	MOV DPL,R2
	MOV DPH,R3
	RET

ENDECB:
        CALL L1D_3B
	MOV A,R1
	CALL ENNUM
        MOV A,R0
	CALL ENNUM
        RET

DISPLS5B:
        MOV A,R4
        JNZ DISP5B
DISPLS4B:
        MOV A,R3
        JNZ DISP4B
        MOV A,R2
        JNZ DISP3B
	MOV A,R1
	JNZ DISP2B
        JMP DISP1B
DISPST6B:
        MOV A,R5
        JNZ DISP6B
	MOV A,#' '
        CALL ENCHR
DISPST5B:
	MOV A,R4
        JNZ DISP5B
	MOV A,#' '
        CALL ENCHR
DISPST4B:
        MOV A,R3
        JNZ DISP4B
        MOV A,#' '
        CALL ENCHR
        MOV A,R2
        JNZ DISP3B
	MOV A,#' '
	CALL ENCHR
        MOV A,R1
        JNZ DISP2B
        MOV A,#' '
        CALL ENCHR
	JMP DISP1B

DISP6B:
	MOV A,R5
	CALL ENNUM
DISP5B:
        MOV A,R4
	CALL ENNUM
DISP4B:
        MOV A,R3
	CALL ENNUM
DISP3B:
        MOV A,R2
	CALL ENNUM
DISP2B:
	MOV A,R1
        CALL ENNUM
DISP1B:
        MOV A,R0
        CALL ENNUM
	RET


DISP5BP1:
        MOV A,R4
	JNZ DISP5BP10
        MOV A,#' '
        CALL ENCHR
        MOV A,R3
        JNZ DISP5BP11
        MOV A,#' '
        CALL ENCHR
        MOV A,R2
        JNZ DISP5BP12
	MOV A,#' '
	CALL ENCHR
        JMP DISP5BP13
DISP5BP10:
        MOV A,R4
        CALL ENNUM
DISP5BP11:
        MOV A,R3
        CALL ENNUM
DISP5BP12:
        MOV A,R2
	CALL ENNUM
DISP5BP13:
        MOV A,R1
        CALL ENNUM
        MOV A,#'.'
        CALL ENCHR
        MOV A,R0
        CALL ENNUM
        RET
DISP5BP2:
	MOV A,R4
        JNZ DISP5BP20
        MOV A,#' '
        CALL ENCHR
        MOV A,R3
	JNZ DISP5BP21
        MOV A,#' '
        CALL ENCHR
	JMP DISP5BP22
DISP5BP20:
	MOV A,R4
        CALL ENNUM
DISP5BP21:
        MOV A,R3
        CALL ENNUM
DISP5BP22:
        MOV A,R2
        CALL ENNUM
        MOV A,#'.'
	CALL ENCHR
	MOV A,R1
        CALL ENNUM
        MOV A,R0
        CALL ENNUM
        RET



DARKTOX:
        PUSH 7
	MOV R7,A
DARKTOX0:
        MOV A,LCDX
        XRL A,R7
        JZ DARKTOX1
        MOV A,#0
        CALL ENCHR
        JMP DARKTOX0
DARKTOX1:
	POP 7
	RET




BEEP:
        PUSH 0
        PUSH 1
	MOV R1,#250
BEEP1:
	MOV R0,#120
	DJNZ R0,$
	CPL BUZ
	DJNZ R1,BEEP1
	POP 1
	POP 0
	RET

CHK_OPPO:
	CLR OPPO_F
	MOV A,SH_CNT
	XRL A,SH_BUF
	JNZ $+4
	SETB OPPO_F
	RET

DISP_SETA:

	CLR OPPO_F
	MOV SH_BUF,#0
	CALL CHK_OPPO
	MOV LCDX,#3
	MOV LCDY,#8
	MOV A,#1
	CALL DARKX
	MOV A,#'1'
	CALL ENCHR
	MOV A,#1
	CALL DARKX
	MOV DPTR,#MENUA1_STR
	CALL CHSTR
        MOV A,#1
        CALL DARKX
        CLR OPPO_F

	MOV SH_BUF,#1
        CALL CHK_OPPO
        MOV LCDX,#3
	MOV LCDY,#24
        MOV A,#1
	CALL DARKX
        MOV A,#'2'
        CALL ENCHR
        MOV A,#1
        CALL DARKX
        MOV DPTR,#MENUA2_STR
        CALL CHSTR
        MOV A,#5
        CALL DARKX
	CLR OPPO_F

        MOV SH_BUF,#2
        CALL CHK_OPPO
        MOV LCDX,#3
        MOV LCDY,#40
	MOV A,#1
        CALL DARKX
        MOV A,#'3'
	CALL ENCHR
        MOV A,#1
	CALL DARKX
        MOV DPTR,#MENUA3_STR
        CALL CHSTR
        MOV A,#11
        CALL DARKX
        CLR OPPO_F

        RET


NOPPK:
        NOP
        RET

KEYBO:
	PUSH 4
        PUSH 5
        PUSH 6
	PUSH 7
        MOV KEY0,#0
	MOV KEY1,#0
        MOV KEY2,#0
        MOV KEY3,#0
        MOV DPTR,#KEYCS0_ADDR
        MOVX A,@DPTR
        XRL A,#255
        MOV R4,A
        MOV DPTR,#KEYCS1_ADDR
        MOVX A,@DPTR
	XRL A,#255
	MOV R5,A
        MOV DPTR,#KEYCS2_ADDR
        MOVX A,@DPTR
        XRL A,#255
        MOV R6,A
	MOV DPTR,#KEYCS3_ADDR
        MOVX A,@DPTR
        XRL A,#255
	ANL A,#00011111B
        MOV R7,A
        MOV A,R4
        ADD A,R5
        ADD A,R6
        ADD A,R7
        XRL A,KEY_TEMP
        JZ KEYBO1
        XRL A,KEY_TEMP
        MOV KEY_TEMP,A
KEYBO_END:
	POP 7
	POP 6
        POP 5
        POP 4
        RET
KEYBO1:
	MOV A,R4
        ORL A,R5
        ORL A,R6
	ORL A,R7
        JNZ KEYBO2
        MOV YESKEY_CNT,#0
        MOV PUSH_CNT,#0
        CLR PUSH2_F
        INC NOKEY_CNT
        MOV A,NOKEY_CNT
        CLR C
        SUBB A,#NOKEY_CNT_K
        JC KEYBO_END
        CLR PUSH_F
	JNB WSOL_F,KEYBO1A
	MOV EEADR0,#<SOL_CNT_EADR
        MOV EEADR1,#>SOL_CNT_EADR
        MOV A,PULSE_CNT
        CLR EWP
        CALL WBT64
	SETB EWP
KEYBO1A:
        JB SETWCV_F,$+6
	LJMP KEYBO_END
        CLR SETWCV_F
        MOV EEADR0,#<TUN_W_EADR
        MOV EEADR1,#>TUN_W_EADR
        CLR EWP
        MOV A,WIDTH_L
        CALL WBT64
        MOV A,WIDTH_H
        CALL WBT64
        MOV A,CYCLE_L
        CALL WBT64
	MOV A,CYCLE_H
	CALL WBT64
        MOV A,VOLT_L
        CALL WBT64
        MOV A,VOLT_H
        CALL WBT64
	SETB EWP
        JMP KEYBO_END


KEYBO2:
        MOV NOKEY_CNT,#0
        JNB PUSH_F,$+6
        LJMP KEYBO4
        INC YESKEY_CNT
        MOV A,YESKEY_CNT
        CLR C
        SUBB A,#YESKEY_CNT_K
        JC KEYBO_END
KEYBO3:
	MOV KEY0,R4
	MOV KEY1,R5
        MOV KEY2,R6
        MOV KEY3,R7
        SETB PUSH_F
        JMP KEYBO_END
KEYBO4:
        INC PUSH_CNT
        MOV A,PUSH_CNT
	CLR C
        SUBB A,#PUSH_CNT_K
        JNC $+5
        LJMP KEYBO_END
        SETB PUSH2_F
        DEC PUSH_CNT
        JMP KEYBO3


INIT_LCD:
        CALL DLYMX               ;DISPLAY ON
	MOV DPTR,#LCDCSA1_ADDR
	MOV A,#0H
        MOVX @DPTR,A
        MOV DPTR,#LCDCSA0_ADDR
        MOV A,#00110010B
        MOVX @DPTR,A
	CALL DLYMS
        MOV DPTR,#LCDCSA1_ADDR
        MOV A,#0H
	MOVX @DPTR,A
        MOV DPTR,#LCDCSA0_ADDR
        MOV A,#00110010B
        MOVX @DPTR,A
        CALL DLYMS
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSA1_ADDR   ;SET VP AND HP OF PER CHAR
        MOV A,#00000001B
        MOVX @DPTR,A
        MOV DPTR,#LCDCSA0_ADDR
        MOV A,#77H
	MOVX @DPTR,A
	CALL DLYMS
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSA1_ADDR   ;SET THE CHAR NUM OF PER LINE
        MOV A,#00000010B
        MOVX @DPTR,A
	MOV DPTR,#LCDCSA0_ADDR
        MOV A,#29
        MOVX @DPTR,A
	CALL DLYMS
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSA1_ADDR   ;SET DUTY
        MOV A,#00000011B
        MOVX @DPTR,A
        MOV DPTR,#LCDCSA0_ADDR
        MOV A,#64
        MOVX @DPTR,A
        CALL DLYMS
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSA1_ADDR   ;SET START LOW ORDER ADDRESS
	MOV A,#00001000B
	MOVX @DPTR,A
        MOV DPTR,#LCDCSA0_ADDR
        MOV A,#0
        MOVX @DPTR,A
        CALL DLYMS
	;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSA1_ADDR   ;SET START HIGH ORDER ADDRESS
        MOV A,#00001001B
	MOVX @DPTR,A
        MOV DPTR,#LCDCSA0_ADDR
        MOV A,#0
        MOVX @DPTR,A
        CALL DLYMS

        MOV DPTR,#LCDCSB1_ADDR
        MOV A,#0H
        MOVX @DPTR,A
        MOV DPTR,#LCDCSB0_ADDR
        MOV A,#00110010B
	MOVX @DPTR,A
	CALL DLYMS
        MOV DPTR,#LCDCSB1_ADDR
        MOV A,#0H
        MOVX @DPTR,A
        MOV DPTR,#LCDCSB0_ADDR
	MOV A,#00110010B
        MOVX @DPTR,A
        CALL DLYMS
	;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSB1_ADDR   ;SET VP AND HP OF PER CHAR
        MOV A,#00000001B
        MOVX @DPTR,A
        MOV DPTR,#LCDCSB0_ADDR
        MOV A,#77H
        MOVX @DPTR,A
        CALL DLYMS
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSB1_ADDR   ;SET THE CHAR NUM OF PER LINE
        MOV A,#00000010B
	MOVX @DPTR,A
	MOV DPTR,#LCDCSB0_ADDR
        MOV A,#29
        MOVX @DPTR,A
        CALL DLYMS
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV DPTR,#LCDCSB1_ADDR   ;SET DUTY
        MOV A,#00000011B
        MOVX @DPTR,A
	MOV DPTR,#LCDCSB0_ADDR
        MOV A,#64
        MOVX @DPTR,A
        CALL DLYMS
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSB1_ADDR   ;SET START LOW ORDER ADDRESS
        MOV A,#00001000B
        MOVX @DPTR,A
        MOV DPTR,#LCDCSB0_ADDR
        MOV A,#0
        MOVX @DPTR,A
	CALL DLYMS
	;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV DPTR,#LCDCSB1_ADDR   ;SET START HIGH ORDER ADDRESS
        MOV A,#00001001B
        MOVX @DPTR,A
        MOV DPTR,#LCDCSB0_ADDR
	MOV A,#0
        MOVX @DPTR,A
        CALL DLYMS
	RET


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
GOTOXY:
        PUSH 0
        MOV A,LCDY
        MOV B,#30
        MUL AB
        ADD A,LCDX
        MOV R0,A
	JNC $+4
	INC B
        MOV DPTR,#LCDCSB1_ADDR
        JB LCDAB_F,$+6
        MOV DPTR,#LCDCSA1_ADDR   ;SET CURSOR ADDRESS LOW ORDER
        MOV A,#00001010B
	MOVX @DPTR,A
        MOV DPTR,#LCDCSB0_ADDR
        JB LCDAB_F,$+6
	MOV DPTR,#LCDCSA0_ADDR
        MOV A,R0
        MOVX @DPTR,A
        MOV DPTR,#LCDCSB1_ADDR
        JB LCDAB_F,$+6
        MOV DPTR,#LCDCSA1_ADDR   ;SET CURSOR ADDRESS HIGH ORDER
        MOV A,#00001011B
        MOVX @DPTR,A
        MOV DPTR,#LCDCSB0_ADDR
        JB LCDAB_F,$+6
        MOV DPTR,#LCDCSA0_ADDR
	MOV A,B
	MOVX @DPTR,A
        POP 0
        RET


WLCDE:
        MOV DPTR,#LCDCSB1_ADDR
        JB LCDAB_F,$+6
	MOV DPTR,#LCDCSA1_ADDR
        MOV A,#00001100B
        MOVX @DPTR,A
        MOV DPTR,#LCDCSB0_ADDR
        JB LCDAB_F,$+6
        MOV DPTR,#LCDCSA0_ADDR
        RET

CLRSCR:
        MOV LCDX,#0
        MOV LCDY,#0
	CALL GOTOXY
	CALL WLCDE
        PUSH 6
        PUSH 7
        MOV R6,#64
CLRSCR1:
	MOV R7,#30
CLRSCR2:
        MOV A,#0H
	CALL LCDW
        DJNZ R7,CLRSCR2
        DJNZ R6,CLRSCR1
        POP 7
        POP 6
        RET
LCDW:
        JNB OPPO_F,$+5
        XRL A,#255
        MOVX @DPTR,A
        MOV A,#5
LCDW1:
	DEC A
        JNZ LCDW1
        RET


CHSTR:
	PUSH 2
	CLR A
	MOVC A,@A+DPTR
	MOV R2,A
	INC DPTR
CHSTR1:
	CALL CHFONT
	DJNZ R2,CHSTR1
	POP 2
	RET

LCHSTR:
	CLR A
	MOVC A,@A+DPTR
	JNZ $+3
	RET
	INC DPTR
	PUSH DPL
	PUSH DPH
	MOV DPTR,#LCHSTR_TBL
	DEC A
	MOV B,#30
	MUL AB
	CALL ADDDPTRB
	CALL CHFONT
	POP DPH
	POP DPL
	JMP LCHSTR







CHFONT:
	PUSH 2
	PUSH 3
	PUSH 4
	MOV R2,#16
CHFONT1:
        PUSH DPL
	PUSH DPH
        CALL GOTOXY
        CALL WLCDE
        MOV A,#0
        CALL LCDW
        MOV A,#0
        CALL LCDW
        POP DPH
        POP DPL
        JMP CHFONT3
CHFONT2:
        CLR A
        MOVC A,@A+DPTR
        MOV R3,A
	INC DPTR
        CLR A
        MOVC A,@A+DPTR
	INC DPTR
        MOV R4,A
        PUSH DPL
	PUSH DPH
        CALL GOTOXY
        CALL WLCDE
        MOV A,R3
        CALL LCDW
        MOV A,R4
        CALL LCDW
        POP DPH
        POP DPL
CHFONT3:
        INC LCDY
        DJNZ R2,CHFONT2
        MOV A,LCDY
        CLR C
	SUBB A,#16
        MOV LCDY,A
        INC LCDX
	INC LCDX
        POP 4
        POP 3
	POP 2
        RET

ENSTR:
        CLR A
        MOVC A,@A+DPTR
        INC DPTR
        JNZ $+3
        RET
        MOV B,#16
        MUL AB
        PUSH DPL
        PUSH DPH
        MOV DPTR,#ASCII_TBL
	ADD A,DPL
        MOV DPL,A
        MOV A,DPH
	ADDC A,B
        MOV DPH,A
        CALL ENFONT
	POP DPH
        POP DPL
        JMP ENSTR


ENNUM:
	ADD A,#48
ENCHR:
	MOV DPTR,#ASCII_TBL
	MOV B,#16
	MUL AB
	ADD A,DPL
	MOV DPL,A
	MOV A,DPH
	ADDC A,B
	MOV DPH,A
ENFONT:
	PUSH 2
	PUSH 3
	MOV R2,#16
ENFONT1:
	CLR A
	MOVC A,@A+DPTR
	MOV R3,A
	INC DPTR
	PUSH DPL
	PUSH DPH
	CALL GOTOXY
	CALL WLCDE
	MOV A,R3
	CALL LCDW
	POP DPH
	POP DPL
ENFONT3:
	INC LCDY
	DJNZ R2,ENFONT1
	MOV A,LCDY
	CLR C
	SUBB A,#16
	MOV LCDY,A
	INC LCDX
	POP 3
	POP 2
	RET

DARK_END:
	MOV A,LCDX
	CLR C
	SUBB A,#30
	JC $+3
	RET
        XRL A,#255
        INC A
DARKX:
	PUSH DPL
        PUSH DPH
        PUSH 7
	MOV R7,A
DARK1:
        MOV A,#0
	CALL ENCHR
        DJNZ R7,DARK1
        POP 7
        POP DPH
        POP DPL
        RET
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BSTART:                        ;;
       SETB     SDAB           ;;
       CLR      SCL            ;;
       SETB     SCL            ;;
       NOP                     ;;
       NOP                     ;;
       CLR      SDAB           ;;
       CLR      SCL            ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BSTOP:                         ;;
       CLR      SDAB           ;;
       SETB     SCL            ;;
       NOP                     ;;
       NOP                     ;;
       SETB     SDAB           ;;
       CLR      SCL            ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BITOUT1:                       ;;
       SETB     SDAB           ;;
       SETB     SCL            ;;
       CLR      SCL            ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BITOUT0:                       ;;
       CLR      SDAB           ;;
       SETB     SCL            ;;
       CLR      SCL            ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EETX:                          ;;
       PUSH 1                  ;;
       MOV A,#8                ;;
       MOV R1,A                ;;
EETXLP:                        ;;
       CLR     SDAB            ;;
       MOV A,R2                ;;
       JNB ACC.7,$+5           ;;
       SETB     SDAB           ;;
       SETB     SCL            ;;
       CLR      SCL            ;;
       MOV A,R2                ;;
       RLC A                   ;;
       MOV R2,A                ;;
       DJNZ R1,EETXLP          ;;
       POP 1                   ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EERX:                          ;;
       PUSH 1                  ;;
       MOV A,#8                ;;
       MOV R1,A                ;;
       MOV R0,#0               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EERXLP:                        ;;
       SETB SDAB               ;;
       SETB     SCL            ;;
       MOV A,R0                ;;
       RL A                    ;;
       JNB SDAB,$+5            ;;
       SETB ACC.0              ;;
       MOV R0,A                ;;
       CLR      SCL            ;;
       DJNZ R1,EERXLP          ;;
       POP 1                   ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;USE R0,R2;EEADR0,EEADR1,A
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RBT64:                         ;;
       PUSH 2                  ;;
       CALL BSTART             ;;
       MOV A,#10100000B        ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV A,EEADR1            ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV A,EEADR0            ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
RBT640:                        ;;
       CALL BSTART             ;;
       MOV A,#10100001B        ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
       CALL EERX               ;;
RBT64_E:                       ;;
       CALL BITOUT1            ;;
       CALL BSTOP              ;;
       INC EEADR0              ;;
       MOV A,EEADR0            ;;
       JNZ $+4                 ;;
       INC EEADR1              ;;
       MOV A,R0                ;;
       POP 2                   ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;





;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
WBT64:                         ;;
       PUSH 2                  ;;
       CLR EWP
       MOV R0,A                ;;
       CALL BSTART             ;;
       MOV A,#10100000B        ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       MOV A,EEADR1            ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV A,EEADR0            ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV A,R0                ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       CALL BSTOP              ;;
       MOV A,#8                ;;
       CALL DLYMX              ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       SETB EWP                ;;
       PUSH 0                  ;;
       CALL RBT64              ;;
       POP 0                   ;;
       SETB C                  ;;
       XRL A,R0                ;;
       JZ $+3                  ;;
       CLR C                   ;;
       POP 2                   ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;    INPUT  A                   ;;
;    OUTPUT R2,R1,R0            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
L1D_3B:                         ;;
	MOV B,#100              ;;
        DIV AB                  ;;
        MOV R2,A                ;;
	MOV A,B                 ;;
        MOV B,#10               ;;
        DIV AB                  ;;
	MOV R1,A                ;;
        MOV R0,B                ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;





;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;      INPUT R1R0              ;;
;;      OUTPUT R3R2R1R0         ;;
;;      US A,B,R2,R3            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
L2D_4B:                         ;;
        CLR OVER_F              ;;
        MOV A,R1                ;;
	CLR C                   ;;
        SUBB A,#40              ;;
        JNC L2D_4B_OVER         ;;
	CJNE A,#39,L2D_4B1      ;;
        MOV A,R0                ;;
        CLR C                   ;;
        SUBB A,#16              ;;
        JC L2D_4B1              ;;
L2D_4B_OVER:                    ;;
        MOV A,#9                ;;
        MOV R0,A                ;;
        MOV R1,A                ;;
        MOV R2,A                ;;
        MOV R3,A                ;;
        SETB OVER_F             ;;
        RET                     ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
L2D_4B1:                        ;;
        MOV R3,#0               ;;
L2D_4B2:                        ;;
	INC R3                  ;;
        CLR C                   ;;
        MOV A,R0                ;;
	SUBB A,#232             ;;
        MOV R0,A                ;;
        MOV A,R1                ;;
        SUBB A,#3               ;;
        MOV R1,A                ;;
        JNC L2D_4B2             ;;
        DEC R3                  ;;
        MOV A,R0                ;;
        ADD A,#232              ;;
        MOV R0,A                ;;
        MOV A,R1                ;;
        ADDC A,#3               ;;
        MOV R1,A                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV R2,#0               ;;
L2D_4B3:                        ;;
        INC R2                  ;;
	CLR C                   ;;
        MOV A,R0                ;;
        SUBB A,#100             ;;
	MOV R0,A                ;;
        MOV A,R1                ;;
        SUBB A,#0               ;;
        MOV R1,A                ;;
        JNC L2D_4B3             ;;
        DEC R2                  ;;
        MOV A,R0                ;;
        ADD A,#100              ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV B,#10               ;;
        DIV AB                  ;;
	MOV R1,A                ;;
        MOV R0,B                ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;      INPUT R1R0              ;;
;;      OUTPUT R3R2R1R0         ;;
;;      US A,B,R2,R3            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
L2D_5B:                         ;;
        MOV R4,#0               ;;
L2D_5B1:                        ;;
        INC R4                  ;;
        CLR C                   ;;
        MOV A,R0                ;;
        SUBB A,#10H             ;;
        MOV R0,A                ;;
        MOV A,R1                ;;
        SUBB A,#27H             ;;
        MOV R1,A                ;;
        JNC L2D_5B1             ;;
        DEC R4                  ;;
	MOV A,R0                ;;
        ADD A,#10H              ;;
        MOV R0,A                ;;
	MOV A,R1                ;;
        ADDC A,#27H             ;;
        MOV R1,A                ;;
	MOV R3,#0               ;;
L2D_5B2:                        ;;
        INC R3                  ;;
        CLR C                   ;;
        MOV A,R0                ;;
        SUBB A,#232             ;;
        MOV R0,A                ;;
        MOV A,R1                ;;
        SUBB A,#3               ;;
        MOV R1,A                ;;
        JNC L2D_5B2             ;;
        DEC R3                  ;;
        MOV A,R0                ;;
        ADD A,#232              ;;
	MOV R0,A                ;;
        MOV A,R1                ;;
        ADDC A,#3               ;;
	MOV R1,A                ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV R2,#0               ;;
L2D_5B3:                        ;;
        INC R2                  ;;
        CLR C                   ;;
        MOV A,R0                ;;
        SUBB A,#100             ;;
        MOV R0,A                ;;
        MOV A,R1                ;;
        SUBB A,#0               ;;
        MOV R1,A                ;;
        JNC L2D_5B3             ;;
        DEC R2                  ;;
        MOV A,R0                ;;
        ADD A,#100              ;;
        ;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV B,#10               ;;
        DIV AB                  ;;
        MOV R1,A                ;;
	MOV R0,B                ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;      INPUT R2R10             ;;
;;      OUTPUT R3R2R1R0         ;;
;;      US A,B,R2,R3            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
L3D_6B:                         ;;
        MOV R5,#0               ;;
L3D_6B0:                        ;;
        INC R5                  ;;
        CLR C                   ;;
        MOV A,R0                ;;
        SUBB A,#A0H             ;;
        MOV R0,A                ;;
	MOV A,R1                ;;
        SUBB A,#86H             ;;
        MOV R1,A                ;;
	MOV A,R2                ;;
        SUBB A,#01H             ;;
        MOV R2,A                ;;
	JNC L3D_6B0             ;;
        DEC R5                  ;;
        MOV A,R0                ;;
        ADD A,#A0H              ;;
        MOV R0,A                ;;
        MOV A,R1                ;;
        ADDC A,#86H             ;;
        MOV R1,A                ;;
        MOV A,R2                ;;
        ADDC A,#01H             ;;
        MOV R2,A                ;;
        JMP L2D_5B              ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



;INPUT @R1 @R1=MSB
;OUTPUT R3,R2
;USE R1,R2,R3,A,B
;;;;;;;;;;;;;;;;;;;;;;;;;;
L4B_2D:                 ;;
        MOV A,@R1       ;;
        MOV B,#232      ;;
        MUL AB          ;;
        MOV R2,A        ;;
        MOV R3,B        ;;
        MOV A,@R1       ;;
        MOV B,#3        ;;
        MUL AB          ;;
        ADD A,R3        ;;
        MOV R3,A        ;;
        ;;;;;;;;;;;;;;;;;;
        INC R1          ;;
        MOV A,@R1       ;;
	MOV B,#100      ;;
        MUL AB          ;;
        ADD A,R2        ;;
	MOV R2,A        ;;
        MOV A,B         ;;
        ADDC A,R3       ;;
	MOV R3,A        ;;
        ;;;;;;;;;;;;;;;;;;
        INC R1          ;;
        MOV A,@R1       ;;
        MOV B,#10       ;;
        MUL AB          ;;
        ADD A,R2        ;;
        MOV R2,A        ;;
        MOV A,B         ;;
        ADDC A,R3       ;;
        MOV R3,A        ;;
        ;;;;;;;;;;;;;;;;;;
        INC R1          ;;
        MOV A,@R1       ;;
	ADD A,R2        ;;
        MOV R2,A        ;;
        MOV A,R3        ;;
	ADDC A,#0       ;;
        MOV R3,A        ;;
        RET             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;

;INPUT @R1 @R1=MSB
;OUTPUT R3,R2
;USE R1,R2,R3,A,B
;;;;;;;;;;;;;;;;;;;;;;;;;;
L5B_2D:                 ;;
        MOV A,@R1       ;;
        MOV B,#10H      ;;
        MUL AB          ;;
        MOV R2,A        ;;
        MOV R3,B        ;;
        MOV A,@R1       ;;
        MOV B,#27H      ;;
	MUL AB          ;;
        ADD A,R3        ;;
        MOV R3,A        ;;
	MOV A,B         ;;
        ADDC A,#0       ;;
        MOV R4,A        ;;
	;;;;;;;;;;;;;;;;;;
        INC R1          ;;
        MOV A,@R1       ;;
        MOV B,#232      ;;
        MUL AB          ;;
        ADD A,R2        ;;
        MOV R2,A        ;;
        MOV A,B         ;;
        ADDC A,R3       ;;
        MOV R3,A        ;;
        MOV A,R4        ;;
        ADDC A,#0       ;;
        MOV R4,A        ;;
        ;;;;;;;;;;;;;;;;;;
	MOV A,@R1       ;;
        MOV B,#3        ;;
        MUL AB          ;;
	ADD A,R3        ;;
        MOV R3,A        ;;
        MOV A,R4        ;;
	ADDC A,B        ;;
        MOV R4,A        ;;
        ;;;;;;;;;;;;;;;;;;
        INC R1          ;;
        MOV A,@R1       ;;
        MOV B,#100      ;;
        MUL AB          ;;
        ADD A,R2        ;;
        MOV R2,A        ;;
        MOV A,B         ;;
        ADDC A,R3       ;;
        MOV R3,A        ;;
        MOV A,R4        ;;
        ADDC A,#0       ;;
	MOV R4,A        ;;
        ;;;;;;;;;;;;;;;;;;
        INC R1          ;;
	MOV A,@R1       ;;
        MOV B,#10       ;;
        MUL AB          ;;
	INC R1          ;;
        ADD A,@R1       ;;
        ADD A,R2        ;;
        MOV R2,A        ;;
        MOV A,R3        ;;
        ADDC A,#0       ;;
        MOV R3,A        ;;
	MOV A,R4        ;;
        ADDC A,#0       ;;
        MOV R4,A        ;;
        RET             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
; R2R1/R3=R2R1                 ;;
; R2R1%R3=R5R4                 ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
D2D_1D:                        ;;
	PUSH 6                 ;;
	MOV R4,#0              ;;
	MOV R5,#0              ;;
	MOV R6,#16             ;;
D2D_1D1:                       ;;
	CLR C                  ;;
	MOV A,R1               ;;
	RLC A                  ;;
	MOV R1,A               ;;
	MOV A,R2               ;;
	RLC A                  ;;
	MOV R2,A               ;;
	MOV A,R4               ;;
	RLC A                  ;;
	MOV R4,A               ;;
        MOV A,R5               ;;
	RLC A                  ;;
        MOV R5,A               ;;
        CLR C                  ;;
	MOV A,R4               ;;
        SUBB A,R3              ;;
        MOV A,R5               ;;
	SUBB A,#0              ;;
	JC D2D_1D2             ;;
        MOV A,R4               ;;
        SUBB A,R3              ;;
        MOV R4,A               ;;
        MOV R5,#0              ;;
        MOV A,#1               ;;
        ORL A,R1               ;;
        MOV R1,A               ;;
D2D_1D2:                       ;;
	DJNZ R6,D2D_1D1        ;;
	POP 6                  ;;
	RET                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



SUBDPTR:
	PUSH B
	MOV B,A
	MOV A,DPL
        CLR C
        SUBB A,B
	MOV DPL,A
        MOV A,DPH
        SUBB A,#0
        MOV DPH,A
        POP B
        RET
ADDDPTR:
	ADD A,DPL
	MOV DPL,A
	MOV A,DPH
	ADDC A,#0
	MOV DPH,A
	RET
ADDDPTRB:
	ADD A,DPL
	MOV DPL,A
	MOV A,DPH
	ADDC A,B
	MOV DPH,A
	RET

;USE R7,R6
;;;;;;;;;;;;;;;;;;;;;;;;;;
DLYMS:                  ;;
        MOV A,#1        ;;
DLYMX:                  ;;
        PUSH 6          ;;
        PUSH 7          ;;
        MOV R6,A        ;;
DLY1:                   ;;
        MOV R7,#250     ;;
DLY2:                   ;;
        NOP             ;;
        NOP             ;;
	DJNZ R7,DLY2    ;;
        DJNZ R6,DLY1    ;;
        POP 7           ;;
	POP 6           ;;
        RET             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;

DLYLCD:
        MOV A,#10
DLYUX:
        PUSH 7
	MOV R7,A
DLYUX1:
        DJNZ R7,DLYUX1
        POP 7
        RET


;USE R7,R6,R5
;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DLY01S:                   ;;
        MOV R7,#1         ;;
        JMP DLY01X_0      ;;
DLY01X:                   ;;
        JZ DLY01X_RET     ;;
        MOV R7,A          ;;
DLY01X_0:                 ;;
        MOV R6,#200       ;;
DLY01X_1:                 ;;
        MOV R5,#250       ;;
DLY01X_2                  ;;
	NOP               ;;<M24
        NOP               ;;<M24
        DJNZ R5,DLY01X_2  ;;
        DJNZ R6,DLY01X_1  ;;
        DJNZ R7,DLY01X_0  ;;
DLY01X_RET:               ;;
	RET               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;TEST OK****************;;
;R1R0*R2=R2R1R0         ;;
;USE A,B,PUSH1          ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;
M2D_1D:                 ;;
	MOV A,R0        ;;
	MOV B,R2        ;;
	MUL AB          ;;
	MOV R0,A        ;;
	PUSH B          ;;
	MOV A,R1        ;;
	MOV B,R2        ;;
	MUL AB          ;;
	MOV R2,B        ;;
	POP B           ;;
	ADD A,B         ;;
	MOV R1,A        ;;
	MOV A,R2        ;;
	ADDC A,#0       ;;
	MOV R2,A        ;;
	RET             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;

;TEST OK****************;;
;R1R0*R3R2=R3R2R1R0     ;;
;USE A,B,F0,PUSH3       ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;
M2D_2D:                 ;;
	MOV A,R1        ;;
        PUSH A          ;;
        MOV A,R0        ;;
	PUSH A          ;;
        MOV A,R0        ;;
        MOV B,R2        ;;
        MUL AB          ;;
        MOV R0,A        ;;
        PUSH B          ;;
	MOV A,R1        ;;
        MOV B,R2        ;;
        MUL AB          ;;
	MOV R2,B        ;;
        POP B           ;;
        ADD A,B         ;;
	MOV R1,A        ;;
        MOV A,R2        ;;
        ADDC A,#0       ;;
        MOV R2,A        ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;
        MOV A,R3        ;;
        POP B           ;;
        MUL AB          ;;
	ADD A,R1        ;;
        MOV R1,A        ;;
        MOV A,R2        ;;
        ADDC A,B        ;;
        MOV R2,A        ;;
        MOV F0,C        ;;
	MOV A,R3        ;;
        POP B           ;;
        MUL AB          ;;
	ADD A,R2        ;;
        MOV R2,A        ;;
	MOV A,B         ;;
	ADDC A,#0       ;;
	MOV C,F0        ;;
	ADDC A,#0       ;;
	MOV R3,A        ;;
	RET             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
D4D_2D:                        ;;
	MOV R6,#0              ;;
	MOV R7,#0              ;;
	MOV B,R0               ;;
	MOV R0,#32             ;;
D4D_2D1:                       ;;
	CLR C                  ;;
	MOV A,B                ;;
	RLC A                  ;;
	MOV B,A                ;;
	MOV A,R1               ;;
	RLC A                  ;;
	MOV R1,A               ;;
	MOV A,R2               ;;
	RLC A                  ;;
	MOV R2,A               ;;
	MOV A,R3               ;;
	RLC A                  ;;
	MOV R3,A               ;;
	MOV A,R6               ;;
	RLC A                  ;;
	MOV R6,A               ;;
	MOV A,R7               ;;
	RLC A                  ;;
	MOV R7,A               ;;
	JNC $+4                ;;
	SETB B.0               ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;
	CLR C                  ;;
	MOV A,R6               ;;
	SUBB A,R4              ;;
	MOV R6,A               ;;
	MOV A,R7               ;;
	SUBB A,R5              ;;
	MOV R7,A               ;;
	JC $+4                 ;;
	SETB B.0               ;;
	JB B.0,D4D_2D2         ;;
	MOV A,R4               ;;
	ADD A,R6               ;;
	MOV R6,A               ;;
	MOV A,R5               ;;
	ADDC A,R7              ;;
	MOV R7,A               ;;
D4D_2D2:                       ;;
	DJNZ R0,D4D_2D1        ;;
	MOV R0,B               ;;
	RET                    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;




PP2PL_TBL:
	INC A
	MOVC A,@A+PC
	RET
	DB 0 ;0
	DB 1 ;1
	DB 1 ;2
	DB 2 ;3
	DB 2 ;4
	DB   ;5
	DB   ;6
	DB   ;7
	DB   ;8
	DB   ;9
	DB   ;10
	DB   ;11
	DB   ;12
	DB   ;13
	DB   ;14
	DB   ;15
	DB   ;16
	DB   ;17
	DB   ;18
	DB   ;19
	DB   ;20
	DB   ;21
	DB   ;22
	DB   ;23
	DB   ;24
	DB   ;25
	DB   ;26
	DB   ;27
	DB   ;28
	DB   ;29
	DB   ;30
	DB   ;31
	DB   ;32














ASCII_TBL:
;   0
 DB 000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H
 DB 000H,000H,000H,000H,000H
;  1
 DB 000H,000H,000H,000H,07EH,081H,0A5H,081H,081H,0BDH,099H
 DB 081H,07EH,000H,000H,000H
;  2
 DB 000H,000H,000H,000H,07EH,0FFH,0DBH,0FFH,0FFH,0C3H,0E7H
 DB 0FFH,07EH,000H,000H,000H
;  3
 DB 000H,000H,000H,000H,000H,06CH,0FEH,0FEH,0FEH,0FEH,07CH
 DB 038H,010H,000H,000H,000H
;  4
 DB 000H,000H,000H,000H,000H,010H,038H,07CH,0FEH,07CH,038H
 DB 010H,000H,000H,000H,000H
;  5
 DB 000H,000H,000H,000H,018H,03CH,03CH,0E7H,0E7H,0E7H,018H
 DB 018H,03CH,000H,000H,000H
;  6
 DB 000H,000H,000H,000H,018H,03CH,07EH,0FFH,0FFH,07EH,018H
 DB 018H,03CH,000H,000H,000H
;  7
 DB 000H,000H,000H,000H,000H,000H,000H,018H,03CH,03CH,018H
 DB 000H,000H,000H,000H,000H
;  8
 DB 000H,0FFH,0FFH,0FFH,0FFH,0FFH,0FFH,0E7H,0C3H,0C3H,0E7H
 DB 0FFH,0FFH,0FFH,0FFH,0FFH
;   9
 DB 000H,000H,000H,000H,000H,000H,03CH,066H,042H,042H,066H
 DB 03CH,000H,000H,000H,000H
;   10
 DB 000H,0FFH,0FFH,0FFH,0FFH,0FFH,0C3H,099H,0BDH,0BDH,099H
 DB 0C3H,0FFH,0FFH,0FFH,0FFH
;  11
 DB 000H,000H,000H,000H,0F0H,0E0H,0B0H,098H,03CH,066H,066H
 DB 066H,03CH,000H,000H,000H
;  12
 DB 000H,000H,000H,000H,03CH,066H,066H,066H,03CH,018H,07EH
 DB 018H,018H,000H,000H,000H
;   13
 DB 000H,000H,000H,000H,0FCH,0CCH,0FCH,00CH,00CH,00CH,00EH
 DB 00FH,007H,000H,000H,000H
;  14
 DB 000H,000H,000H,000H,0FEH,0C6H,0FEH,0C6H,0C6H,0C6H,0E6H
 DB 0E7H,067H,003H,000H,000H
;  15
 DB 000H,000H,000H,000H,018H,018H,0DBH,03CH,0E7H,03CH,0DBH
 DB 018H,018H,000H,000H,000H
;  16
 DB 000H,000H,000H,000H,002H,006H,00EH,03EH,0FEH,03EH,00EH
 DB 006H,002H,000H,000H,000H
;  17
 DB 000H,000H,000H,000H,080H,0C0H,0E0H,0F8H,0FEH,0F8H,0E0H
 DB 0C0H,080H,000H,000H,000H
;  18
 DB 000H,000H,000H,000H,018H,03CH,07EH,018H,018H,018H,07EH
 DB 03CH,018H,000H,000H,000H
;  19
 DB 000H,000H,000H,000H,0CCH,0CCH,0CCH,0CCH,0CCH,0CCH,000H
 DB 0CCH,0CCH,000H,000H,000H
;  20
 DB 000H,000H,000H,000H,0FEH,0DBH,0DBH,0DBH,0DEH,0D8H,0D8H
 DB 0D8H,0D8H,000H,000H,000H
;  21
 DB 000H,000H,000H,07CH,0C6H,00CH,038H,06CH,0C6H,0C6H,06CH
 DB 038H,060H,0C6H,07CH,000H
;  22
 DB 000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,0FEH
 DB 0FEH,0FEH,000H,000H,000H
;  23
 DB 000H,000H,000H,000H,018H,03CH,07EH,018H,018H,018H,07EH
 DB 03CH,018H,07EH,000H,000H
;  24
 DB 000H,000H,000H,000H,018H,03CH,07EH,018H,018H,018H,018H
 DB 018H,018H,000H,000H,000H
;  25
 DB 000H,000H,000H,000H,018H,018H,018H,018H,018H,018H,07EH
 DB 03CH,018H,000H,000H,000H
;
 DB 000H,000H,000H,000H,000H,000H,030H,060H,0FEH,060H,030H
 DB 000H,000H,000H,000H,000H
;  27
 DB 000H,000H,000H,000H,000H,000H,018H,00CH,0FEH,00CH,018H
 DB 000H,000H,000H,000H,000H
;  28
 DB 000H,000H,000H,000H,000H,000H,000H,006H,006H,006H,0FEH
 DB 000H,000H,000H,000H,000H
;  29
 DB 000H,000H,000H,000H,000H,000H,024H,066H,0FFH,066H,024H
 DB 000H,000H,000H,000H,000H
;  30
 DB 000H,000H,000H,000H,000H,010H,038H,038H,07CH,07CH,0FEH
 DB 0FEH,000H,000H,000H,000H
;  31
 DB 000H,000H,000H,000H,000H,0FEH,0FEH,07CH,07CH,038H,038H
 DB 010H,000H,000H,000H,000H
;   32
 DB 000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H
 DB 000H,000H,000H,000H,000H
;!  33
 DB 000H,000H,000H,000H,018H,03CH,03CH,03CH,018H,018H,000H
 DB 018H,018H,000H,000H,000H
;"  34
 DB 000H,000H,000H,0C6H,0C6H,0C6H,044H,000H,000H,000H,000H
 DB 000H,000H,000H,000H,000H
;#  35
 DB 000H,000H,000H,000H,06CH,06CH,0FEH,06CH,06CH,06CH,0FEH
 DB 06CH,06CH,000H,000H,000H
;$  36
 DB 000H,000H,030H,030H,07CH,0C6H,086H,006H,07CH,0C0H,0C2H
 DB 0C6H,07CH,030H,030H,000H
;%  37
 DB 000H,000H,000H,000H,000H,000H,086H,0C6H,060H,030H,018H
 DB 0CCH,0C6H,000H,000H,000H
;&  38
 DB 000H,000H,000H,000H,038H,06CH,06CH,038H,0DCH,076H,066H
 DB 066H,0DCH,000H,000H,000H
;'  39
 DB 000H,000H,000H,00CH,00CH,00CH,006H,000H,000H,000H,000H
 DB 000H,000H,000H,000H,000H
;(  40
 DB 000H,000H,000H,000H,030H,018H,00CH,00CH,00CH,00CH,00CH
 DB 018H,030H,000H,000H,000H
;)  41
 DB 000H,000H,000H,000H,018H,030H,060H,060H,060H,060H,060H
 DB 030H,018H,000H,000H,000H
;*  42
 DB 000H,000H,000H,000H,000H,000H,066H,03CH,0FFH,03CH,066H
 DB 000H,000H,000H,000H,000H
;+  43
 DB 000H,000H,000H,000H,000H,018H,018H,018H,0FFH,018H,018H
 DB 018H,000H,000H,000H,000H
;,  44
 DB 000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,018H
 DB 018H,018H,00CH,000H,000H
;-  45
 DB 000H,000H,000H,000H,000H,000H,000H,000H,07FH,000H,000H
 DB 000H,000H,000H,000H,000H
;.  46
 DB 000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H
 DB 018H,018H,000H,000H,000H
;/  47
 DB 000H,000H,000H,000H,080H,0C0H,060H,030H,018H,00CH,006H
 DB 002H,000H,000H,000H,000H
;0  48
 DB 000H,000H,000H,000H,07CH,0C6H,0E6H,0F6H,0DEH,0CEH,0C6H
 DB 0C6H,07CH,000H,000H,000H
;1  49
 DB 000H,000H,000H,000H,030H,038H,03CH,030H,030H,030H,030H
 DB 030H,0FCH,000H,000H,000H
;2  50
 DB 000H,000H,000H,000H,07CH,0C6H,0C0H,060H,030H,018H,00CH
 DB 0C6H,0FEH,000H,000H,000H
;3  51
 DB 000H,000H,000H,000H,07CH,0C6H,0C0H,0C0H,078H,0C0H,0C0H
 DB 0C6H,07CH,000H,000H,000H
;4  52
 DB 000H,000H,000H,000H,060H,070H,078H,06CH,066H,0FEH,060H
 DB 060H,0F0H,000H,000H,000H
;5  53
 DB 000H,000H,000H,000H,0FEH,006H,006H,006H,07EH,0C0H,0C0H
 DB 0C6H,07CH,000H,000H,000H
;6  54
 DB 000H,000H,000H,000H,038H,00CH,006H,006H,07EH,0C6H,0C6H
 DB 0C6H,07CH,000H,000H,000H
;7  55
 DB 000H,000H,000H,000H,0FEH,0C6H,0C0H,060H,030H,018H,018H
 DB 018H,018H,000H,000H,000H
;8  56
 DB 000H,000H,000H,000H,07CH,0C6H,0C6H,0C6H,07CH,0C6H,0C6H
 DB 0C6H,07CH,000H,000H,000H
;9  57
 DB 000H,000H,000H,000H,07CH,0C6H,0C6H,0C6H,0FCH,0C0H,0C0H
 DB 060H,03CH,000H,000H,000H
;:  58
 DB 000H,000H,000H,000H,000H,018H,018H,000H,000H,000H,018H
 DB 018H,000H,000H,000H,000H
;;  59
 DB 000H,000H,000H,000H,000H,018H,018H,000H,000H,000H,018H
 DB 018H,00CH,000H,000H,000H
;<  60
 DB 000H,000H,000H,000H,060H,030H,018H,00CH,006H,00CH,018H
 DB 030H,060H,000H,000H,000H
;=  61
 DB 000H,000H,000H,000H,000H,000H,000H,07EH,000H,000H,07EH
 DB 000H,000H,000H,000H,000H
;>  62
 DB 000H,000H,000H,000H,006H,00CH,018H,030H,060H,030H,018H
 DB 00CH,006H,000H,000H,000H
;?  63
 DB 000H,000H,000H,000H,07CH,0C6H,0C6H,060H,030H,030H,000H
 DB 030H,030H,000H,000H,000H
;@  64
 DB 000H,000H,000H,000H,07CH,0C6H,0C6H,0F6H,0F6H,0F6H,076H
 DB 006H,07CH,000H,000H,000H
;A  65
 DB 000H,000H,000H,000H,010H,038H,06CH,0C6H,0C6H,0FEH,0C6H
 DB 0C6H,0C6H,000H,000H,000H
;B  66
 DB 000H,000H,000H,000H,07EH,0CCH,0CCH,0CCH,07CH,0CCH,0CCH
 DB 0CCH,07EH,000H,000H,000H
;C  67
 DB 000H,000H,000H,000H,078H,0CCH,086H,006H,006H,006H,086H
 DB 0CCH,078H,000H,000H,000H
;D  68
 DB 000H,000H,000H,000H,03EH,06CH,0CCH,0CCH,0CCH,0CCH,0CCH
 DB 06CH,03EH,000H,000H,000H
;E  69
 DB 000H,000H,000H,000H,0FEH,0CCH,08CH,02CH,03CH,02CH,08CH
 DB 0CCH,0FEH,000H,000H,000H
;F  70
 DB 000H,000H,000H,000H,0FEH,0CCH,08CH,02CH,03CH,02CH,00CH
 DB 00CH,01EH,000H,000H,000H
;G  71
 DB 000H,000H,000H,000H,078H,0CCH,086H,006H,006H,0F6H,0C6H
 DB 0CCH,0B8H,000H,000H,000H
;H  72
 DB 000H,000H,000H,000H,0C6H,0C6H,0C6H,0C6H,0FEH,0C6H,0C6H
 DB 0C6H,0C6H,000H,000H,000H
;I  73
 DB 000H,000H,000H,000H,03CH,018H,018H,018H,018H,018H,018H
 DB 018H,03CH,000H,000H,000H
;J  74
 DB 000H,000H,000H,000H,0F0H,060H,060H,060H,060H,060H,066H
 DB 066H,03CH,000H,000H,000H
;K  75
 DB 000H,000H,000H,000H,0CEH,0CCH,06CH,06CH,03CH,06CH,06CH
 DB 0CCH,0CEH,000H,000H,000H
;L  76
 DB 000H,000H,000H,000H,01EH,00CH,00CH,00CH,00CH,00CH,08CH
 DB 0CCH,0FEH,000H,000H,000H
;M  77
 DB 000H,000H,000H,000H,0C6H,0EEH,0FEH,0D6H,0C6H,0C6H,0C6H
 DB 0C6H,0C6H,000H,000H,000H
;N  78
 DB 000H,000H,000H,000H,0C6H,0CEH,0DEH,0FEH,0F6H,0E6H,0C6H
 DB 0C6H,0C6H,000H,000H,000H
;O  79
 DB 000H,000H,000H,000H,038H,06CH,0C6H,0C6H,0C6H,0C6H,0C6H
 DB 06CH,038H,000H,000H,000H
;P  80
 DB 000H,000H,000H,000H,07EH,0CCH,0CCH,0CCH,07CH,00CH,00CH
 DB 00CH,01EH,000H,000H,000H
;Q  81
 DB 000H,000H,000H,000H,07CH,0C6H,0C6H,0C6H,0C6H,0D6H,0F6H
 DB 07CH,060H,0E0H,000H,000H
;R  82
 DB 000H,000H,000H,000H,07EH,0CCH,0CCH,0CCH,07CH,06CH,0CCH
 DB 0CCH,0CEH,000H,000H,000H
;S  83
 DB 000H,000H,000H,000H,07CH,0C6H,0C6H,00CH,038H,060H,0C6H
 DB 0C6H,07CH,000H,000H,000H
;T  84
 DB 000H,000H,000H,000H,0FFH,099H,018H,018H,018H,018H,018H
 DB 018H,03CH,000H,000H,000H
;U  85
 DB 000H,000H,000H,000H,0C6H,0C6H,0C6H,0C6H,0C6H,0C6H,0C6H
 DB 0C6H,07CH,000H,000H,000H
;V  86
 DB 000H,000H,000H,000H,0C6H,0C6H,0C6H,0C6H,0C6H,0C6H,06CH
 DB 038H,010H,000H,000H,000H
;W  87
 DB 000H,000H,000H,000H,0C6H,0C6H,0C6H,0C6H,0C6H,0D6H,0FEH
 DB 0EEH,0C6H,000H,000H,000H
;X  88
 DB 000H,000H,000H,000H,0C6H,0C6H,0C6H,06CH,038H,06CH,0C6H
 DB 0C6H,0C6H,000H,000H,000H
;Y  89
 DB 000H,000H,000H,000H,0C6H,0C6H,0C6H,06CH,038H,038H,038H
 DB 038H,07CH,000H,000H,000H
;Z  90
 DB 000H,000H,000H,000H,0FEH,0C6H,062H,030H,018H,00CH,086H
 DB 0C6H,0FEH,000H,000H,000H
;[  91
 DB 000H,000H,000H,000H,03CH,00CH,00CH,00CH,00CH,00CH,00CH
 DB 00CH,03CH,000H,000H,000H
;\  92
 DB 000H,000H,000H,000H,002H,006H,00EH,01CH,038H,070H,0E0H
 DB 0C0H,080H,000H,000H,000H
;]  93
 DB 000H,000H,000H,000H,03CH,030H,030H,030H,030H,030H,030H
 DB 030H,03CH,000H,000H,000H
;^  94
 DB 000H,000H,010H,038H,06CH,0C6H,000H,000H,000H,000H,000H
 DB 000H,000H,000H,000H,000H
;_  95
 DB 000H,000H,000H,000H,000H,000H,000H,000H,000H,000H,000H
 DB 000H,000H,000H,0FFH,000H
;`  96
 DB 000H,000H,018H,018H,030H,000H,000H,000H,000H,000H,000H
 DB 000H,000H,000H,000H,000H
;a  97
 DB 000H,000H,000H,000H,000H,000H,000H,03CH,060H,07CH,066H
 DB 066H,0DCH,000H,000H,000H
;b  98
 DB 000H,000H,000H,000H,00EH,00CH,00CH,03CH,06CH,0CCH,0CCH
 DB 0CCH,076H,000H,000H,000H
;c  99
 DB 000H,000H,000H,000H,000H,000H,000H,07CH,0C6H,006H,006H
 DB 0C6H,07CH,000H,000H,000H
;d  100
 DB 000H,000H,000H,000H,070H,060H,060H,078H,06CH,066H,066H
 DB 066H,0DCH,000H,000H,000H
;e  101
 DB 000H,000H,000H,000H,000H,000H,000H,07CH,0C6H,0FEH,006H
 DB 0C6H,07CH,000H,000H,000H
;f  102
 DB 000H,000H,000H,000H,038H,06CH,04CH,00CH,03EH,00CH,00CH
 DB 00CH,01EH,000H,000H,000H
;g  103
 DB 000H,000H,000H,000H,000H,000H,000H,0DCH,066H,066H,066H
 DB 07CH,060H,066H,03CH,000H
;h  104
 DB 000H,000H,000H,000H,00EH,00CH,00CH,06CH,0DCH,0CCH,0CCH
 DB 0CCH,0CEH,000H,000H,000H
;i  105
 DB 000H,000H,000H,000H,030H,030H,000H,038H,030H,030H,030H
 DB 030H,078H,000H,000H,000H
;j  106
 DB 000H,000H,000H,000H,060H,060H,000H,070H,060H,060H,060H
 DB 060H,066H,066H,03CH,000H
;k  107
 DB 000H,000H,000H,000H,00EH,00CH,00CH,0CCH,06CH,03CH,06CH
 DB 0CCH,0CEH,000H,000H,000H
;l  108
 DB 000H,000H,000H,000H,038H,030H,030H,030H,030H,030H,030H
 DB 030H,078H,000H,000H,000H
;m  109
 DB 000H,000H,000H,000H,000H,000H,000H,044H,0FEH,0D6H,0D6H
 DB 0D6H,0D6H,000H,000H,000H
;n  110
 DB 000H,000H,000H,000H,000H,000H,000H,076H,0CCH,0CCH,0CCH
 DB 0CCH,0CCH,000H,000H,000H
;o  111
 DB 000H,000H,000H,000H,000H,000H,000H,07CH,0C6H,0C6H,0C6H
 DB 0C6H,07CH,000H,000H,000H
;p  112
 DB 000H,000H,000H,000H,000H,000H,000H,076H,0CCH,0CCH,0CCH
 DB 07CH,00CH,00CH,01EH,000H
;q  113
 DB 000H,000H,000H,000H,000H,000H,000H,0DCH,066H,066H,066H
 DB 07CH,060H,060H,0F0H,000H
;r  114
 DB 000H,000H,000H,000H,000H,000H,000H,076H,0DCH,0CCH,00CH
 DB 00CH,01EH,000H,000H,000H
;s  115
 DB 000H,000H,000H,000H,000H,000H,000H,07CH,0C6H,01CH,070H
 DB 0C6H,07CH,000H,000H,000H
;t  116
 DB 000H,000H,000H,000H,010H,018H,018H,07EH,018H,018H,018H
 DB 0D8H,070H,000H,000H,000H
;u  117
 DB 000H,000H,000H,000H,000H,000H,000H,066H,066H,066H,066H
 DB 066H,0DCH,000H,000H,000H
;v  118
 DB 000H,000H,000H,000H,000H,000H,000H,0C6H,0C6H,0C6H,06CH
 DB 038H,010H,000H,000H,000H
;w  119
 DB 000H,000H,000H,000H,000H,000H,000H,0C6H,0C6H,0C6H,0D6H
 DB 0FEH,06CH,000H,000H,000H
;x  120
 DB 000H,000H,000H,000H,000H,000H,000H,0C6H,06CH,038H,038H
 DB 06CH,0C6H,000H,000H,000H
;y  121
 DB 000H,000H,000H,000H,000H,000H,000H,0C6H,0C6H,0C6H,0C6H
 DB 0FCH,0C0H,060H,03CH,000H
;z  122
 DB 000H,000H,000H,000H,000H,000H,000H,0FEH,066H,030H,018H
 DB 0CCH,0FEH,000H,000H,000H
;{  123
 DB 000H,000H,000H,000H,070H,018H,018H,018H,00EH,018H,018H
 DB 018H,070H,000H,000H,000H
;|  124
 DB 000H,000H,000H,000H,018H,018H,018H,018H,000H,018H,018H
 DB 018H,018H,000H,000H,000H
;}  125
 DB 000H,000H,000H,000H,00EH,018H,018H,018H,070H,018H,018H
 DB 018H,00EH,000H,000H,000H
;~  126
 DB 000H,000H,000H,000H,0DCH,076H,000H,000H,000H,000H,000H
 DB 000H,000H,000H,000H,000H


MENUA1_STR:
 DB 9
;¯ß
 DB 010H,018H,0BEH,007H,092H,000H,092H,020H,092H,01EH
 DB 09EH,002H,092H,002H,092H,022H,09EH,016H,092H,00AH
 DB 092H,012H,092H,062H,051H,04AH,008H,007H,000H,000H
;ªi
 DB 002H,002H,00CH,022H,0E8H,07FH,020H,022H,023H,012H
 DB 0E4H,01FH,0A8H,010H,0A8H,008H,026H,009H,024H,005H
 DB 014H,002H,014H,00DH,08CH,070H,064H,020H,000H,000H
;²£
 DB 080H,000H,0FEH,03FH,010H,004H,020H,022H,0FEH,07FH
 DB 012H,001H,012H,001H,0F2H,01FH,00AH,001H,006H,009H
 DB 0F2H,01FH,002H,001H,001H,021H,0FCH,07FH,000H,000H
;¥Í
 DB 080H,000H,088H,000H,088H,010H,0FCH,03FH,084H,000H
 DB 082H,000H,081H,000H,080H,008H,0FCH,01FH,080H,000H
 DB 080H,000H,080H,000H,080H,020H,0FFH,07FH,000H,000H
;¾¹
 DB 07CH,01FH,044H,011H,044H,011H,07CH,01FH,080H,004H
 DB 080H,008H,0FFH,07FH,040H,001H,030H,006H,00CH,018H
 DB 07FH,07FH,044H,011H,044H,011H,07CH,01FH,000H,000H
;°Ñ
 DB 040H,000H,020H,004H,0F8H,00FH,008H,008H,024H,024H
 DB 07FH,07FH,0A0H,002H,018H,00DH,0E4H,010H,003H,062H
 DB 0F0H,009H,000H,004H,000H,002H,0F8H,001H,000H,000H
;¼Æ
 DB 010H,004H,0FEH,004H,092H,004H,0FFH,07EH,092H,021H
 DB 0FEH,020H,0FEH,022H,092H,022H,0FEH,022H,018H,014H
 DB 0FFH,008H,024H,014H,018H,062H,066H,041H,000H,000H
;³]
 DB 004H,000H,008H,01FH,03FH,011H,000H,011H,01EH,011H
 DB 0C0H,070H,01EH,000H,080H,01FH,01EH,011H,012H,00AH
 DB 012H,004H,012H,00AH,01EH,031H,0D2H,020H,000H,000H
;©w
 DB 040H,000H,080H,020H,0FEH,07FH,002H,020H,001H,010H
 DB 0FCH,00FH,080H,000H,088H,000H,088H,008H,088H,01FH
 DB 088H,000H,094H,000H,0A2H,000H,0C1H,07FH,000H,000H


MENUA2_STR:
 DB 7
;¥\
 DB 000H,001H,010H,001H,03FH,001H,008H,021H,0E8H,07FH
 DB 008H,021H,008H,021H,008H,021H,0B8H,020H,08FH,020H
 DB 082H,020H,040H,022H,020H,014H,010H,008H,000H,000H
;²v
 DB 040H,000H,0FEH,03FH,080H,000H,042H,022H,0E4H,011H
 DB 088H,008H,044H,012H,0F2H,027H,080H,004H,080H,020H
 DB 0FFH,07FH,080H,000H,080H,000H,080H,000H,000H,000H
;ªí
 DB 080H,000H,0FEH,03FH,080H,000H,0FCH,01FH,080H,000H
 DB 080H,020H,0FFH,07FH,0C0H,008H,020H,005H,030H,002H
 DB 02CH,00CH,023H,071H,0A0H,020H,070H,000H,000H,000H
;°Ñ
 DB 040H,000H,020H,004H,0F8H,00FH,008H,008H,024H,024H
 DB 07FH,07FH,0A0H,002H,018H,00DH,0E4H,010H,003H,062H
 DB 0F0H,009H,000H,004H,000H,002H,0F8H,001H,000H,000H
;¼Æ
 DB 010H,004H,0FEH,004H,092H,004H,0FFH,07EH,092H,021H
 DB 0FEH,020H,0FEH,022H,092H,022H,0FEH,022H,018H,014H
 DB 0FFH,008H,024H,014H,018H,062H,066H,041H,000H,000H
;³]
 DB 004H,000H,008H,01FH,03FH,011H,000H,011H,01EH,011H
 DB 0C0H,070H,01EH,000H,080H,01FH,01EH,011H,012H,00AH
 DB 012H,004H,012H,00AH,01EH,031H,0D2H,020H,000H,000H
;©w
 DB 040H,000H,080H,020H,0FEH,07FH,002H,020H,001H,010H
 DB 0FCH,00FH,080H,000H,088H,000H,088H,008H,088H,01FH
 DB 088H,000H,094H,000H,0A2H,000H,0C1H,07FH,000H,000H



MENUA3_STR:
 DB 4
;¤@
 DB 000H,000H,000H,000H,000H,000H,000H,000H,000H,000H
 DB 000H,000H,000H,020H,0FFH,07FH,000H,000H,000H,000H
 DB 000H,000H,000H,000H,000H,000H,000H,000H,000H,000H
;¯ë
 DB 010H,010H,008H,03EH,07CH,012H,04CH,012H,054H,061H
 DB 044H,000H,07FH,03FH,044H,022H,04CH,012H,054H,014H
 DB 044H,008H,044H,00CH,052H,073H,0A1H,020H,000H,000H
;³]
 DB 004H,000H,008H,01FH,03FH,011H,000H,011H,01EH,011H
 DB 0C0H,070H,01EH,000H,080H,01FH,01EH,011H,012H,00AH
 DB 012H,004H,012H,00AH,01EH,031H,0D2H,020H,000H,000H
;©w
 DB 040H,000H,080H,020H,0FEH,07FH,002H,020H,001H,010H
 DB 0FCH,00FH,080H,000H,088H,000H,088H,008H,088H,01FH
 DB 088H,000H,094H,000H,0A2H,000H,0C1H,07FH,000H,000H


RANGV_STR:
 DB 3
;½d
 DB 004H,004H,07EH,07EH,009H,009H,018H,010H,07FH,03FH
 DB 008H,022H,07FH,022H,049H,022H,07FH,022H,049H,01AH
 DB 07FH,002H,008H,002H,07FH,042H,008H,07EH,000H,000H
;³ò
 DB 0FFH,07FH,041H,040H,0F9H,04FH,041H,048H,0FDH,05FH
 DB 0F9H,04FH,009H,048H,0F9H,04FH,081H,040H,0F9H,04FH
 DB 089H,040H,0F9H,05FH,081H,040H,0FFH,07FH,000H,000H
;­È
 DB 008H,002H,008H,022H,0E8H,07FH,004H,001H,0C6H,01FH
 DB 045H,010H,0C4H,01FH,044H,010H,0C4H,01FH,044H,010H
 DB 0C4H,01FH,044H,010H,0F4H,07FH,004H,000H,000H,000H

OVER_STR:
 DB 2
;¶W
 DB 088H,03FH,008H,022H,03EH,022H,008H,022H,008H,02AH
 DB 07FH,011H,008H,000H,00AH,03FH,07AH,021H,00AH,021H
 DB 00AH,021H,00EH,03FH,012H,000H,0E1H,07FH,000H,000H
;¹L
 DB 081H,03FH,082H,020H,080H,03CH,08FH,024H,088H,024H
 DB 0C4H,07FH,042H,040H,044H,05FH,048H,051H,048H,05FH
 DB 048H,040H,044H,020H,00AH,000H,0F1H,07FH,000H,000H



WIDTH_STR
 DB 2
;¯ß
 DB 010H,018H,0BEH,007H,092H,000H,092H,020H,092H,01EH
 DB 09EH,002H,092H,002H,092H,022H,09EH,016H,092H,00AH
 DB 092H,012H,092H,062H,051H,04AH,008H,007H,000H,000H
;¼e
 DB 080H,000H,0FFH,07FH,021H,042H,03DH,05EH,020H,002H
 DB 0F8H,00FH,008H,008H,0F8H,00FH,008H,008H,0F8H,00FH
 DB 008H,008H,0F8H,00FH,010H,052H,00EH,07EH,000H,000H
;;«×
; DB 080H,000H,000H,021H,0FCH,07FH,044H,004H,0FCH,03FH
; DB 044H,004H,0C4H,007H,004H,000H,0F4H,01FH,024H,008H
; DB 044H,006H,082H,001H,061H,006H,01CH,078H,000H,000H




CYCLE_STR
 DB 2
;¶g
 DB 0F0H,03FH,011H,021H,012H,021H,0D0H,027H,017H,021H
 DB 0F4H,02FH,012H,020H,0D3H,027H,054H,024H,054H,024H
 DB 0D4H,027H,014H,030H,00AH,020H,0F1H,07FH,000H,000H
;´Á
 DB 044H,020H,044H,07EH,0FEH,022H,044H,022H,07CH,03EH
 DB 044H,022H,07CH,022H,044H,022H,044H,03EH,0FFH,023H
 DB 024H,022H,044H,021H,082H,028H,041H,010H,000H,000H



PULSE_STR
 DB 2
;¯ß
 DB 010H,018H,0BEH,007H,092H,000H,092H,020H,092H,01EH
 DB 09EH,002H,092H,002H,092H,022H,09EH,016H,092H,00AH
 DB 092H,012H,092H,062H,051H,04AH,008H,007H,000H,000H
;ªi
 DB 002H,002H,00CH,022H,0E8H,07FH,020H,022H,023H,012H
 DB 0E4H,01FH,0A8H,010H,0A8H,008H,026H,009H,024H,005H
 DB 014H,002H,014H,00DH,08CH,070H,064H,020H,000H,000H
VOLT_STR:
 DB 2
;¹q
 DB 0FFH,07FH,080H,000H,0FEH,07FH,08AH,048H,091H,024H
 DB 088H,008H,080H,000H,0FCH,01FH,084H,010H,0FCH,01FH
 DB 084H,010H,0FCH,01FH,080H,000H,000H,03FH,000H,000H
;À£
 DB 0FEH,07FH,0F2H,000H,0F2H,028H,092H,048H,0F2H,07FH
 DB 0FAH,008H,08AH,008H,0FAH,014H,0BAH,022H,0CAH,041H
 DB 081H,000H,0FCH,01FH,080H,000H,0FFH,07FH,000H,000H
FREQ_STR:
 DB 2
;ÀW
 DB 008H,020H,0CAH,07FH,03AH,004H,00AH,002H,08AH,03FH
 DB 0BFH,020H,088H,03FH,08AH,020H,0AAH,03FH,091H,020H
 DB 090H,03FH,008H,009H,084H,030H,042H,020H,000H,000H
;²v
 DB 040H,000H,0FEH,03FH,080H,000H,042H,022H,0E4H,011H
 DB 088H,008H,044H,012H,0F2H,027H,080H,004H,080H,020H
 DB 0FFH,07FH,080H,000H,080H,000H,080H,000H,000H,000H

SOLID_STR:
 DB 1,2,3,4,00H


 DB 2
;©T
 DB 000H,020H,0FFH,07FH,041H,020H,0FDH,02FH,041H,020H
 DB 041H,020H,0F9H,027H,009H,024H,009H,024H,0F9H,027H
 DB 009H,024H,001H,020H,0FFH,03FH,001H,020H,000H,000H
;©w
 DB 040H,000H,080H,020H,0FEH,07FH,002H,020H,001H,010H
 DB 0FCH,00FH,080H,000H,088H,000H,088H,008H,088H,01FH
 DB 088H,000H,094H,000H,0A2H,000H,0C1H,07FH,000H,000H


TUNER_STR
 DB 5,6,3,4,00H

 DB 2
;¥i
 DB 000H,020H,0FFH,07FH,000H,010H,000H,010H,0F8H,011H
 DB 008H,011H,008H,011H,008H,011H,0F8H,011H,008H,011H
 DB 000H,010H,000H,010H,000H,00AH,000H,004H,000H,000H
;½Õ
 DB 0C2H,07FH,044H,044H,05FH,044H,040H,05FH,05FH,044H
 DB 040H,05FH,05FH,040H,040H,05FH,05FH,051H,051H,051H
 DB 051H,05FH,051H,040H,05FH,050H,031H,020H,000H,000H


PROG_STR:
 DB 5,7,8,3,4,00H


 DB 2
;¦Û
 DB 040H,000H,020H,000H,010H,010H,0FCH,03FH,004H,010H
 DB 004H,010H,0FCH,01FH,004H,010H,004H,010H,0FCH,01FH
 DB 004H,010H,004H,010H,0FCH,01FH,004H,010H,000H,000H
;°Ê
 DB 040H,008H,03EH,008H,010H,008H,0FFH,07DH,010H,048H
 DB 0FEH,048H,092H,048H,0FEH,048H,092H,048H,0FEH,048H
 DB 010H,048H,0FEH,048H,010H,044H,0FFH,031H,000H,000H



LIMIT_STR:
 DB 2
;­­
 DB 000H,010H,0BEH,03FH,092H,010H,092H,01FH,08AH,010H
 DB 092H,01FH,0A2H,020H,0A2H,011H,0A2H,00AH,096H,004H
 DB 08AH,008H,082H,072H,082H,021H,082H,000H,000H,000H
;¨î
 DB 020H,040H,024H,040H,0FCH,049H,024H,048H,022H,048H
 DB 0FFH,04BH,020H,048H,0FCH,049H,024H,049H,024H,041H
 DB 064H,041H,0A4H,040H,020H,050H,020H,020H,000H,000H


TITLE_STR:
 DB 7
;[c¤
 DB 080H,000H,080H,000H,080H,020H,0FEH,07FH,082H,020H
 DB 082H,020H,082H,020H,0FEH,03FH,082H,020H,080H,000H
 DB 080H,000H,080H,000H,080H,000H,080H,000H,000H,000H
;%[cs
 DB 080H,000H,080H,000H,080H,000H,080H,000H,080H,000H
 DB 082H,020H,082H,020H,082H,020H,082H,020H,082H,020H
 DB 082H,020H,082H,020H,0FEH,03FH,002H,020H,000H,000H
;%[cì
 DB 020H,008H,070H,008H,01FH,009H,010H,00AH,07FH,009H
 DB 010H,00AH,038H,008H,058H,078H,094H,00FH,014H,008H
 DB 012H,008H,011H,008H,010H,008H,010H,008H,000H,000H
;%[cÇ
 DB 010H,000H,048H,01DH,086H,010H,05CH,01DH,044H,011H
 DB 09CH,01CH,044H,011H,0FFH,07FH,001H,040H,0F1H,047H
 DB 000H,001H,0FCH,01FH,000H,002H,0C0H,001H,000H,000H
;%[cã
 DB 010H,010H,0BFH,03FH,008H,011H,004H,011H,004H,011H
 DB 03EH,011H,0E5H,07FH,024H,011H,024H,011H,0A4H,010H
 DB 0BCH,010H,044H,010H,020H,010H,000H,010H,000H,000H
;%[cs
 DB 040H,000H,080H,020H,0FEH,07FH,002H,020H,011H,014H
 DB 028H,008H,024H,030H,020H,002H,0FCH,007H,020H,002H
 DB 010H,042H,010H,042H,008H,042H,006H,07CH,000H,000H
;%[c|
 DB 01FH,001H,011H,002H,0E9H,07FH,025H,040H,005H,020H
 DB 0C9H,01FH,009H,000H,0E9H,03FH,00BH,005H,005H,005H
 DB 081H,044H,081H,044H,041H,044H,031H,078H,000H,000H
;%[c|
 DB 0F8H,080H,088H,040H,097H,0FEH,0A4H,002H,0A0H,004H
 DB 093H,0F8H,090H,000H,097H,0FCH,0D0H,0A0H,0A0H,0A0H
 DB 081H,022H,081H,022H,082H,022H,08CH,01EH,000H,000H


























































































































































 DB 8
;°T
 DB 004H,000H,088H,01FH,03FH,011H,000H,011H,01EH,011H
 DB 000H,011H,0DEH,01FH,000H,011H,01EH,011H,012H,011H
 DB 012H,011H,012H,051H,01EH,051H,012H,071H,000H,000H
;¤O
 DB 040H,000H,040H,000H,040H,020H,0FFH,07FH,040H,020H
 DB 040H,020H,040H,020H,040H,020H,020H,020H,020H,020H
 DB 010H,020H,008H,022H,004H,014H,003H,008H,000H,000H
;¬ì
 DB 020H,008H,070H,008H,01FH,009H,010H,00AH,07FH,009H
 DB 010H,00AH,038H,008H,058H,078H,094H,00FH,014H,008H
 DB 012H,008H,011H,008H,010H,008H,010H,008H,000H,000H
;§Þ
 DB 008H,002H,008H,012H,0C8H,03FH,03FH,002H,008H,002H
 DB 0C8H,01FH,058H,010H,08CH,008H,08BH,008H,008H,005H
 DB 008H,002H,008H,00DH,08AH,070H,064H,020H,000H,000H
;¦³
 DB 040H,000H,040H,020H,0FFH,07FH,020H,000H,020H,008H
 DB 0F0H,01FH,018H,008H,0F4H,00FH,012H,008H,0F0H,00FH
 DB 010H,008H,010H,008H,010H,00AH,008H,004H,000H,000H
;­­
 DB 000H,010H,0BEH,03FH,092H,010H,092H,01FH,08AH,010H
 DB 092H,01FH,0A2H,020H,0A2H,011H,0A2H,00AH,096H,004H
 DB 08AH,008H,082H,072H,082H,021H,082H,000H,000H,000H
;¤½
 DB 000H,003H,020H,001H,020H,002H,010H,002H,010H,004H
 DB 008H,008H,084H,070H,083H,020H,040H,000H,020H,000H
 DB 010H,002H,008H,004H,0FCH,00FH,008H,008H,000H,000H
;¥q
 DB 0FFH,07FH,000H,040H,000H,042H,0FEH,047H,000H,040H
 DB 000H,041H,0FCH,043H,004H,041H,004H,041H,004H,041H
 DB 0FCH,041H,004H,045H,000H,028H,000H,010H,000H,000H



WALT_STR:
 DB 3
;¥\
 DB 000H,001H,010H,001H,03FH,001H,008H,021H,0E8H,07FH
 DB 008H,021H,008H,021H,008H,021H,0B8H,020H,08FH,020H
 DB 082H,020H,040H,022H,020H,014H,010H,008H,000H,000H
;²v
 DB 040H,000H,0FEH,03FH,080H,000H,042H,022H,0E4H,011H
 DB 088H,008H,044H,012H,0F2H,027H,080H,004H,080H,020H
 DB 0FFH,07FH,080H,000H,080H,000H,080H,000H,000H,000H
;ªí
 DB 080H,000H,0FEH,03FH,080H,000H,0FCH,01FH,080H,000H
 DB 080H,020H,0FFH,07FH,0C0H,008H,020H,005H,030H,002H
 DB 02CH,00CH,023H,071H,0A0H,020H,070H,000H,000H,000H


CURRENT_STR:
 DB 2
;¹q
 DB 0FFH,07FH,080H,000H,0FEH,07FH,08AH,048H,091H,024H
 DB 088H,008H,080H,000H,0FCH,01FH,084H,010H,0FCH,01FH
 DB 084H,010H,0FCH,01FH,080H,000H,000H,03FH,000H,000H
;¬y
 DB 000H,004H,002H,022H,0ECH,07FH,008H,001H,081H,008H
 DB 046H,010H,0E4H,03FH,010H,020H,048H,012H,048H,012H
 DB 046H,012H,044H,012H,024H,012H,014H,072H,000H,000H


LCHSTR_TBL:
;%[cT  ;1
 DB 000H,020H,0FFH,07FH,041H,020H,0FDH,02FH,041H,020H
 DB 041H,020H,0F9H,027H,009H,024H,009H,024H,0F9H,027H
 DB 009H,024H,001H,020H,0FFH,03FH,001H,020H,000H,000H
;%[cw  ;2
 DB 040H,000H,080H,020H,0FEH,07FH,002H,020H,001H,010H
 DB 0FCH,00FH,080H,000H,088H,000H,088H,008H,088H,01FH
 DB 088H,000H,094H,000H,0A2H,000H,0C1H,07FH,000H,000H
;%[cß  ;3
 DB 010H,018H,0BEH,007H,092H,000H,092H,020H,092H,01EH
 DB 09EH,002H,092H,002H,092H,022H,09EH,016H,092H,00AH
 DB 092H,012H,092H,062H,051H,04AH,008H,007H,000H,000H
;%[ci  ;4
 DB 002H,002H,00CH,022H,0E8H,07FH,020H,022H,023H,012H
 DB 0E4H,01FH,0A8H,010H,0A8H,008H,026H,009H,024H,005H
 DB 014H,002H,014H,00DH,08CH,070H,064H,020H,000H,000H
;%[ci  ;5
 DB 000H,020H,0FFH,07FH,000H,010H,000H,010H,0F8H,011H
 DB 008H,011H,008H,011H,008H,011H,0F8H,011H,008H,011H
 DB 000H,010H,000H,010H,000H,00AH,000H,004H,000H,000H
;%[cÕ  ;6
 DB 0C2H,07FH,044H,044H,05FH,044H,040H,05FH,05FH,044H
 DB 040H,05FH,05FH,040H,040H,05FH,05FH,051H,051H,051H
 DB 051H,05FH,051H,040H,05FH,050H,031H,020H,000H,000H
;%[c{  ;7
 DB 010H,020H,0B8H,07FH,08FH,020H,088H,020H,0BFH,03FH
 DB 008H,000H,01CH,020H,0ACH,01FH,00AH,004H,089H,03FH
 DB 008H,004H,008H,004H,0C8H,07FH,008H,000H,000H,000H
;%[c¡  ;8
 DB 000H,001H,000H,005H,000H,009H,000H,021H,0FFH,07FH
 DB 000H,001H,07CH,001H,010H,001H,010H,002H,010H,004H
 DB 0F0H,044H,00EH,048H,004H,050H,000H,020H,000H,000H
;%[cé  ;9
 DB 004H,00EH,01FH,011H,084H,020H,05FH,05FH,015H,000H
 DB 0DFH,023H,055H,02AH,0DFH,02BH,044H,02AH,0DFH,02BH
 DB 044H,02AH,044H,022H,044H,02AH,024H,011H,000H,000H
;%[cX  ;10
 DB 080H,000H,080H,000H,084H,010H,084H,010H,084H,010H
 DB 0FCH,01FH,084H,010H,080H,000H,082H,020H,082H,020H
 DB 082H,020H,082H,020H,0FEH,03FH,002H,020H,000H,000H
;%[ct  ;11
 DB 000H,006H,0FEH,001H,020H,000H,010H,002H,0FCH,001H
 DB 080H,000H,060H,004H,018H,008H,0FCH,01FH,080H,000H
 DB 088H,008H,084H,010H,082H,010H,080H,000H,000H,000H
;%[cÎ  ;12
 DB 004H,004H,004H,004H,0C2H,07FH,011H,002H,01FH,021H
 DB 084H,03FH,002H,040H,011H,009H,01FH,009H,004H,009H
 DB 015H,009H,015H,049H,095H,048H,044H,078H,000H,000H
;%[cJ  ;13
 DB 020H,000H,040H,000H,080H,000H,080H,000H,040H,001H
 DB 040H,001H,020H,002H,020H,002H,010H,004H,010H,004H
 DB 008H,008H,004H,008H,002H,070H,001H,020H,000H,000H
;%[c»  ;14
 DB 080H,000H,080H,000H,080H,010H,0FEH,03FH,0A0H,002H
 DB 0A0H,002H,0A0H,002H,090H,004H,090H,004H,088H,008H
 DB 0F4H,077H,083H,020H,080H,000H,080H,000H,000H,000H
;%[c÷  ;15
 DB 084H,012H,044H,012H,024H,00BH,0E4H,03EH,05FH,012H
 DB 0A4H,02AH,0E4H,03FH,004H,022H,0EEH,07FH,055H,022H
 DB 044H,014H,0A4H,008H,014H,055H,004H,062H,000H,000H
;%[cæ  ;16
 DB 008H,010H,0C8H,03FH,004H,000H,012H,000H,010H,020H
 DB 0E8H,07FH,00CH,008H,00AH,008H,009H,008H,008H,008H
 DB 008H,008H,008H,008H,008H,00AH,008H,004H,000H,000H
;%[cÞ
 DB 008H,002H,0F8H,03EH,014H,009H,0A2H,010H,0FEH,07FH
 DB 002H,040H,0F9H,027H,008H,004H,0F8H,007H,008H,000H
 DB 0F8H,00FH,008H,008H,0F8H,00FH,008H,000H,000H,000H
;%[co
 DB 03EH,03FH,020H,002H,012H,074H,00CH,008H,074H,01FH
 DB 042H,029H,041H,049H,07CH,039H,004H,000H,07CH,01FH
 DB 040H,011H,040H,00AH,044H,004H,038H,01BH,000H,000H
;%[cg
 DB 008H,010H,07CH,010H,044H,010H,07CH,07FH,044H,010H
 DB 07CH,010H,044H,011H,044H,012H,07FH,012H,050H,010H
 DB 048H,010H,044H,010H,053H,014H,020H,008H,000H,000H
;%[cÏ
 DB 000H,010H,0FCH,03FH,004H,000H,004H,000H,0FCH,01FH
 DB 024H,010H,044H,008H,044H,004H,084H,002H,004H,001H
 DB 082H,002H,042H,00CH,021H,070H,018H,020H,000H,000H
;%[cV
 DB 040H,000H,020H,000H,010H,020H,0FEH,07FH,002H,020H
 DB 002H,022H,0E2H,027H,022H,022H,022H,022H,0E2H,023H
 DB 022H,022H,002H,020H,002H,028H,002H,010H,000H,000H
  END


