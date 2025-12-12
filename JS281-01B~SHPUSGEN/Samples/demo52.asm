;	FILE:	DEMO52.ASM
;	DATE:	2-14-2000

;	DEVICE	OLDREV	; for old revision
	DEVICE	SX52BD,OSCHS3,WATCHDOG
	ID	'Demo52'
	RESET	INI

; Define Symbols

FLAG	EQU	8
DATAH	EQU	9
DATAL	EQU	0AH	;
XPCH	EQU	0BH	;
WWW	EQU	0CH	;
XCNT	EQU	0DH	;
YCNT	EQU	0EH	;
ZCNT	EQU	0FH
XR0	EQU	10H	;
XR1	EQU	11H	;
VCNT	EQU	12H	;
RDLY0	EQU	13H	;
RDLY1	EQU	14H	;

; Program Begin

;==================================================================
; Interrupt Service Routine
;==================================================================

	ORG	0		;interrupt entry
INT	SNB	RB.5		;toggle PORTB.5
	JMP	CLRRB5
	SETB	RB.5
	CLRB	STATUS.0	;modify STATUS
	SETB	STATUS.7
	MOV	W,#12H		;modify W
	RETI			;restore W,STATUS after interrupt

CLRRB5	CLRB	RB.5    
	CLRB	STATUS.7                      
	SETB	STATUS.0	;modify STATUS
	MOV	W,#34H		;modify W
	RETI			;restore W,STATUS after interrupt


; Subroutine

WT100MS	CLR	RDLY0		;wait 100ms loop for 4MHz turbo mode
WT100MX	CLR	!WDT
	NOP
	DECSZ	RDLY1
	JMP	WT100MX
	DECSZ	RDLY0
	JMP	WT100MX
	RETW	0

; Subroutine

WT16MS	MOV	W,#0C7H		;wait 16ms
	JMP	SETOPT

WT1MS	MOV	W,#0C3H		;wait 1ms
SETOPT	MOV	!OPTION,W	;set OPTION RTCC prescaler
	CLR	RTCC
WT1MSX	CLR	!WDT
	MOV	W,#250D
	MOV	W,RTCC-W	;wait RTCC = 250
	SC
	JMP	WT1MSX
	RETW	0  

; Subroutine

DLYXR1	CLR	RTCC		;delay loop by XR1 
WTXR1	CLR	!WDT
	MOV	W,XR1
	MOV	W,RTCC-W
	SC
	JMP	WTXR1
	RETW	0


; Subroutine

GENXCNT	CLR	XCNT		;generate clock pulse at PORTB.7 by XCNT
	MOV	W,<>XR0		;If XR0<7-4> = 01 ,XCNT = 0B7h
	AND	W,#03H		;If XR0<7-4> = 03 ,XCNT = 05Fh
	XOR	W,#01		;else XCNT = 0
	MOV	W,#0B7H
	SNB	STATUS.2
	MOV	XCNT,W
	MOV	W,<>XR0
	XOR	W,#03H
	MOV	W,#05FH
	SNB	STATUS.2
	MOV	XCNT,W
SOUND	SETB	RB.7		;generate clock pulse on PORTB.7
	CALL	DLYXR1		;pulse duration by XR1
	CLRB	RB.7
	CALL	DLYXR1
	DECSZ	XCNT
	JMP	SOUND
	RETW	0

; Subroutine

KEYTBL	AND	W,#07H		;lookup table
	ADD	PC,W
	RETW	09BH	;0
	RETW	09BH	;1
	RETW	08AH	;2
	RETW	082H	;3
	RETW	074H	;4
	RETW	067H	;5
	RETW	062H	;6
	RETW	057H	;7

; Subroutine

OCTBL	AND	W,#03H		;lookup table
	ADD	PC,W
	RETW	0C5H	;0
	RETW	0C4H	;1
	RETW	0C3H	;2
	RETW	0C2H	;3


;======================================================================
; Main Program Begin
;======================================================================

	ORG	123H
INI	CLR	FSR
	CLR	FLAG 
	MOV	W,#1FH		;set MODE to 1Fh
	MOV	M,W
	MOV	W,#07		;set PORTA.0,1,2 as input, PORTA.3 as output
	MOV	!RA,W
	MOV	W,#0
	MOV	RB,W		;set PORTB.0-7 as output
	MOV	W,#0H
	MOV	!RB,W
	MOV	W,#0		;set PORTC.0-7 as output
	MOV	!RC,W
	MOV	W,#0C4H		;set OPTION to 0C4h
	MOV	!OPTION,W

	CLR	ZCNT
T0	SETB	STATUS.0	;shift PORTB left by set carry bit high
	RL	RB		;to turn on LED one by one
	CALL	WT100MS		;wait 100ms
	INC	ZCNT
	SB	ZCNT.3		;loop 8 times
	JMP	T0

T0A	CLRB	STATUS.0	;shift PORTB right by set carry bit low
	RR	RB		;to turn off LED one by one
	CALL	WT100MS
	INC	ZCNT
	SNB	ZCNT.3		;loop 8 times
	JMP	T0A
	SB	ZCNT.6
	JMP	T0

	PAGE	T1PWM		;set PAGE to PAGE1
	JMP	T1PWM

TSTPNT	MOV	W,#0BFH		;turn on PORTB.7,5,4,3,2,1,0, turn off PORTB.6
	MOV	RB,W
	MOV	FSR,W		;set FSR to 0BFh
	MOV	W,#4FH		;turn on PORTB.6,3,2,1,0, turn off PORTB.7,5,4
	MOV	RB,W
	CLR	FSR		;clear FSR to 0
	MOV	W,#1FH		;set MODE to 1Fh
	MOV	M,W
	MOV	W,#0FH
	MOV	!RB,W		;set PORTB.0,1,2,3 as input

TTT	MOV	W,#09H		;generate a beep sound on buzzer
	MOV	XR0,W
	CALL	KEYTBL
	MOV	XR1,W
	CALL	GENXCNT

ENRTINT	CLR	RTCC
	MOV	W,#85H
	MOV	!OPTION,W	;enable RTCC Interrupt if OPTIONX_ bit = 0

T1	CLR	!WDT
	SB	RB.0
	JMP	SS0		;goto SS0 if PORTB.0 is low
	SB	RB.1
	JMP	SS1		;goto SS1 if PORTB.1 is low
	SB	RB.2
	JMP	SS2		;goto SS2 if PORTB.2 is low
	SNB	RB.3
	JMP	T1		;goto SS3 if PORTB.3 IS low

SS3	MOV	W,#0FEH		;generate sweep sound on buzzer from low pitch
	MOV	XR1,W		;to high pitch frequency
SS3A	MOV	W,/XR1
	MOV	XCNT,W
	CALL	SOUND
	SB	RB.0		;skip if PORTB.0 is high
	JMP	STOPSS3		;goto STOPSS3 if PORTB.0 is low
	DECSZ	XR1
	JMP	SS3A
SS3B	MOV	W,/XR1		;complement XR1 to W
	MOV	XCNT,W
	CALL	SOUND
	SB	RB.0		;skip if PORTB.0 is high
	JMP	STOPSS3		;goto STOPSS3 if PORTB.0 is low
	INCSZ	XR1
	JMP	SS3B

; Test Watchdog Timer WDT function
STOPSS3	SB	RB.0		;test WDT enable function
	JMP	STOPSS3		;will goto to RESET if WDT is enabled
	JMP	T1

SS2	SETB	XR0.3		;generate keytbl sound from low to high
	INC	XR0
	MOV	W,XR0
	AND	W,#07H
	SNB	STATUS.2
	INC	XR0
	JMP	SS0

SS1	CLRB	XR0.3		;generate keytbl sound from high to low
	DEC	XR0
	MOV	W,XR0
	AND	W,#07
	SNB	STATUS.2
	DEC	XR0
SS0	MOV	W,<>XR0		;set RTCC precaler value by OCTBLE
	CALL	OCTBL
	MOV	!OPTION,W
	MOV	W,XR0		;set KEYTBL value from XR0
	CALL	KEYTBL
	MOV	XR1,W		;set frequency duration by XR1
	CALL	GENXCNT		;call generate sound subroutine
	JMP	ENRTINT		;goto enable RTCC interrupt setup


; Program memory: Page 1 

	ORG	356H
T1PWM	MOV	W,#14H		;set MODE to 14h
	MOV	M,W
	MOV	W,#0FFH
	MOV	!RB,W		;write 0FFh -> T1R1CML
	MOV	W,#16H		;set MODE to 16h
	MOV	M,W
	MOV	W,#01H
	MOV	!RB,W		;write 01 -> T1CNTB, enable PWM1 on PORTB.6
	MOV	W,#07
	MOV	ZCNT,W
	MOV	W,#12H		;set MODE to 12h
	MOV	M,W
T0B	MOV	W,ZCNT
	MOV	!RB,W		;write ZCNT -> T1R2CML
	PAGE	0		;point program memory to PAGE0
	CALL	WT100MS		;call page 0:WT100MS
	PAGE	T1PWM		;point back to PAGE1
	INC	ZCNT
	SB	ZCNT.7		;loop 121 times
	JMP	T0B
	MOV	W,#16H		;set MODE to 16h
	MOV	M,W
	MOV	W,#0
	MOV	!RB,W		;write 01 -> T1CNTB, disable PWM1 on PORTB.6
	PAGE	0
	JMP	TSTPNT

	END			; End of program

