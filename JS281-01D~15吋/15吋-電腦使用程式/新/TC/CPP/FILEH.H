#include<stdio.h>
#include<dos.h>
#include<dir.h>
#include<conio.h>
#include<alloc.h>
#include<string.h>
#include<stdlib.h>
#include<bios.h>
#include<ctype.h>
#include<math.h>
#define BK_BLINK 1
#define BK_HIGH 0
#define NORM 0x00
#define HIGH 0x01
#define VGA_EGA 0xb800
#define HERCUTLES 0xb000
#define MONITOR VGA_EGA
#define OPEN 1
#define CLOSE 0
#define RESTORE 1
#define NORESTORE 0
#define FRAMEON 1
#define FRAMEOFF 0
#define SS 1
#define DD 2
#define SD 3
#define DS 4
#define CHN 5
#define SHADOW 1
#define NOSHADOW 0
#define BAR 1
#define NOBAR 0
#define EOS 0
// ASCII CODE
#define TAB 9
#define BS 8
#define CR 13
#define ESC 27
#define SPACE 32
//SCAN CODE
#define DEL 83
#define INS 82
#define HOME 71
#define END 79
#define PGUP 73
#define PGDN 81
#define UP 72
#define DOWN 80
#define LEFT 75
#define RIGHT 77
#define F1 59
#define F2 60
#define F3 61
#define F4 62
#define F5 63
#define F6 64
#define F7 65
#define F8 66
#define F9 67
#define F10 68
#define LC 7
//***************************************
#define SBIT0 0x0001
#define SBIT1 0x0002
#define SBIT2 0x0004
#define SBIT3 0x0008
#define SBIT4 0x0010
#define SBIT5 0x0020
#define SBIT6 0x0040
#define SBIT7 0x0080
#define SBIT8 0x0100
#define SBIT9 0x0200
#define SBIT10 0x0400
#define SBIT11 0x0800
#define SBIT12 0x1000
#define SBIT13 0x2000
#define SBIT14 0x4000
#define SBIT15 0x8000
//***************************************
#define CBIT0 0xFFFE
#define CBIT1 0xFFFD
#define CBIT2 0xFFFB
#define CBIT3 0xFFF7
#define CBIT4 0xFFEF
#define CBIT5 0xFFDF
#define CBIT6 0xFFBF
#define CBIT7 0xFF7F
#define CBIT8 0xFEFF
#define CBIT9 0xFDFF
#define CBIT10 0xFBFF
#define CBIT11 0xF7FF
#define CBIT12 0xEFFF
#define CBIT13 0xDFFF
#define CBIT14 0xBFFF
#define CBIT15 0x7FFF










union KB { char ch[2];int i;};
typedef struct window{
	int left,top,right,bottom;
	int color;
	int attr;
	char *extrn,*intrn;
	int status;
	} WINDOW;
typedef struct frame{
	int left,top,right,bottom;
	int ftype;
	char *title;
	int tcolor,tcolor_attr;
	int btcolor,btcolor_attr;
	int color,attr;
	int back_color,back_attr;
	} FRAME;
struct element {char full[65];
		char chart[60];
		char reverse[60];
		int column;
		char charpoint;
		int key;
		};
typedef struct {
		struct element **table;
		int first;
		int now;
		int color;
		int attr;
		int back_color;
		int back_attr;
		int pcolor;
		int pattr;
		int pback_color;
		int pback_attr;
		int x,y;
		int count;
		}MENU;
typedef struct {
	 int x;
	 int y;
	 int button;
       } MOUSE;
struct ff_element {
		  unsigned time;
		  unsigned date;
		  char attrib;
		  long size;
		  char name[13];
		  };


