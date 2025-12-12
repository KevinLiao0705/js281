TIME0_K         EQU -1000
TIME_BASE_K     EQU 250







AD7506_A1       REG P2.0
AD7506_A2       REG P2.1
AD7506_A3       REG P2.2
AD7506_A4       REG P2.3
A0574           REG P2.4
RC574           REG P2.5






;TXDATA PAC
;ID       1   BYTE  = 38H     ;COMMAND
;OUTPUT   3   BYTE
;INPUT    9   BYTE
;TIMER    5*2
;CHKSUM   2   BYTE
;TOTAL    25  BYTE

;ID       1   BYTE  = 49H     ;COMMAND
;ADINPUT  40  BYTE
;CHKSUM   2   BYTE
;TOTAL    43  BYTE

;ID       1   BYTE  = 97H     ;COMMAND
;ADSET1   80  BYTE
;CHKSUM   2   BYTE
;TOTAL    83  BYTE









ADBUF0                  EQU 18H
ADBUF1                  EQU 19H
ADBUF2                  EQU 1AH
ADBUF3                  EQU 1BH
ADBUF4                  EQU 1CH
ADBUF5                  EQU 1DH
ADBUF6                  EQU 1EH
ADBUF7                  EQU 1FH






RXDATA_ADR      EQU 7FH
;;;;;;;;;;;;;;;;;;;;;;;;;
RXID		EQU 7FH
OUTPUT0_ADR     EQU 80H
OUTPUT1_ADR     EQU 81H
OUTPUT2_ADR     EQU 82H
INPUT0_ADR      EQU 83H
INPUT1_ADR      EQU 84H
INPUT2_ADR      EQU 85H
INPUT3_ADR      EQU 86H
INPUT4_ADR      EQU 87H
INPUT5_ADR      EQU 88H
INPUT6_ADR      EQU 89H
INPUT7_ADR      EQU 8AH
INPUT8_ADR      EQU 8BH
LEDFLAG0_ADR    EQU 8CH
LEDFLAG1_ADR    EQU 8DH
;IMER0_ADR      EQU 8EH
;IMER1_ADR      EQU 8FH
;;;;;;;;;;;;;;;;;;;;;;;;;
;XAD0_ADR       EQU 90H ;
;XAD1_ADR       EQU 91H ;
;XAD2_ADR       EQU 92H ;
;XAD3_ADR       EQU 93H ;
;XAD0_ADR       EQU 94H ;
;XAD1_ADR       EQU 95H ;
;XAD2_ADR       EQU 96H ;
;XAD3_ADR       EQU 97H ;
NC0_ADR         EQU 98H
NC1_ADR         EQU 99H
NC2_ADR         EQU 9AH
NC3_ADR         EQU 9BH
NC4_ADR         EQU 9CH
NC5_ADR         EQU 9DH
NC6_ADR         EQU 9EH
NC7_ADR         EQU 9FH
;;;;;;;;;;;;;;;;;;;;;;;
ADCV0		EQU A0H
ADCS0           EQU B0H











TXDATA_ADDR	EQU 00H

MYAD0_ADDR      EQU 00H    ;SEG1   BEAM VOLTAGE         ;48
MYAD1_ADDR      EQU 02H    ;SEG2   COLL VOLTAGE
MYAD2_ADDR      EQU 04H    ;SEG3   PEAK BEAM CURRENT
MYAD3_ADDR      EQU 06H    ;SEG4   PEAK BODY CURRENT
MYAD4_ADDR      EQU 08H    ;SEG5   REG VOLTAGE
MYAD5_ADDR      EQU 0AH    ;SEG6   HIPS INVERTER VOLTAGE
MYAD6_ADDR      EQU 0CH    ;SEG7   SOLENOID VOTAGE
MYAD7_ADDR      EQU 0EH    ;SEG8   VAC-ION VOLTAGE
MYAD8_ADDR      EQU 10H    ;SEG9   HVPS INVERTER CURRENT
MYAD9_ADDR      EQU 12H    ;SEG10  SOLENOID CURRENT
MYAD10_ADDR     EQU 14H    ;SEG11  VAC-ION CURRENT
MYAD11_ADDR     EQU 16H
MYAD12_ADDR     EQU 18H
MYAD13_ADDR     EQU 1AH
MYAD14_ADDR     EQU 1CH
MYAD15_ADDR     EQU 1EH






;;;;;;;;;;;;;;;;;;;;;;;;;;;;
LED             REG P1.0
EESWP           REG P1.1
EESCL           REG P1.2
EESDA           REG P1.3
JA4             REG P1.4
JA2             REG P1.5
JA3             REG P1.6
ADCE            REG P1.7

RX232_P         REG P3.0 ;RXD             ;10
TX232_P         REG P3.1 ;TXD  ; <------  ;11
ADACS           REG P3.2 ;INT0            ;12
JA1             REG P3.3 ;INT1            ;13
;               REG P3.4 ;T0   ;<-------  ;14
;               REG P3.5 ;T1              ;15
;CLX            REG P3.6 ;WR              ;16
;DA             REG P3.7 ;RD              ;17





;FLAGA           EQU 20H
TX232_F          REG 20H.0
RXDATA_F         REG 20H.1
;F2              REG 20H.2
;POWERON_F       REG 20H.3
;BUF_F           REG 20H.4
;POWEROFF_F      REG 20H.5
;PROC_F          REG 20H.6
;PUSH_F          REG 20H.7

;FLAGB           EQU 21H
;SAMPOVER_F      REG 21H.0
;PROC1_F         REG 21H.1
;2              REG 21H.2
;OWERON_F       REG 21H.3
;UF_F           REG 21H.4
;OWEROFF_F      REG 21H.5
;ROC_F          REG 21H.6
;ROC_F          REG 21H.7

FLAGA           EQU 20H
FLAGB           EQU 21H
;UF0            EQU 22H
;UF1            EQU 23H
;UF2            EQU 24H
;UF3            EQU 25H
;PCI            EQU 26H
;PLB            EQU 27H
;PHB            EQU 28H
;EYF            EQU 29H
;INDEX10        EQU 2AH
;INDEX11        EQU 2BH
;INDEX12        EQU 2CH
;INDEX30        EQU 2DH
;INDEX31        EQU 2EH
;INDEX32        EQU 2FH

TIME_BASE        EQU 30H
PUSH_BUT         EQU 31H
TX232_CNT        EQU 32H
AD_CNT           EQU 33H
EEADR0           EQU 34H
EEADR1           EQU 35H
RXTIME0          EQU 36H
RXTIME1          EQU 37H
CHKSUM0          EQU 38H
CHKSUM1          EQU 39H
LED_CNT          EQU 3AH
RXDATA_BIT       EQU 3BH
RXDATA_TIM       EQU 3CH
TXCOM_BIT        EQU 3DH
RXDATA_BYTE      EQU 3EH
TX232_PA         EQU 3FH


TESTB            EQU 40H
SETB0            EQU 41H
SETB1            EQU 42H
SETB2            EQU 43H
TXBYTE_CNT       EQU 44H
RXDATA_MOD       EQU 45H
TX232_TIM        EQU 46H
SETB3            EQU 47H
TX232_PB         EQU 48H
;ADFLAG3         EQU 49H
;CB_TRIG_CNT     EQU 4AH
;ERROUT0         EQU 4BH
;ERROUT1         EQU 4CH
;RXTIME0         EQU 4DH
;RXTIME1         EQU 4EH
;LED_CNT         EQU 4FH



PUSH_STACK_K    EQU 60H
	.SYMBOLS
	ORG 00H
	JMP START
	ORG 0BH
	JMP TIME0_PRG
	ORG 13H
	JMP INT1_PRG
	NOP
	NOP
	NOP
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TIME0_PRG:                              ;;
	PUSH ACC                        ;;
	PUSH PSW                        ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV TL0,#<TIME0_K               ;;3
	MOV TH0,#>TIME0_K               ;;
	INC TX232_TIM
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	INC RXDATA_TIM                  ;;
	MOV A,RXDATA_TIM                ;;
	CLR C                           ;;
	SUBB A,#8                       ;;
	JC $+8                          ;;
	MOV RXDATA_BIT,#0               ;;
	MOV RXDATA_BYTE,#0              ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	INC TIME_BASE                   ;;
	MOV A,TIME_BASE                 ;;
	CLR C                           ;;
	SUBB A,#TIME_BASE_K             ;;
	JC TIME0_END                    ;;
	MOV TIME_BASE,#0                ;;
TIME0_END:                              ;;
	POP PSW                         ;;
	POP ACC                         ;;
	RETI                            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INT1_PRG:                               ;;
	PUSH ACC                        ;;
	PUSH PSW                        ;;
	PUSH B                          ;;
	PUSH 0                          ;;
	SETB JA3                        ;;
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	NOP
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV RXDATA_TIM,#0               ;;
	JB RXDATA_F,INT1_END            ;;
	MOV A,RXDATA_BYTE		;;
	ADD A,#RXDATA_ADR               ;;
	MOV R0,A                        ;;
	MOV A,RXDATA_BIT                ;;
	CALL BIT_TRANS                  ;;
	JB JA3,INT1_PRG1                ;;
INT1_PRG0:                              ;;
	CPL A                           ;;
	ANL A,@R0                       ;;
	MOV @R0,A                       ;;
	JMP INT1_PRG2                   ;;
INT1_PRG1:                              ;;
	ORL A,@R0                       ;;
	MOV @R0,A                       ;;
INT1_PRG2:                              ;;
	INC RXDATA_BIT                  ;;
	MOV A,RXDATA_BIT                ;;
	CLR C                           ;;
	SUBB A,#8                       ;;
	JC INT1_END                     ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV RXDATA_BIT,#0		;;
	INC RXDATA_BYTE			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,#66                       ;;
	XRL A,RXDATA_BYTE               ;;
	JNZ INT1_END                    ;;
;	CPL LED
	SETB RXDATA_F                   ;;
INT1_END:                               ;;
	POP 0                           ;;
	POP B                           ;;
	POP PSW                         ;;
	POP ACC                         ;;
	RETI                            ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

TEST:
	MOV R7,#250
	MOV DPTR,#0
TEST1:
	MOV A,TESTB
	MOVX @DPTR,A
	INC DPTR
	INC TESTB
	INC R0
	DJNZ R7,TEST1
	RET



START:
	CALL NOPP3
	NOP
	NOP
	CALL NOPP2
  DB 43H,8EH,03H
  DB 43H,C4H,01H

	MOV SP,#PUSH_STACK_K
	CALL DLY01S
	MOV IE,#00000110B
	MOV IP,#00000100B
	MOV TCON,#00000100B
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;	MOV 0F6,#87H
;	MOV 0F6,#59H
;	ORL 0BF,#10H
;	MOV 0F6,#00H

; DB 	75H,F6H,87H
; DB 	75H,F6H,59H
; DB 	43H,BFH,10H
; DB 	75H,F6H,00H
; DB 	43H,C4H,01H

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL INIT_RS232
	MOV TX232_CNT,#255
	MOV AD_CNT,#255
	MOV RXDATA_BIT,#0
	MOV TXBYTE_CNT,#0
	MOV TX232_PB,#0
	MOV TX232_PA,#0
	CLR RXDATA_F
	CLR JA4
	SETB EA
	SETB TR0
	MOV R7,#0
	MOV R0,#80H
INITTX_DATA:
	MOV A,#0
	MOV @R0,A
	INC R0
	INC R7
	MOV A,R7
	CLR C
	SUBB A,#80
	JC INITTX_DATA
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN:                           ;;
	CALL RXDATA_PRG         ;;
	CALL TXCOM_PRG          ;;
	CALL ADFILT             ;;
	CALL RX232_PRG          ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,TX232_TIM         ;;
	CLR C                   ;;
	SUBB A,#3               ;;
	JC MAIN                 ;;
	MOV TX232_TIM,#0        ;;
	CALL TX232		;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	INC LED_CNT             ;;
	MOV A,LED_CNT           ;;
	CLR C                   ;;
	SUBB A,#100             ;;
	JC MAIN                 ;;
;	CPL LED                 ;;
	MOV LED_CNT,#0          ;;
	JMP MAIN                ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;




;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TXCOM_PRG:                      ;;
	MOV A,TXBYTE_CNT        ;;
	JNZ $+3                 ;;
	RET                     ;;
	CALL DLYMS		;;
	INC TXCOM_BIT           ;;
	MOV A,TXCOM_BIT         ;;
	CLR C                   ;;
	SUBB A,#24              ;;
	JC TXCOM_PRG1           ;;
	MOV TXCOM_BIT,#0        ;;
	DEC TXBYTE_CNT          ;;
	MOV A,TXBYTE_CNT	;;
	JNZ $+3                 ;;
	RET                     ;;
	MOV SETB0,SETB1         ;;
	MOV SETB1,SETB2         ;;
	MOV SETB2,SETB3         ;;
TXCOM_PRG1:                     ;;
	MOV A,TXCOM_BIT         ;;
	CLR C                   ;;
	SUBB A,#8               ;;
	JC $+3                  ;;
	RET                     ;;
	SETB JA4                ;;
	CALL DLYMS		;;
	MOV A,TXCOM_BIT         ;;
	CALL BIT_TRANS          ;;
	ANL A,SETB0             ;;
	JNZ $+4                 ;;
	CLR JA2                 ;;
	JZ $+4                  ;;
	SETB JA2                ;;
	NOP                     ;;
	CLR JA4                 ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



NOPP3:
	NOP
	RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RXDATA_PRG:                     ;;
	JB RXDATA_F,$+4         ;;
	RET                     ;;
	MOV R0,#RXDATA_ADR      ;;
	MOV A,@R0               ;;
	CJNE A,#38H,$+8         ;;
	MOV RXDATA_MOD,#0       ;;
	SJMP RXDATA_PRG0        ;;

	CJNE A,#49H,$+8         ;;
	MOV RXDATA_MOD,#1       ;;
	SJMP RXDATA_PRG0        ;;

	CJNE A,#5AH,$+8         ;;
	MOV RXDATA_MOD,#2       ;;
	SJMP RXDATA_PRG0        ;;

	CJNE A,#6BH,$+8         ;;
	MOV RXDATA_MOD,#3       ;;
	SJMP RXDATA_PRG0        ;;

	CJNE A,#7CH,$+8         ;;
	MOV RXDATA_MOD,#4       ;;
	SJMP RXDATA_PRG0        ;;

	CJNE A,#8DH,$+8         ;;
	MOV RXDATA_MOD,#5       ;;
	SJMP RXDATA_PRG0        ;;

	CJNE A,#9EH,$+8         ;;
	MOV RXDATA_MOD,#6       ;;
	SJMP RXDATA_PRG0        ;;

	CJNE A,#AFH,$+8         ;;
	MOV RXDATA_MOD,#7       ;;
	SJMP RXDATA_PRG0        ;;
RXDATA_ERR:                     ;;
	CLR RXDATA_F            ;;
	RET                     ;;
RXDATA_PRG0:                    ;;
	MOV B,#0                ;;
	MOV R0,#RXDATA_ADR      ;;
RXDATA_PRGA:                    ;;
	MOV A,@R0               ;;
	ADD A,B                 ;;
	MOV B,A                 ;;
	INC R0                  ;;
	MOV A,R0                ;;
	XRL A,#RXDATA_ADR+65    ;;
	JNZ RXDATA_PRGA         ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,B                 ;;
	XRL A,@R0               ;;
	JNZ RXDATA_ERR          ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	CPL LED                 ;;
	MOV R2,#32              ;;
	MOV R0,#RXDATA_ADR+1    ;;
	MOV DPL,#TXDATA_ADDR+32 ;;
	MOV DPH,#0              ;;
RXDATA_PRG01:                   ;;
	MOV A,@R0               ;;
	MOVX @DPTR,A            ;;
	INC R0                  ;;
	INC DPTR                ;;
	DJNZ R2,RXDATA_PRG01    ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,#32               ;;
	MOV B,RXDATA_MOD        ;;
	MUL AB                  ;;
	MOV DPTR,#TXDATA_ADDR+64;;
	CALL ADDDPTR_AB		;;
	MOV R2,#32              ;;
RXDATA_PRG02:                   ;;
	MOV A,@R0               ;;
	MOVX @DPTR,A            ;;
	INC R0                  ;;
	INC DPTR                ;;
	DJNZ R2,RXDATA_PRG02    ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV TX232_PB,RXDATA_MOD;;
	CLR RXDATA_F            ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;





;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232:                          ;;
	JB TI,$+4               ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232A:                         ;;
	INC TX232_CNT           ;;
	MOV A,TX232_CNT		;;
	CLR C                   ;;
	SUBB A,#99              ;;
	JC $+5                  ;;
	MOV TX232_CNT,#0        ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV A,TX232_CNT         ;;
	CJNE A,#0,TX232A1       ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
;	INC TESTB               ;;
;	CALL TEST               ;;
	MOV CHKSUM0,#0          ;;
	MOV CHKSUM1,#0          ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV TX232_PA,TX232_PB	;;
	MOV A,TX232_PA          ;;
	SWAP A                  ;;
	ADD A,TX232_PA          ;;
	ADD A,#38H              ;;38H,49H,5AH
	MOV B,A                 ;;
	SETB TX232_F            ;;
	JMP TX232_OUT           ;;
TX232A1:                        ;;
	CJNE A,#97,TX232A2      ;;
	MOV B,CHKSUM0           ;;
	JMP TX232_OUT           ;;
TX232A2:                        ;;
	CJNE A,#98,TX232A3      ;;
	MOV B,CHKSUM1           ;;
	MOV TX232_CNT,#255      ;;
	CLR TX232_F             ;;
	JMP TX232_OUT           ;;
TX232A3:                        ;;
	MOV A,TX232_CNT         ;;
	DEC A                   ;;
	MOV B,A			;;
	CLR C                   ;;
	SUBB A,#64              ;;
	JC TX232A4              ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOV DPTR,#TXDATA_ADDR   ;;
	MOV A,B                 ;;
	CALL ADDDPTR		;;
	MOV A,TX232_PA          ;;
	MOV B,#32               ;;
	MUL AB                  ;;
	CALL ADDDPTR_AB         ;;
	MOVX A,@DPTR            ;;
	MOV B,A                 ;;
	CALL ADD_CHKSUM         ;;
	JMP TX232_OUT           ;;
TX232A4:                        ;;
	MOV A,B                 ;;
	ADD A,#TXDATA_ADDR      ;;
	MOV DPL,A               ;;
	MOV DPH,#0              ;;
	MOVX A,@DPTR            ;;
	MOV B,A                 ;;
	CALL ADD_CHKSUM         ;;
	JMP TX232_OUT           ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232_OUT:                      ;;
	CLR TI                  ;;
	MOV A,TX232_CNT         ;;
	JNZ TX232_OUT1          ;;
	MOV A,B                 ;;
	MOV C,P                 ;;
	MOV TB8,C               ;;
	MOV SBUF,A              ;;
	RET                     ;;
TX232_OUT1:                     ;;
	MOV A,B                 ;;
	MOV C,P                 ;;
	CPL C                   ;;
	MOV TB8,C               ;;
	MOV SBUF,A              ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
ADD_CHKSUM:                     ;;
	ADD A,CHKSUM0           ;;
	MOV CHKSUM0,A           ;;
	CLR A                   ;;
	ADDC A,CHKSUM1          ;;
	MOV CHKSUM1,A           ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



TEST_TX232:
	MOV A,#51H
	CALL TX232_PRG
	CALL DLYMS
	JMP TEST_TX232




ADFILT:
	INC AD_CNT
	MOV A,AD_CNT
	CLR C
	SUBB A,#16
	JC $+5
	MOV AD_CNT,#0

	MOV A,P2
	ANL A,#0F0H
	ORL A,AD_CNT
	MOV P2,A

	CALL INPUTADA
	CALL INPUTADA
	MOV ADBUF0,R2
	MOV ADBUF1,R3
	CALL INPUTADA
	MOV ADBUF2,R2
	MOV ADBUF3,R3
	CALL INPUTADA
	MOV ADBUF4,R2
	MOV ADBUF5,R3
	CALL INPUTADA
	MOV ADBUF6,R2
	MOV ADBUF7,R3
ADFILT00:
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
	ADD A,#MYAD0_ADDR
	MOV R0,A
	MOV DPL,A
	MOV DPH,#0
	MOV A,R2
	MOVX @DPTR,A
	INC DPTR
	MOV A,R3
	MOVX @DPTR,A
	RET



























INPUTADA:
        CLR RC574
        CLR A0574
	CLR ADACS
        SETB ADCE
        SETB ADACS
        CLR ADCE
        PUSH 7
	MOV R7,#50
	DJNZ R7,$
	POP 7

	SETB RC574
	CLR A0574
	CLR ADACS
	SETB ADCE
	MOV A,P0
	CLR ADCE
	SETB ADACS
	SWAP A
	PUSH A
	ANL A,#0FH
	MOV R3,A
	POP A
	ANL A,#11110000B
	MOV R2,A

	SETB A0574
	CLR ADACS
	SETB ADCE
	MOV A,P0
	CLR ADCE
	SETB ADACS
	SWAP A
	ANL A,#00001111B
	ORL A,R2
	MOV R2,A
	RET



;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT_RS232:                     ;;
	CLR TR1                 ;;
	MOV TMOD,#00100001B     ;;
	MOV TH1,#0FDH           ;;
;;	MOV TH1,#-6             ;;
	CLR RI                  ;;
	SETB TI                 ;;
	SETB TR1                ;;
	MOV A,#00H              ;;
	ORL PCON,A              ;;
	MOV SCON,#11010000B     ;;
	SETB TI                 ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHKRSIN:                        ;;
	MOV R3,#100             ;;
CHKRSIN0:                       ;;
	CALL DLYMS              ;;
	JB RI,CHKRSIN1          ;;
	DJNZ R3,CHKRSIN0        ;;
	CLR C                   ;;
	RET                     ;;
CHKRSIN1:                       ;;
	CLR RI                  ;;
	SETB C                  ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

NOPP2:
	NOP
	RET
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_PRG:                      ;;
	JB RI,$+4               ;;
	RET                     ;;
	CLR RI                  ;;
	MOV A,TXBYTE_CNT        ;;
	JZ $+3                  ;;
	RET                     ;;
	MOV A,SBUF              ;;
	MOV SETB0,A             ;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;
	CJNE A,#1AH,RX232_PRG0  ;;
	CALL CHKRSIN            ;;
	JC $+3                  ;;
	RET                     ;;
	MOV SETB1,SBUF          ;;
	CALL CHKRSIN            ;;
	JC $+3                  ;;
	RET                     ;;
	MOV SETB2,SBUF          ;;
	CALL CHKRSIN            ;;
	JC $+3                  ;;
	RET                     ;;
	MOV SETB3,SBUF          ;;
	MOV TXCOM_BIT,#255      ;;
	MOV TXBYTE_CNT,#4       ;;
RX232_END:                      ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_PRG0:                     ;;
	CJNE A,#2BH,$+6         ;;
	LJMP RX232_PRG0A	;;
	CJNE A,#3CH,RX232_END   ;;
RX232_PRG0A:                     ;;
	CALL CHKRSIN            ;;
	JC $+3                  ;;
	RET                     ;;
	MOV A,SBUF              ;;
	MOV SETB1,A             ;;
	CJNE A,#38H,$+6         ;;POWER ON
	LJMP RX232_KEYIN        ;;
	CJNE A,#49H,$+6         ;;
	LJMP RX232_KEYIN        ;;POWER OFF
	CJNE A,#5AH,$+6         ;;
	LJMP RX232_KEYIN        ;;HV ON
	CJNE A,#6BH,$+6         ;;
	LJMP RX232_KEYIN        ;;HV OFF
	CJNE A,#7CH,$+6         ;;
	LJMP RX232_KEYIN        ;;PULSE ON
	CJNE A,#8DH,$+6         ;;
	LJMP RX232_KEYIN        ;;PULSE OFF
	CJNE A,#9EH,$+6         ;;
	LJMP RX232_KEYIN        ;;RESET
	CJNE A,#8EH,$+6         ;;
	LJMP RX232_KEYIN        ;;TIMER
	CJNE A,#27H,$+6         ;;
	LJMP RX232_KEYIN        ;;WINDOW_ARC
	CJNE A,#13H,$+6         ;;
	LJMP RX232_KEYIN        ;;TWT ARC
	ANL A,#11111000B        ;;
	JZ RX232_KEYIN          ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RX232_KEYIN:                    ;;
	MOV TXCOM_BIT,#255      ;;
	MOV TXBYTE_CNT,#2       ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;





;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RXDATA:                         ;;
	MOV RXTIME0,#0
	MOV RXTIME1,#0
RXDATA0:
	JB RI,RXDATA1           ;;
	MOV A,#1                ;;
	ADD A,RXTIME0           ;;
	MOV RXTIME0,A           ;;
	CLR A                   ;;
	ADD A,RXTIME1           ;;
	MOV RXTIME1,A           ;;
	CLR C                   ;;
	MOV A,RXTIME1           ;;
	SUBB A,#100             ;;
	JC RXDATA0              ;;
	CLR C                   ;;
	RET                     ;;
RXDATA1:                        ;;
	CLR RI                  ;;
	SETB C                  ;;
	RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
TX232_PRG:                      ;;
	MOV C,P                 ;;
	MOV TB8,C               ;;
	MOV SBUF,A              ;;
	JNB TI,$                ;;
        CLR TI                  ;;
        RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHKRAM:                                 ;;
	MOV DPTR,#0                     ;;
CHKRAM1:                                ;;
	MOV A,DPL                       ;;
	ADD A,DPH                       ;;
	MOVX @DPTR,A                    ;;
	INC DPTR                        ;;
	MOV A,DPH                       ;;
	XRL A,#80H                      ;;
	JNZ CHKRAM1                     ;;
	MOV DPTR,#0                     ;;
CHKRAM2:                                ;;
	MOV A,DPL                       ;;
	ADD A,DPH                       ;;
	MOV B,A                         ;;
	MOVX A,@DPTR                    ;;
	XRL A,B                         ;;
	JNZ CHKRAM_ERR                  ;;
	INC DPTR                        ;;
	MOV A,DPH                       ;;
	XRL A,#80H                      ;;
	JNZ CHKRAM2                     ;;
	SETB C                          ;;
	RET                             ;;
CHKRAM_ERR:                             ;;
	CLR C                           ;;
	RET                             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

BIT_TRANS:
        INC A
        MOVC A,@A+PC
        RET
        DB 00000001B
        DB 00000010B
        DB 00000100B
        DB 00001000B
        DB 00010000B
        DB 00100000B
        DB 01000000B
        DB 10000000B







ADDDPTR:
       ADD A,DPL
       MOV DPL,A
       CLR A
       ADDC A,DPH
       MOV DPH,A
       RET


ADDDPTR_AB:
       ADD A,DPL
       MOV DPL,A
       MOV A,B
       ADDC A,DPH
       MOV DPH,A
       RET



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
	;*****************
	NOP             ;;<M24
	NOP             ;;<M24
	NOP             ;;<M24
	NOP             ;;<M24
	;*****************;
	DJNZ R7,DLY2    ;;
	DJNZ R6,DLY1    ;;
	POP 7           ;;
	POP 6           ;;
	RET             ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;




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
        DJNZ R5,DLY01X_2  ;;
        DJNZ R6,DLY01X_1  ;;
        DJNZ R7,DLY01X_0  ;;
DLY01X_RET:               ;;
	RET               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BSTART:                        ;;
       SETB     EESDA          ;;
       CLR      EESCL          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       CLR      EESDA          ;;
       CLR      EESCL          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;6
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BSTOP:                         ;;
       CLR      EESDA          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       SETB     EESDA          ;;
       CLR      EESCL          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;7
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BITOUT1:                       ;;
       SETB     EESDA          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       CLR      EESCL          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;7
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
BITOUT0:                       ;;
       CLR      EESDA          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       CLR      EESCL          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;



;75
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EETX:                          ;;
       MOV R3,#8               ;;
EETXLP:                        ;;
       CLR     EESDA           ;;
       MOV A,R2                ;;
       JNB ACC.7,$+5           ;;
       SETB     EESDA          ;;
       SETB     EESCL          ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       NOP                     ;;
       CLR      EESCL          ;;
       MOV A,R2                ;;
       RL A                    ;;
       MOV R2,A                ;;
       DJNZ R3,EETXLP         ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EERX:                          ;;
       MOV R3,#8               ;;
       MOV R2,#0               ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
EERXLP:                        ;;
       SETB EESDA              ;;
       NOP                     ;;
       NOP                     ;;
       SETB     EESCL          ;;
       MOV A,R2                ;;
       RL A                    ;;
       JNB EESDA,$+5           ;;
       SETB ACC.0              ;;
       MOV R2,A                ;;
       CLR      EESCL          ;;
       DJNZ R3,EERXLP          ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;




;USE R2,R3
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
WBYTE:                         ;;
       PUSH A                  ;;
       CLR EESWP               ;;
       MOV R3,#100             ;;
       DJNZ R3,$               ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       CALL BSTART             ;;
       MOV R2,#10100000B       ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV R2,EEADR1           ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV R2,EEADR0           ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       POP A                   ;;
       MOV R2,A                ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       CALL BSTOP              ;;
       MOV R3,#15              ;;
WBYTE1:                        ;;
       MOV R2,#250             ;;
       DJNZ R2,$               ;;
       DJNZ R3,WBYTE1          ;;
       INC EEADR0              ;;
       MOV A,EEADR0            ;;
       JNZ $+4                 ;;
       INC EEADR1              ;;
       SETB EESWP              ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
RBYTE:                         ;;
       CALL BSTART             ;;
       MOV R2,#10100000B       ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV R2,EEADR1           ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       MOV R2,EEADR0           ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       CALL BSTART             ;;
       MOV R2,#10100001B       ;;
       CALL EETX               ;;
       CALL BITOUT0            ;;
       ;;;;;;;;;;;;;;;;;;;;;;;;;;
       CALL EERX               ;;
       CALL BITOUT1            ;;
       CALL BSTOP              ;;
       INC EEADR0              ;;
       MOV A,EEADR0            ;;
       JNZ $+4                 ;;
       INC EEADR1              ;;
       MOV A,R2                ;;
       RET                     ;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

