;******************************************************************************

        .equ __24fj64ga004, 1 ;
        .include "p24fj64ga004.inc"


;ICD2 USE REGISTER OF 0x800-0x822
;..............................................................................

;..............................................................................
;Global Declarations:
;..............................................................................
    .global __reset          ;The label for the first line of code. 
;    .global __T1Interrupt    ;Declare Timer 1 ISR name global
;  	.global __T4Interrupt    ;Declare Timer 4 ISR name global
;	.global __CNInterrupt

;************************                
;..............................................................................
;Constants stored in Program space
;..............................................................................

        .section .CONST, code
        .palign 2                ;Align next word stored in Program space to an
                                 ;address that is a multiple of 2
 
;..............................................................................
;Uninitialized variables in Near data memory (Lower 8Kb of RAM)
;..............................................................................

          .section .nbss, bss, near

ICD2_USE:	.SPACE 128
R0:			.SPACE 2		;08D0
R1:			.SPACE 2
R2:			.SPACE 2
R3:			.SPACE 2
R4:			.SPACE 2
R5:			.SPACE 2
R6:			.SPACE 2
R7:			.SPACE 2
R8:			.SPACE 2
R9:			.SPACE 2

FLAGA:		.SPACE 2
NOKEY_CNT:	.SPACE 2
MODE:		.SPACE 2
SWTIME:		.SPACE 2
KEY_BUF:		.SPACE 2
KEY_DUB:		.SPACE 2
KEY_SAVE:	.SPACE 2
YESKEY_CNT:	.SPACE 2
MODE_CNT:	.SPACE 2
LED_CNT:		.SPACE 2
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
.EQU		SW1		,PORTA
.EQU		SW2		,PORTA
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
.EQU     SW3	 	,PORTB

.EQU		LED1		,LATB
.EQU		LED2		,LATB
.EQU		LED3		,LATB
.EQU		PWM		,LATB
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;LATA
.EQU		SW1_P		,0
.EQU		SW2_P		,1
;LATB
.EQU		SW3_P		,2
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;PORTB
.EQU		LED1_P		,3
.EQU		LED2_P		,4
.EQU		LED3_P		,5
.EQU		PWM_P		,6
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;SR 
.EQU		C			,0
.EQU		Z			,1
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;FLAGA
.EQU		PUSH_F		,0
.EQU		KEYBO_F		,1
.EQU		M3_0_F		,2
.EQU		M3_1_F		,3
.EQU		M4_0_F		,4
.EQU		M4_1_F		,5
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;..............................................................................
;Code Section in Program Memory
;..............................................................................

.text							;;Start of Code section
__reset:
	GOTO POWER_ON

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
POWER_ON:						;;
	MOV		#0x1E00,W15			;;Initalize the Stack Pointer
	MOV		#0x1FFE,W0			;;Initialize the Stack Pointer Limit Register
	MOV		W0,SPLIM				;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	CALL	INIT_IO				;;
	CALL	INIT_OSC				;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MAIN:							;;
	CALL	KEYBO				;;
	CALL	MODE_PRG				;;
	BRA		MAIN					;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE3:							;;
	CALL	MODE3_PRG			;;
	INC		MODE_CNT				;;
	MOV		MODE_CNT,W0			;;
	MOV		#76,W1				;;
	XOR		W0,W1,W0				;;
	BTSS	SR,#Z				;;
	BRA		MODE3_0				;;
	MOV		#0,W0				;;
	MOV		W0,MODE_CNT			;;
MODE3_0:							;;
	BTSS	FLAGA,#M3_0_F			;;
	BRA		MODE3_1				;;
	INC		LED_CNT				;;
	MOV		LED_CNT,W0			;;
	MOV		#200,W1				;;
	XOR		W0,W1,W0				;;
	BTSS	SR,#Z				;;
	BRA		MODE3_RET			;;
	MOV		#0,W0				;;
	MOV		W0,LED_CNT			;;
	BCLR	FLAGA,#M3_0_F			;;
	BSET	FLAGA,#M3_1_F			;;
								;;
	BCLR	LED1,#LED1_P			;;
	BSET	LED2,#LED2_P			;;
	BCLR	LED3,#LED3_P			;;
	BRA		MODE3_RET			;;
MODE3_1:							;;
	BTSS	FLAGA,#M3_1_F			;;
	BRA		MODE3_RET			;;
	INC		LED_CNT				;;
	MOV		LED_CNT,W0			;;
	MOV		#200,W1				;;
	XOR		W0,W1,W0				;;
	BTSS	SR,#Z				;;
	BRA		MODE3_RET			;;
	MOV		#0,W0				;;
	MOV		W0,LED_CNT			;;
	BSET	FLAGA,#M3_0_F			;;
	BCLR	FLAGA,#M3_1_F			;;
								;;
	BSET	LED1,#LED1_P			;;
	BCLR	LED2,#LED2_P			;;
	BCLR	LED3,#LED3_P			;;
MODE3_RET:						;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE3_PRG:						;;
	MOV		MODE_CNT,W0			;;
	BRA		W0					;;
	BRA		DUTY0				;;0
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY1				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;10
	BRA		DUTY1				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;20
	BRA		DUTY1				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY2				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;30
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY1				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;40
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY1				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;50
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY1				;;60
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY2				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY1				;;70
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE4:							;;
	CALL	MODE4_PRG			;;
	INC		MODE_CNT				;;
	MOV		MODE_CNT,W0			;;
	MOV		#44,W1				;;
	XOR		W0,W1,W0				;;
	BTSS	SR,#Z				;;
	BRA		MODE4_0				;;
	MOV		#0,W0				;;
	MOV		W0,MODE_CNT			;;
MODE4_0:							;;
	BTSS	FLAGA,#M4_0_F			;;
	BRA		MODE4_1				;;
	INC		LED_CNT				;;
	MOV		LED_CNT,W0			;;
	MOV		#100,W1				;;
	XOR		W0,W1,W0				;;
	BTSS	SR,#Z				;;
	BRA		MODE4_RET			;;
	MOV		#0,W0				;;
	MOV		W0,LED_CNT			;;
	BCLR	FLAGA,#M4_0_F			;;
	BSET	FLAGA,#M4_1_F			;;
								;;
	BCLR	LED1,#LED1_P			;;
	BCLR	LED2,#LED2_P			;;
	BSET	LED3,#LED3_P			;;
	BRA		MODE4_RET			;;
MODE4_1:							;;
	BTSS	FLAGA,#M4_1_F			;;
	BRA		MODE4_RET			;;
	INC		LED_CNT				;;
	MOV		LED_CNT,W0			;;
	MOV		#100,W1				;;
	XOR		W0,W1,W0				;;
	BTSS	SR,#Z				;;
	BRA		MODE4_RET			;;
	MOV		#0,W0				;;
	MOV		W0,LED_CNT			;;
	BSET	FLAGA,#M4_0_F			;;
	BCLR	FLAGA,#M4_1_F			;;
								;;
	BCLR	LED1,#LED1_P			;;
	BSET	LED2,#LED2_P			;;
	BCLR	LED3,#LED3_P			;;
MODE4_RET:						;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE4_PRG:						;;
	MOV		MODE_CNT,W0			;;
	BRA		W0					;;
	BRA		DUTY0				;;0
	BRA		DUTY2				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;10
	BRA		DUTY2				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;
	BRA		DUTY1				;;
	BRA		DUTY0				;;20
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;
	BRA		DUTY1				;;
	BRA		DUTY0				;;30
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;
	BRA		DUTY0				;;
	BRA		DUTY2				;;
	BRA		DUTY1				;;40
	BRA		DUTY2				;;
	BRA		DUTY0				;;
	BRA		DUTY0				;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
KEYBO:							;;
	BTSS	FLAGA,#KEYBO_F		;;
	BRA		KEYBO_RET			;;
	BCLR	FLAGA,#KEYBO_F		;;
	MOV		PORTA,W0				;;
	MOV		W0,R0				;;
	BCLR	R0,#2				;;
	BTSC	PORTB,#2				;;
	BSET	R0,#2				;;
	MOV		R0,W1				;;
	MOV		#0x0007,W0			;;
	XOR		W0,W1,W0				;;
	BTSC	SR,#Z				;;
	BRA		NOKEY				;;
	MOV		W0,KEY_BUF			;;
	MOV		KEY_DUB,W1			;;
	XOR		W0,W1,W0				;;
	BTSC	SR,#Z				;;
	BRA		YESKEY				;;
	MOV		KEY_BUF,W0			;;
	MOV		W0,KEY_DUB			;;
	BRA		KEYBO_RET			;;
YESKEY:							;;
	MOV		#0,W0				;;
	MOV		W0,NOKEY_CNT			;;
	INC		YESKEY_CNT			;;
	MOV		YESKEY_CNT,W0			;;
	SUB		#15,W0				;;
	BTSS	SR,#C				;;
	BRA		KEYBO_RET			;;
	BSET	FLAGA,#PUSH_F			;;
	MOV		KEY_DUB,W0			;;
	MOV		W0,KEY_SAVE			;;
	BRA		KEYBO_RET			;;
NOKEY:							;;
	INC		NOKEY_CNT			;;
	MOV		NOKEY_CNT,W0			;;
	SUB		#10,W0				;;
	BTSS	SR,#Z				;;
	BRA		KEYBO_RET			;;
	MOV		#11,W0				;;
	MOV		W0,NOKEY_CNT			;;
	BTSC	FLAGA,#PUSH_F			;;
	CALL	KEY_PRG				;;
	MOV		#0,W0				;;
	MOV		W0,YESKEY_CNT			;;
	BCLR	FLAGA,#PUSH_F			;;
	BRA		KEYBO_RET			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
KEY_PRG:							;;
	MOV		#0,W0				;;
	MOV		W0,SWTIME			;;
YESKEY3:							;;
	MOV		#3,W0				;;
	MOV		KEY_SAVE,W1			;;
	XOR		W0,W1,W0				;;
	BTSS	SR,#Z				;;
	BRA		YESKEY4				;;
	MOV		MODE,W0				;;
	MOV		#4,W1				;;
	XOR		W0,W1,W0				;;
	BTSC	SR,#Z				;;
	BRA		RESET_MODE			;;
	MOV		#4,W0				;;
	MOV		W0,MODE				;;
	MOV		#0,W0				;;
	MOV		W0,MODE_CNT			;;
	MOV		W0,LED_CNT			;;
	BSET	FLAGA,#M3_0_F			;;
	BSET	LED1,#LED1_P			;;
	BCLR	LED2,#LED2_P			;;
	BCLR	LED3,#LED3_P			;;
	BRA		KEYBO_RET			;;
YESKEY4:							;;
	MOV		#6,W0				;;
	MOV		KEY_SAVE,W1			;;
	XOR		W0,W1,W0				;;
	BTSS	SR,#Z				;;
	BRA		YESKEY0				;;
	MOV		MODE,W0				;;
	MOV		#5,W1				;;
	XOR		W0,W1,W0				;;
	BTSC	SR,#Z				;;
	BRA		RESET_MODE			;;
	MOV		#5,W0				;;
	MOV		W0,MODE				;;
	MOV		#0,W0				;;
	MOV		W0,MODE_CNT			;;
	MOV		W0,LED_CNT			;;
	BSET	FLAGA,#M4_0_F			;;
	BCLR	LED1,#LED1_P			;;
	BSET	LED2,#LED2_P			;;
	BCLR	LED3,#LED3_P			;;
	BRA		KEYBO_RET			;;
YESKEY0:							;;
	BTSS	KEY_SAVE,#0			;;
	BRA		YESKEY1				;;
	MOV		MODE,W0				;;
	MOV		#1,W1				;;
	XOR		W0,W1,W0				;;
	BTSC	SR,#Z				;;
	BRA		RESET_MODE			;;
	MOV		#1,W0				;;
	MOV		W0,MODE				;;
	BSET	LED1,#LED1_P			;;
	BCLR	LED2,#LED2_P			;;
	BCLR	LED3,#LED3_P			;;
	BRA		KEYBO_RET			;;
YESKEY1:							;;
	BTSS	KEY_SAVE,#1			;;
	BRA		YESKEY2				;;
	MOV		MODE,W0				;;
	MOV		#2,W1				;;
	XOR		W0,W1,W0				;;
	BTSC	SR,#Z				;;
	BRA		RESET_MODE			;;
	MOV		#2,W0				;;
	MOV		W0,MODE				;;
	BCLR	LED1,#LED1_P			;;
	BSET	LED2,#LED2_P			;;
	BCLR	LED3,#LED3_P			;;
	BRA		KEYBO_RET			;;
YESKEY2:							;;
	BTSS	KEY_SAVE,#2			;;
	BRA		YESKEY_0				;;
	MOV		MODE,W0				;;
	MOV		#3,W1				;;
	XOR		W0,W1,W0				;;
	BTSC	SR,#Z				;;
	BRA		RESET_MODE			;;
	MOV		#3,W0				;;
	MOV		W0,MODE				;;
	BCLR	LED1,#LED1_P			;;
	BCLR	LED2,#LED2_P			;;
	BSET	LED3,#LED3_P			;;
	BRA		KEYBO_RET			;;
RESET_MODE:						;;
	MOV		#0,W0				;;
	MOV		W0,MODE				;;
	BCLR	LED1,#LED1_P			;;
	BCLR	LED2,#LED2_P			;;
	BCLR	LED3,#LED3_P			;;
	BRA		KEYBO_RET			;;
YESKEY_0:						;;
	BRA		KEYBO_RET			;;
KEYBO_RET:						;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
MODE_PRG:						;;
	MOV		MODE,W0				;;
	BRA		W0					;;
	BRA		MODE_PRG_RET			;;
	BRA		DUTY0				;;
	BRA		DUTY1				;;
	BRA		DUTY2				;;
	BRA		MODE3				;;
	BRA		MODE4				;;
MODE_PRG_RET:						;;
	MOV		#16,W0				;;
	ADD		SWTIME				;;
	MOV		SWTIME,W0			;;
	SUB		#256,W0				;;
	BTSS	SR,#C				;;
	BRA		MODE_PRG_RET_X		;;
	BSET	FLAGA,#KEYBO_F		;;
	MOV		#0,W0				;;
	MOV		W0,SWTIME			;;
MODE_PRG_RET_X:					;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY0:    ;H 8uS L 792uS A 800uS	;;
	BCLR	PWM,#PWM_P			;;
	MOV		#13,W0				;;13		13
	CALL	DELAY1				;;
	NOP							;;
	NOP							;;
	NOP							;;
	NOP							;;
								;;
	BSET	PWM,#PWM_P			;;
	MOV		#7,W0				;;7		7
	CALL	DELAY100				;;
	MOV		#134,W0				;;168	134
	CALL	DELAY1				;;
	NOP							;;
	NOP							;;
	NOP							;;
	NOP							;;
								;;
	MOV		#16,W0				;;
	ADD		SWTIME				;;
	MOV		SWTIME,W0			;;
	SUB		#256,W0				;;
	BTSS	SR,#C				;;
	BRA		DUTY0_RET			;;
	BSET	FLAGA,#KEYBO_F		;;
	MOV		#0,W0				;;
	MOV		W0,SWTIME			;;
								;;
DUTY0_RET:						;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;UP 32+30;14.4US					;;
DUTY1:        ;;H 68uS L 3332uS A 3400uS
	BCLR	PWM,#PWM_P			;;
	MOV		#120,W0				;;120	120
	CALL	DELAY1				;;
								;;
	BSET	PWM,#PWM_P			;;
	MOV		#32,W0				;;33		32
	CALL	DELAY100				;;
	MOV		#122,W0				;;64		122
	CALL	DELAY1				;;
								;;
	MOV		#64,W0				;;
	ADD		SWTIME				;;
	MOV		SWTIME,W0			;;
	SUB		#256,W0				;;
	BTSS	SR,#C				;;
	BRA		DUTY1_RET			;;
	BSET	FLAGA,#KEYBO_F		;;
	MOV		#0,W0				;;
	MOV		W0,SWTIME			;;
								;;
DUTY1_RET:						;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DUTY2:        ;;H 256 US L 6144 US  A 6400 US
	BCLR	PWM,#PWM_P			;;
	MOV		#445,W0				;;455	445
	CALL	DELAY1				;;
								;;
	BSET	PWM,#PWM_P			;;
	MOV		#60,W0				;;61		60
	CALL	DELAY100				;;
	MOV		#56,W0				;;95		56
	CALL	DELAY1				;;
								;;
	MOV		#128,W0				;;
	ADD		SWTIME				;;
	MOV		SWTIME,W0			;;
	SUB		#256,W0				;;
	BTSS	SR,#C				;;
	BRA		DUTY2_RET			;;
	BSET	FLAGA,#KEYBO_F		;;
	MOV		#0,W0				;;
	MOV		W0,SWTIME			;;
								;;
DUTY2_RET:						;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DELAY1:							;;
	MOV		W0,R0				;;
DELAY1_0:						;;
	NOP							;;
	NOP							;;
	NOP							;;
	NOP							;;
	NOP							;;
	DEC		R0					;;
	BTSS	SR,#Z				;;
	BRA		DELAY1_0				;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
DELAY100:						;;
	MOV		W0,R1				;;
DELAY100_0:						;;
	MOV		#266,W0				;;
	MOV		W0,R0				;;
DELAY100_1:						;;
	NOP							;;
	NOP							;;
	DEC		R0					;;
	BTSS	SR,#Z				;;
	BRA		DELAY100_1			;;
	DEC		R1					;;
	BTSS	SR,#Z				;;
	BRA		DELAY100_0			;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT_OSC:						;;
	MOV		OSCCON,W0			;;
	MOV		#OSCCONL, w1			;;
	MOV		#0x46, w2			;;
	MOV		#0x57, w3			;;
	MOV.B	W2,[W1]				;;
	MOV.B	W3,[W1]				;;
	BCLR	OSCCON,#1	 		;;32768 OSC ENABLE
								;;
	NOP							;;
	NOP							;;
	NOP							;;
	MOV		#0x0000,W0			;;
	MOV		W0,CLKDIV			;;
	RETURN						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
INIT_IO:							;;
	BSET	AD1PCFG,#0			;;
	BSET	AD1PCFG,#1			;;
	BSET	AD1PCFG,#4			;;
	BSET	AD1PCFG,#5			;;
								;;
	MOV		#0x0000,W0			;;IN
	MOV		W0,LATA				;;
	MOV		#0x0003,W0			;;
	MOV		W0,TRISA				;;
								;;
	MOV		#0x0000,W0			;;IN
	MOV		W0,LATB 				;;
	MOV		#0x0004,W0			;;
	MOV		W0,TRISB 			;;
								;;
	MOV		#0x0000,W0			;;IN
	MOV		W0,LATC 				;;
	MOV		#0x01C0,W0			;;
	MOV		W0,TRISC 			;;
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	BSET	PWM,#PWM_P			;;
	MOV		#0,W0				;;
	MOV		W0,R0				;;
	MOV		W0,R1				;;
	MOV		W0,R2				;;
	MOV		W0,R3				;;
	MOV		W0,R4				;;
	MOV		W0,R5				;;
	MOV		W0,R6				;;
	MOV		W0,R7				;;
	MOV		W0,R8				;;
	MOV		W0,R9				;;
	MOV		W0,FLAGA				;;
	MOV		W0,NOKEY_CNT			;;
	MOV		W0,MODE				;;
	MOV		W0,SWTIME			;;
	MOV		W0,KEY_BUF			;;
	MOV		W0,KEY_DUB			;;
	MOV		W0,KEY_SAVE			;;
	MOV		W0,YESKEY_CNT			;;
	MOV		W0,MODE_CNT			;;
	MOV		W0,LED_CNT			;;
	RETURN  						;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;--------End of All Code Sections ---------------------------------------------



