      LIST P=16C57,R=DEC
;;  DEVICE PIC16C57,HS_OSC,WDT_OFF,PROTECT_ON,20MhZ

DIRT		EQU		0
TCC			EQU		1
PC			EQU		2
PSW			EQU		3
FSR			EQU		4

PORTA		EQU		5
PORTB		EQU		6
PORTC		EQU		7

;PORTA
LED_1		EQU		0  ;0
LED_2		EQU		1  ;1  ;NORMAL HIGH ,LOW ERROR
LED_3		EQU		2  ;1
LED_4		EQU		3  ;0

;PORTB
SW_1		EQU		0
SW_2		EQU		1  ;1
SW_3		EQU		2  ;10
SW_4		EQU		3  ;10
;INP_CHK	EQU		4  ;0
PUS			EQU		5  ;0
REMOT		EQU		6  ;10
LOC			EQU		7  ;0

;PORTC
DT0			EQU		0  ;1
DT1			EQU		1  ;10
DT2			EQU		2  ;10
DT3			EQU		3  ;0
DT4			EQU		4  ;0
DT5			EQU		5  ;10
DT6			EQU		6  ;0
CHSEL		EQU		7  ;1

;PSW
C			EQU		0
Z			EQU		2
PP			EQU		2

;FLAGA
PUSH_F		EQU		0
KEYBO_F		EQU		1
MODE5H_F	EQU		2
MODE5L_F	EQU		3
MODE6H_F	EQU		4
MODE6L_F	EQU		5
MODE7H_F	EQU		6
MODE7L_F	EQU		7
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
FLAGA		EQU		08H
DUTY		EQU		09H
MODE		EQU		0AH
NOSW_CNT	EQU		0BH
MODE_CNT	EQU		0CH
KEY_BUF		EQU		0DH
R0			EQU		0EH
R1			EQU		0FH

SWTIME		EQU		10H
LED_CNT		EQU		11H
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
		ORG		0
		GOTO	INIT
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY_TBL						;;
	ADDWF	PC					;;
	GOTO	DUTY0				;;
	GOTO	DUTY1				;;
	GOTO	DUTY2				;;
	GOTO	DUTY3				;;
	GOTO	DUTY4				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE_TBL						;;根據抓到的MODE來跳轉什麼MODE
	ADDWF	PC					;;
	GOTO	MODE0				;;
	GOTO	MODE1				;;
	GOTO	MODE2				;;
	GOTO	MODE3				;;
	GOTO	MODE4				;;
	GOTO	MODE5				;;
	GOTO	MODE6				;;
	GOTO	MODE7				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CODE_TBL						;;
	ADDWF	PC					;;
	RETLW	0					;;
	RETLW	1					;;
	RETLW	2					;;
	RETLW	3					;;
	RETLW	4					;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;(W+1)US IN(20MHZ)
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DLYUX							;;
	MOVWF	R0					;;
DLYUX1							;;
	CLRWDT						;;
	NOP							;;
	DECFSZ	R0					;;
	GOTO	DLYUX1				;;
	NOP							;;
	RETLW	0					;;
;;(100X+1)uS					;;
DLY100X							;;
	MOVWF	R1					;;
DLY100X0						;;
	MOVLW	99					;;
	MOVWF	R0					;;
DLY100X1						;;
	CLRWDT						;;
	NOP							;;
	DECFSZ	R0					;;
	GOTO	DLY100X1			;;
	NOP							;;
	DECFSZ	R1					;;
	GOTO	DLY100X0			;;
	NOP							;;
	RETLW	0					;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CODEOUT							;;
	MOVF	DUTY,W				;;
	CALL	CODE_TBL			;;
	NOP							;;
	MOVWF	PORTC				;;
	MOVLW	8					;;
	CALL	DLYUX				;;
	NOP							;;
	NOP							;;
	RETLW	0					;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT                            ;;
	CLRWDT						;;清除看門狗
	MOVLW	00000000B			;;
	MOVWF	PORTA				;;設PORTA的值
	MOVLW	00000000B			;;
	TRIS	PORTA				;;設PORTA的IN  OUT
	MOVLW	00011111B			;;
	MOVWF	PORTB				;;
	MOVLW	00011111B			;;
	TRIS	PORTB				;;
	MOVLW	10000000B			;;
	MOVWF	PORTC				;;
	TRIS	PORTC				;;
	CLRF	FSR					;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	MOVLW	00001111B			;;
	OPTION						;;設定OPTION暫存器  1:128  使用WDT
	MOVLW	250					;;DELAY參數
	CALL	DLY100X				;;
INIT_RAM						;;
	CLRF	FLAGA				;;
	CLRF	MODE				;;
;	CLRF	COUNT				;;
	CLRF	MODE				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN							;;
	BSF		PSW,5				;;設為PAGE1(200H~3FFH)
	BCF		PSW,6				;;
	CALL	CHKSW				;;
	BCF		PSW,5				;;=1就回到PAGE0
	MOVF	MODE,W				;;
	GOTO	MODE_TBL			;;根據抓到的MODE來跳轉什麼MODE
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE0							;;一般都執行MODE0
	MOVLW	0					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE1							;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE2							;;
	MOVLW	2					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE3							;;
	MOVLW	3					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE4							;;
	MOVLW	4					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE5							;;
	MOVLW	15					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE5_0				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE5_0							;;
	MOVLW	16					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE5_1				;;
	INCF	MODE_CNT			;;
	MOVLW	2					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE5_1							;;
	MOVLW	26					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE5_2				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE5_2							;;
	MOVLW	27					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE5_3				;;
	INCF	MODE_CNT			;;
	MOVLW	4					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE5_3							;;
	MOVLW	40					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE5_4				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE5_4							;;
	MOVLW	41					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE5_5				;;
	INCF	MODE_CNT			;;
	MOVLW	3					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE5_5							;;
	MOVLW	83					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE5_6				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE5_6							;;
	MOVLW	84					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE_RET			;;
	CLRF	MODE_CNT			;;
	MOVLW	2					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE6							;;
	MOVLW	15					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE6_0				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE6_0							;;
	MOVLW	17					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE6_1				;;
	INCF	MODE_CNT			;;
	MOVLW	2					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE6_1							;;
	MOVLW	30					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE6_2				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE6_2							;;
	MOVLW	34					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE6_3				;;
	INCF	MODE_CNT			;;
	MOVLW	4					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE6_3							;;
	MOVLW	45					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE6_4				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE6_4							;;
	MOVLW	49					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE6_5				;;
	INCF	MODE_CNT			;;
	MOVLW	3					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE6_5							;;
	MOVLW	66					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE6_6				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE6_6							;;
	MOVLW	68					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE_RET			;;
	CLRF	MODE_CNT			;;
	MOVLW	2					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE7							;;
	MOVLW	2					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE7_0				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE7_0							;;
	MOVLW	10					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE7_1				;;
	INCF	MODE_CNT			;;
	MOVLW	2					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE7_1							;;
	MOVLW	13					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE7_2				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE7_2							;;
	MOVLW	25					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE7_3				;;
	INCF	MODE_CNT			;;
	MOVLW	4					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE7_3							;;
	MOVLW	30					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE7_4				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE7_4							;;
	MOVLW	40					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE7_5				;;
	INCF	MODE_CNT			;;
	MOVLW	3					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE7_5							;;
	MOVLW	48					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE7_6				;;
	INCF	MODE_CNT			;;
	MOVLW	1					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
MODE7_6							;;
	MOVLW	52					;;
	SUBWF	MODE_CNT,W			;;
	BTFSC	PSW,C				;;
	GOTO	MODE_RET			;;
	CLRF	MODE_CNT			;;
	MOVLW	2					;;
	MOVWF	DUTY				;;
	GOTO	DUTY_TBL			;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE_RET						;;
	CLRF	MODE_CNT			;;
	GOTO	MAIN				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY0							;;
	CALL	CODEOUT				;;
	BCF		PORTB,PUS			;;
	NOP							;;
	MOVLW	3					;;
	CALL	DLYUX				;;
	BCF		PORTB,PUS			;;
	MOVLW	4					;;
	CALL	DLY100X				;;
	MOVLW	39					;;
	CALL	DLYUX				;;
	MOVLW	9					;;
	ADDWF	SWTIME				;;
	BTFSC	PSW,C				;;
	BSF		FLAGA,KEYBO_F		;;
	NOP							;;
	GOTO	MAIN				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY1							;;H 4.6uS L 455.4uS A 460uS
	CALL	CODEOUT				;;12
	BSF		PORTB,PUS			;;
	NOP							;;
	MOVLW	3					;;
	CALL	DLYUX				;;
	BCF		PORTB,PUS			;;
	MOVLW	4					;;
	CALL	DLY100X				;;
	MOVLW	30					;;
	CALL	DLYUX				;;
	NOP							;;
	MOVLW	10					;;
	ADDWF	SWTIME				;;
	BTFSC	PSW,C				;;
	BSF		FLAGA,KEYBO_F		;;
	NOP							;;
	GOTO	MAIN				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY2							;;H 14.8 L 725.2  A 740
	CALL	CODEOUT				;;
	BSF		PORTB,PUS			;;
	MOVLW	13					;;
	CALL	DLYUX				;;
	NOP							;;
	NOP							;;
	BCF		PORTB,PUS			;;
	MOVLW	6					;;
	CALL	DLY100X				;;
	MOVLW	100					;;
	CALL	DLYUX				;;
	MOVLW	16					;;
	ADDWF	SWTIME				;;
	BTFSC	PSW,C				;;
	BSF		FLAGA,KEYBO_F		;;
	NOP							;;
	GOTO	MAIN				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY3							;;H 27.6 L 892.4  A920
	CALL	CODEOUT ;12			;;
	BSF		PORTB,PUS			;;
	MOVLW	26					;;
	CALL	DLYUX				;;
	NOP							;;
	BCF		PORTB,PUS			;;
	MOVLW	8					;;
	CALL	DLY100X				;;
	MOVLW	67					;;
	CALL	DLYUX				;;
	NOP							;;
	NOP							;;
	NOP							;;
	MOVLW	18					;;
	ADDWF	SWTIME				;;
	BTFSC	PSW,C				;;
	BSF		FLAGA,KEYBO_F		;;
	NOP							;;
	GOTO	MAIN				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY4							;;H 258 L 6192     A6450
	CALL	CODEOUT				;;
	BSF		PORTB,PUS			;;
	MOVLW	55					;;
	CALL	DLYUX				;;
	MOVLW	200					;;
	CALL	DLYUX				;;
	NOP							;;
	NOP							;;
	BCF		PORTB,PUS			;;
	MOVLW	61					;;
	CALL	DLY100X				;;
	MOVLW	71					;;
	CALL	DLYUX				;;
	NOP							;;
	NOP							;;
	NOP							;;
	NOP							;;
	MOVLW	130					;;
	ADDWF	SWTIME				;;
	BTFSC	PSW,C				;;
	BSF		FLAGA,KEYBO_F		;;
	NOP							;;
	GOTO	MAIN				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

	ORG		200H
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE_LED						;;決定哪個LED的燈亮
	ADDWF	PC					;;
	RETLW	0					;;0
	RETLW	1					;;1
	RETLW	2					;;2
	RETLW	4					;;3
	RETLW	8					;;4
	RETLW	3					;;5
	RETLW	6					;;6
	RETLW	12					;;7
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;20 STEP
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
CHKSW							;;
	BTFSC	FLAGA,KEYBO_F		;;如果KEYBO_F=1  跳到CHKSW0
	GOTO	CHKSW0				;;
	MOVLW	5					;;
	SUBWF	MODE,W				;;
	BTFSC	PSW,C				;;
	GOTO	CHKSW_MODE5			;;
	MOVF	MODE,W				;;=0  取MODE值到W
	CALL	MODE_LED			;;依照MODE抓值到PORTA點燈
	MOVWF	PORTA				;;
	GOTO	CHKSW_MODE_RET		;;
CHKSW_MODE5						;;
	MOVLW	5					;;
	XORWF	MODE,W				;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE6			;;
CHKSW_MODE5_H					;;
	BTFSS	FLAGA,MODE5H_F		;;
	GOTO	CHKSW_MODE5_L		;;
	INCF	LED_CNT				;;
	MOVLW	255					;;
	XORWF	LED_CNT,W			;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE_RET		;;
	CLRF	LED_CNT				;;
	BCF		FLAGA,MODE5H_F		;;
	BSF		FLAGA,MODE5L_F		;;
	MOVLW	1					;;
	CALL	MODE_LED			;;
	MOVWF	PORTA				;;
	GOTO	CHKSW_MODE_RET		;;
CHKSW_MODE5_L					;;
	BTFSS	FLAGA,MODE5L_F		;;
	GOTO	CHKSW_MODE5_H		;;
	INCF	LED_CNT				;;
	MOVLW	255					;;
	XORWF	LED_CNT,W			;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE_RET		;;
	CLRF	LED_CNT				;;
	BSF		FLAGA,MODE5H_F		;;
	BCF		FLAGA,MODE5L_F		;;
	MOVLW	2					;;
	CALL	MODE_LED			;;
	MOVWF	PORTA				;;
	GOTO	CHKSW_MODE_RET		;;
CHKSW_MODE6						;;
	MOVLW	6					;;
	XORWF	MODE,W				;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE7			;;
CHKSW_MODE6_H					;;
	BTFSS	FLAGA,MODE6H_F		;;
	GOTO	CHKSW_MODE6_L		;;
	INCF	LED_CNT				;;
	MOVLW	150					;;
	XORWF	LED_CNT,W			;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE_RET		;;
	CLRF	LED_CNT				;;
	BCF		FLAGA,MODE6H_F		;;
	BSF		FLAGA,MODE6L_F		;;
	MOVLW	2					;;
	CALL	MODE_LED			;;
	MOVWF	PORTA				;;
	GOTO	CHKSW_MODE_RET		;;
CHKSW_MODE6_L					;;
	BTFSS	FLAGA,MODE6L_F		;;
	GOTO	CHKSW_MODE6_H		;;
	INCF	LED_CNT				;;
	MOVLW	150					;;
	XORWF	LED_CNT,W			;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE_RET		;;
	CLRF	LED_CNT				;;
	BSF		FLAGA,MODE6H_F		;;
	BCF		FLAGA,MODE6L_F		;;
	MOVLW	3					;;
	CALL	MODE_LED			;;
	MOVWF	PORTA				;;
	GOTO	CHKSW_MODE_RET		;;
CHKSW_MODE7						;;
	MOVLW	7					;;
	XORWF	MODE,W				;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE_RETX		;;
CHKSW_MODE7_H					;;
	BTFSS	FLAGA,MODE7H_F		;;
	GOTO	CHKSW_MODE7_L		;;
	INCF	LED_CNT				;;
	MOVLW	50					;;
	XORWF	LED_CNT,W			;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE_RET		;;
	CLRF	LED_CNT				;;
	BCF		FLAGA,MODE7H_F		;;
	BSF		FLAGA,MODE7L_F		;;
	MOVLW	3					;;
	CALL	MODE_LED			;;
	MOVWF	PORTA				;;
	GOTO	CHKSW_MODE_RET		;;
CHKSW_MODE7_L					;;
	BTFSS	FLAGA,MODE7L_F		;;
	GOTO	CHKSW_MODE7_H		;;
	INCF	LED_CNT				;;
	MOVLW	50					;;
	XORWF	LED_CNT,W			;;
	BTFSS	PSW,Z				;;
	GOTO	CHKSW_MODE_RET		;;
	CLRF	LED_CNT				;;
	BSF		FLAGA,MODE7H_F		;;
	BCF		FLAGA,MODE7L_F		;;
	MOVLW	4					;;
	CALL	MODE_LED			;;
	MOVWF	PORTA				;;
	GOTO	CHKSW_MODE_RET		;;
CHKSW_MODE_RETX					;;
	CLRF	MODE				;;
CHKSW_MODE_RET					;;
	BTFSS	PORTC,CHSEL			;;檢查CHSEL來點REMOT跟LOC的燈
	BCF		PORTB,REMOT			;;
	BTFSC	PORTC,CHSEL			;;
	BSF		PORTB,REMOT			;;
	BTFSS	PORTC,CHSEL			;;
	BSF		PORTB,LOC			;;
	BTFSC	PORTC,CHSEL			;;
	BCF		PORTB,LOC			;;
	RETLW	0					;;
CHKSW0							;;
	BCF		FLAGA,KEYBO_F		;;把KEYBO_F清為0
	MOVF	PORTB,W				;;抓按鍵值來檢查
	XORLW	0FFH				;;
	ANDLW	0FH					;;
	MOVWF	R0					;;抓完的值丟到R0
	BTFSC	PSW,Z				;;檢查Z旗標0就跳到YESSW
	GOTO	NOSW				;;1就跳到NOSW
	MOVF	R0,W				;;
	XORWF	KEY_BUF,W			;;
	BTFSC	PSW,Z				;;
	GOTO	YESSW				;;
	MOVF	R0,W				;;
	MOVWF	KEY_BUF				;;
	RETLW	0					;;
YESSW							;;
	NOP							;;
	NOP							;;
	NOP							;;
	NOP							;;
	CLRF	NOSW_CNT			;;把"沒按鍵計數器"清為0(NOSW_CNT)
	BTFSC	FLAGA,PUSH_F		;;如果PUSH_F=0就把他設為1
	RETLW	0					;;=1就跳出(已經有按鍵正在處理)
	BSF		FLAGA,PUSH_F		;;
	MOVF	MODE,W				;;
	MOVWF	R1					;;把之前的MODE存入R1
	BTFSC	R0,0				;;檢查剛剛抓到的按鍵來決定MODE1~4
	MOVLW	1					;;
	BTFSC	R0,1				;;
	MOVLW	2					;;
	BTFSC	R0,2				;;
	MOVLW	3					;;
	BTFSC	R0,3				;;
	MOVLW	4					;;
	MOVWF	MODE				;;存新的MODE到MODE
CHK_MODE5						;;
	MOVLW	3					;;
	XORWF	R0,W				;;
	BTFSS	PSW,Z				;;
	GOTO	CHK_MODE6			;;
	MOVLW	5					;;
	MOVWF	MODE				;;
	BSF		FLAGA,MODE5H_F		;;
	CLRF	MODE_CNT			;;
	GOTO	CHK_MODE_RET		;;
CHK_MODE6						;;
	MOVLW	6					;;
	XORWF	R0,W				;;
	BTFSS	PSW,Z				;;
	GOTO	CHK_MODE7			;;
	MOVLW	6					;;
	MOVWF	MODE				;;
	BSF		FLAGA,MODE6H_F		;;
	CLRF	MODE_CNT			;;
	GOTO	CHK_MODE_RET		;;
CHK_MODE7						;;
	MOVLW	12					;;
	XORWF	R0,W				;;
	BTFSS	PSW,Z				;;
	GOTO	CHK_MODE_RET		;;
	MOVLW	7					;;
	MOVWF	MODE				;;
	BSF		FLAGA,MODE7H_F		;;
	CLRF	MODE_CNT			;;
	GOTO	CHK_MODE_RET		;;
CHK_MODE_RET					;;
	MOVF	MODE,W				;;
	XORWF	R1,W				;;跟之前的MODE作檢查(是不是一樣)
	BTFSC	PSW,Z				;;
	CLRF	MODE				;;MODE一樣就清除剛剛抓的MODE
	RETLW	0					;;
NOSW							;;
	INCF	NOSW_CNT			;;檢查按鍵25次以後
	MOVLW	5					;;如果都沒有按鍵被按下
	SUBWF	NOSW_CNT			;;會自動把PUSH_F清為0
	BTFSC	PSW,C				;;(也是防彈跳)
	BCF		FLAGA,PUSH_F		;;
	RETLW	0					;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


	ORG		7FFH
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	NOP
	NOP
	GOTO	INIT

	END
