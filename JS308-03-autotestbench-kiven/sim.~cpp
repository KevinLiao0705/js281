//---------------------------------------------------------------------------
//this is form3
#include <vcl.h>
#pragma hdrstop

#include "sim.h"
#include "a101.h"

extern int in_value[];
extern int out_value[];
extern char eoutputstr[][20];
extern char einputstr[][20];
extern char outputstr[][20];
extern char inputstr[][20];
extern int in_type[66];
extern int out_type[24];
extern int ctoh(char ch);


TPanel *sin_pnl[66];
TPanel *sout_pnl[24];

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm3 *Form3;
//---------------------------------------------------------------------------
__fastcall TForm3::TForm3(TComponent* Owner)
        : TForm(Owner)
{
  for(int i=0;i<66;i++)
  {
    sin_pnl[i]=new TPanel(this);
    sin_pnl[i]->Parent=Panel5;
    sin_pnl[i]->Height=Panel6->Height;
    sin_pnl[i]->Width=Panel6->Width;
    sin_pnl[i]->Color=clGreen;
    sin_pnl[i]->ShowHint=true;
    sin_pnl[i]->Hint=inputstr[i];
    sin_pnl[i]->BorderStyle=Panel6->BorderStyle;

    sin_pnl[i]->Caption=einputstr[i];
    sin_pnl[i]->Left=15+(i%6)*(Panel6->Width+5);
    sin_pnl[i]->Top=15+(i/6+1)*(Panel6->Height+5);
    sin_pnl[i]->Tag=in_type[i];
  }

  for(int i=0;i<24;i++)
  {
    sout_pnl[i]=new TPanel(this);
    sout_pnl[i]->Parent=Panel5;
    sout_pnl[i]->Height=Panel6->Height;
    sout_pnl[i]->Width=Panel6->Width;
    sout_pnl[i]->Color=clMaroon;
    sout_pnl[i]->BorderStyle=Panel6->BorderStyle;

    sout_pnl[i]->Caption=eoutputstr[i];
    sout_pnl[i]->Left=15+(i%2+6)*(Panel6->Width+5);
    sout_pnl[i]->Top=15+(i/2)*(Panel6->Height+5);
    sout_pnl[i]->Tag=out_type[i];
  }
  sin_color();
  sout_color();
}
//---------------------------------------------------------------------------


void TForm3::sin_color()
{
  for(int i=0;i<66;i++)
  {
    switch (sin_pnl[i]->Tag)
    {
      case 0:
        if(in_value[i])
          sin_pnl[i]->Color=clLime;
        else
          sin_pnl[i]->Color=clGreen;
        break;
      case 1:
        if(in_value[i])
          sin_pnl[i]->Color=clYellow;
        else
          sin_pnl[i]->Color=clOlive;
        break;

      case 2:
        if(in_value[i])
          sin_pnl[i]->Color=clRed;
        else
          sin_pnl[i]->Color=clMaroon;
        break;
    }
  }
}
void TForm3::sout_color()
{
  for(int i=0;i<24;i++)
  {
    switch (sout_pnl[i]->Tag)
    {
      case 0:
        if(out_value[i])
          sout_pnl[i]->Color=clLime;
        else
          sout_pnl[i]->Color=clGreen;
        break;
      case 1:
        if(out_value[i])
          sout_pnl[i]->Color=clYellow;
        else
          sout_pnl[i]->Color=clOlive;
        break;

      case 2:
        if(out_value[i])
          sout_pnl[i]->Color=clRed;
        else
          sout_pnl[i]->Color=clMaroon;
        break;
    }
  }


}








