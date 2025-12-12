//---------------------------------------------------------------------------
//this is form2
#include <vcl.h>
#pragma hdrstop

#include "a101.h"
#include "main.h"
#include "iomodep.h"
#include <dos.h>
TPanel *in_pnl[68];
TPanel *out_pnl[24];
TStaticText *in_stxt0[68];
TStaticText *in_stxt1[68];
TStaticText *out_stxt0[24];
TStaticText *out_stxt1[24];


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

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "Comm"
#pragma resource "*.dfm"
TForm2 *Form2;
//---------------------------------------------------------------------------
__fastcall TForm2::TForm2(TComponent* Owner)
        : TForm(Owner)
{
  in_opcnt=0;
  for(int i=0;i<66;i++)
    in_NewOp() ;
  out_opcnt=0;
  for(int i=0;i<24;i++)
    out_NewOp() ;
  in_color();
  out_color();
  in_modep();
  out_modep();
}
//---------------------------------------------------------------------------
void TForm2::in_NewOp()
{

  in_pnl[in_opcnt]=new TPanel(this);
  in_pnl[in_opcnt]->Parent=Panel2;
  in_pnl[in_opcnt]->Height=Panel1->Height;
  in_pnl[in_opcnt]->Width=Panel1->Width;
  in_pnl[in_opcnt]->Color=clGreen;
  in_pnl[in_opcnt]->BorderStyle=Panel1->BorderStyle;
  in_pnl[in_opcnt]->Tag=in_opcnt;

  in_pnl[in_opcnt]->Caption="";
  in_pnl[in_opcnt]->Left=20+(in_opcnt%6)*(Panel1->Width+5);
  in_pnl[in_opcnt]->Top=20+(in_opcnt/6+1)*(Panel1->Height+15);


  in_stxt0[in_opcnt]=new TStaticText(this);
  in_stxt0[in_opcnt]->Parent=in_pnl[in_opcnt];
  in_stxt0[in_opcnt]->Top=StaticText1->Top;
  in_stxt0[in_opcnt]->Left=StaticText1->Left;
  in_stxt0[in_opcnt]->Height=StaticText1->Height;
  in_stxt0[in_opcnt]->Width=StaticText1->Width;
  in_stxt0[in_opcnt]->Caption=inputstr[in_opcnt];
  in_stxt0[in_opcnt]->AutoSize=StaticText1->AutoSize;
  in_stxt0[in_opcnt]->Alignment=StaticText1->Alignment;
  in_stxt0[in_opcnt]->Align=StaticText1->Align;
  in_stxt0[in_opcnt]->Anchors=StaticText1->Anchors;
  in_stxt0[in_opcnt]->Width=StaticText1->Width;
  in_stxt0[in_opcnt]->Font->Size=StaticText1->Font->Size;
  in_stxt0[in_opcnt]->Font->Color=StaticText1->Font->Color;
  in_stxt0[in_opcnt]->OnDblClick=TForm2::StaticText1DblClick;
  in_stxt0[in_opcnt]->Tag=in_opcnt;

  in_stxt1[in_opcnt]=new TStaticText(this);
  in_stxt1[in_opcnt]->Parent=Panel2;
  in_stxt1[in_opcnt]->Top=in_pnl[in_opcnt]->Top-15;
  in_stxt1[in_opcnt]->Left=in_pnl[in_opcnt]->Left+40;
  in_stxt1[in_opcnt]->Caption="";

  in_opcnt++;
}

void TForm2::out_NewOp()
{

  out_pnl[out_opcnt]=new TPanel(this);
  out_pnl[out_opcnt]->Parent=Panel3;
  out_pnl[out_opcnt]->Height=Panel1->Height;
  out_pnl[out_opcnt]->Width=Panel1->Width;
  out_pnl[out_opcnt]->Color=clMaroon;
  out_pnl[out_opcnt]->BorderStyle=Panel1->BorderStyle;
  out_pnl[out_opcnt]->Tag=out_opcnt;
  out_pnl[out_opcnt]->Caption="";
  out_pnl[out_opcnt]->Left=20+(out_opcnt%2)*(Panel1->Width+5);
  out_pnl[out_opcnt]->Top=20+(out_opcnt/2)*(Panel1->Height+15);

  out_stxt0[out_opcnt]=new TStaticText(this);
  out_stxt0[out_opcnt]->Parent=out_pnl[out_opcnt];
  out_stxt0[out_opcnt]->Top=StaticText1->Top;
  out_stxt0[out_opcnt]->Left=StaticText1->Left;
  out_stxt0[out_opcnt]->Height=StaticText1->Height;
  out_stxt0[out_opcnt]->Width=StaticText1->Width;
  out_stxt0[out_opcnt]->Caption=outputstr[out_opcnt];
  out_stxt0[out_opcnt]->AutoSize=StaticText1->AutoSize;
  out_stxt0[out_opcnt]->Alignment=StaticText1->Alignment;
  out_stxt0[out_opcnt]->Align=StaticText1->Align;
  out_stxt0[out_opcnt]->Anchors=StaticText1->Anchors;
  out_stxt0[out_opcnt]->Width=StaticText1->Width;
  out_stxt0[out_opcnt]->Font->Size=StaticText1->Font->Size;
  out_stxt0[out_opcnt]->Font->Color=StaticText1->Font->Color;
  out_stxt0[out_opcnt]->Tag=out_opcnt;
  out_stxt0[out_opcnt]->OnDblClick=TForm2::StaticText2DblClick;

  out_stxt1[out_opcnt]=new TStaticText(this);
  out_stxt1[out_opcnt]->Parent=Panel3;
  out_stxt1[out_opcnt]->Top=out_pnl[out_opcnt]->Top-15;
  out_stxt1[out_opcnt]->Left=out_pnl[out_opcnt]->Left+40;
  out_stxt1[out_opcnt]->Caption="";



  out_opcnt++;
}
void __fastcall TForm2::FormDestroy(TObject *Sender)
{
  int i;
  for(i=0;i<in_opcnt;i++)
  {
    delete in_pnl[i];
  }
  for(i=0;i<out_opcnt;i++)
  {
    delete out_pnl[i];
  }
}
//---------------------------------------------------------------------------

void __fastcall TForm2::BitBtn1Click(TObject *Sender)
{
  Form2->Close();
}
//---------------------------------------------------------------------------

void TForm2::in_color()
{
  for(int i=0;i<in_opcnt;i++)
  {
    switch (in_type[i])
    {
      case 0:
        if(!in_value[i])
          in_pnl[i]->Color=clLime;
        else
          in_pnl[i]->Color=clGreen;
        break;
      case 1:
        if(!in_value[i])
          in_pnl[i]->Color=clYellow;
        else
          in_pnl[i]->Color=clOlive;
        break;

      case 2:
        if(!in_value[i])
          in_pnl[i]->Color=clRed;
        else
          in_pnl[i]->Color=clMaroon;
        break;
    }
  }
}
void TForm2::out_color()
{
  for(int i=0;i<out_opcnt;i++)
  {
    switch (out_type[i])
    {
      case 0:
        if(!out_value[i])
          out_pnl[i]->Color=clLime;
        else
          out_pnl[i]->Color=clGreen;
        break;
      case 1:
        if(!out_value[i])
          out_pnl[i]->Color=clYellow;
        else
          out_pnl[i]->Color=clOlive;
        break;

      case 2:
        if(!out_value[i])
          out_pnl[i]->Color=clRed;
        else
          out_pnl[i]->Color=clMaroon;
        break;
    }
  }


}

void TForm2::in_modep()
{
  for(int i=0;i<in_opcnt;i++)
  {
    switch (in_mode[i])
    {
      case 0:
        in_stxt1[i]->Caption="XOR";
        break;
      case 1:
        in_stxt1[i]->Caption="OFF";
        break;
      case 2:
        in_stxt1[i]->Caption="ON";
        break;
      default:
        in_stxt1[i]->Caption="";
        break;
    }
  }
}


void TForm2::out_modep()
{
  for(int i=0;i<out_opcnt;i++)
  {
    switch (out_mode[i])
    {
      case 0:
        out_stxt1[i]->Caption="XOR";
        break;
      case 1:
        out_stxt1[i]->Caption="OFF";
        break;
      case 2:
        out_stxt1[i]->Caption="ON";
        break;
      default:
        out_stxt1[i]->Caption="";
        break;
    }
  }
}

//---------------------------------------------------------------------------

void __fastcall TForm2::StaticText1DblClick(TObject *Sender)
{
  TStaticText *st=(TStaticText *)Sender;
  Form5->Caption=st->Caption;
  Form5->Tag=0+st->Tag;
  Form5->ShowModal();
}
//---------------------------------------------------------------------------


void __fastcall TForm2::StaticText2DblClick(TObject *Sender)
{
  TStaticText *st=(TStaticText *)Sender;
  Form5->Caption=st->Caption;
  Form5->Tag=256+st->Tag;
  Form5->ShowModal();
}
//---------------------------------------------------------------------------

void __fastcall TForm2::FormShow(TObject *Sender)
{
  Form1->Comm1->OutputString("@3C01");
}
//---------------------------------------------------------------------------

