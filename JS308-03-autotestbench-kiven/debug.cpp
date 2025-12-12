//---------------------------------------------------------------------------
//this is form7
#include <vcl.h>
#pragma hdrstop

#include "debug.h"
#include "main.h"

extern char bit_trans[];
extern char inputv_tbl[];
extern char outputv_tbl[];
extern int in_value[];
extern int out_value[];
extern char eoutputstr[][20];
extern char einputstr[][20];
extern char outputstr[][20];
extern char inputstr[][20];
extern int in_type[68];
extern int out_type[24];
extern int in_mode[68];
extern int out_mode[24];
extern int in_opcnt;
extern int out_opcnt;
extern int txcnt;
extern int txbyte ;
extern char txdata[10];
extern int ctoh(char ch);
extern DynamicArray<byte> btx;

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm7 *Form7;
//---------------------------------------------------------------------------
__fastcall TForm7::TForm7(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button9Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@2B01");//test on
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button10Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@2B02");//test off
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button1Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C00");
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button2Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C01");
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button3Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C02");
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button4Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C03");
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button5Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C04");
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button6Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C05");
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button7Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C06");
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button8Click(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C07");
}
//---------------------------------------------------------------------------
void __fastcall TForm7::Button11Click(TObject *Sender)
{
  Form1->Comm1->OutputString("Q1ABA0257");
}
//---------------------------------------------------------------------------

void __fastcall TForm7::Button12Click(TObject *Sender)
{
        Form1->Comm1->OutputString("Q95AD0210");
}
//---------------------------------------------------------------------------

void __fastcall TForm7::Button13Click(TObject *Sender)
{
        Form1->Comm1->OutputString("Q95BE02EF");
}
//---------------------------------------------------------------------------

