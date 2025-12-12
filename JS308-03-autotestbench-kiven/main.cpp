//---------------------------------------------------------------------------
//this is form1
#include <vcl.h>
#pragma hdrstop

#include "lwj.h"
#include "glob.h"
#include "main.h"
#include "a101.h"
#include "sim.h"
#include "test.h"
#include "a109.h"
#include "iomodep.h"
#include "debug.h"
//#include "Unit4.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "Comm"
#pragma resource "*.dfm"
TForm1 *Form1;
//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::View101Click(TObject *Sender)
{                                   //陪ボA101
  if(!Comm1->PortOpen)
  {
    if(ComSet->ItemIndex==1)
      Comm1->CommPort=pnCOM2;
    else
      Comm1->CommPort=pnCOM1;
    Comm1->PortOpen=true;
  }
  Form2->Show();
}
//---------------------------------------------------------------------------



void __fastcall TForm1::SysSimulateClick(TObject *Sender)
{                                    //╰参家览
  if(!Comm1->PortOpen)
  {
    if(ComSet->ItemIndex==1)
      Comm1->CommPort=pnCOM2;
    else
      Comm1->CommPort=pnCOM1;
    Comm1->PortOpen=true;
  }
  Form3->Show();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::SysTestClick(TObject *Sender)
{                                  //╰参代刚
  if(!Comm1->PortOpen)
  {
    if(ComSet->ItemIndex==1)
      Comm1->CommPort=pnCOM2;
    else
      Comm1->CommPort=pnCOM1;
    Comm1->PortOpen=true;
  }
  Form4->Show();
}
//---------------------------------------------------------------------------
void __fastcall TForm1::View109Click(TObject *Sender)
{                                    //陪ボA109
  if(!Comm1->PortOpen)
  {
    if(ComSet->ItemIndex==1)
      Comm1->CommPort=pnCOM2;
    else
      Comm1->CommPort=pnCOM1;
    Comm1->PortOpen=true;
  }
  Form6->Show();
}
//---------------------------------------------------------------------------


void __fastcall TForm1::Comm1ReceiveData(TObject *Sender)
{
  static  char rxtemp[200];
  static int rxcnt;
  static int flash;
  char *rxbuf;
  int len,i,j,k,l,m;
  unsigned char rxbyte[100];
  char chbuf[50];
  unsigned int chksum,temp;
  TEMP tp;
  STEMP stp;


  len=Comm1->Input.Length();
  rxbuf=Comm1->Input.c_str();
  for(i=0;i<len;i++)
  {
    if(rxbuf[i]==0x40)
      rxcnt=0;
    rxtemp[rxcnt]=rxbuf[i];
    rxcnt++;
    if(rxcnt==198)
    {
      chksum=0;
      for(j=0;j<194;j++)
      {
        if(j%2)
          chksum+=rxtemp[j];
        else
          chksum+=rxtemp[j]*256 ;
      }
      temp=0;
      temp=4096*(ctoh(rxtemp[194]));
      temp+=256*(ctoh(rxtemp[195]));
      temp+=16*(ctoh(rxtemp[196]));
      temp+=ctoh(rxtemp[197]);
      if(temp==( chksum & 0xffff))
      {
        rxtemp[198]='\0';
        Form7->Memo1->Text=rxtemp;

        rxbyte[0]=rxtemp[1];
        for(j=1;j<=96;j++)
          rxbyte[j]=ctoh(rxtemp[j*2])*16+ctoh(rxtemp[j*2+1]);

        if(rxbyte[1]<=8)
        {
          for(j=2;j<=32;j++)
            rxbufx[rxbyte[1]*31+j-2]=rxbyte[j];
          if(rxbyte[1]==8)
          {
            Form7->Label1->Caption=htostr(rxbufx,15);
            Form7->Label2->Caption=htostr(rxbufx+32,32);
            Form7->Label3->Caption=htostr(rxbufx+64,32);
            Form7->Label4->Caption=htostr(rxbufx+96,32);
            Form7->Label5->Caption=htostr(rxbufx+128,32);
            Form7->Label6->Caption=htostr(rxbufx+160,32);
            Form7->Label7->Caption=htostr(rxbufx+192,32);
            Form7->Label8->Caption=htostr(rxbufx+224,32);

          }
        }
	for(l=0;l<24;l++)    //rxbuf[0~2] 24bits assign to output[0~23]
	{
	  k=l/8;
	  j=l%8;
	  if( rxbyte[1+32+k] & bit_trans[j] )
	    out_value[outputv_tbl[l]]=1;
	  else                              //  ;<<<<<
	    out_value[outputv_tbl[l]]=0;
	}

	for(l=0;l<68;l++)    //rxbuf[3~11] 66bits assign to input[0~65]
	{
	  k=l/8;
	  j=l%8;
	  if( rxbyte[1+32+3+k] & bit_trans[j] )
	    in_value[inputv_tbl[l]]=1;
	  else
	    in_value[inputv_tbl[l]]=0;
	}

        Form2->in_color();
        Form2->out_color();


        for(j=0;j<26;j++)
        {
          chbuf[j]=rxtemp[2+64+j] ;
        }
        chbuf[26]='\0';
        Form2->Label6->Caption=chbuf ;



        for(j=0;j<26;j++)
        {
          chbuf[j]=rxtemp[2+j+128];
        }
        chbuf[26]='\0';
        Form2->Label7->Caption=chbuf ;



        for(j=0;j<11;j++)
          inpbyte[j]=rxbyte[33+17+j];




        if(rxbyte[0]=='0')
        {
          for(j=0;j<13;j++)
            outbyte[j]=rxbyte[33+48+j];
        }


        if(rxbyte[0]=='1')
        {
	  for(j=0;j<3;j++)
	    for(m=0;m<8;m++)
	  {
            k=(rxbyte[65+j*2]   >> m) & 1 ;
            l=(rxbyte[65+j*2+1] >> m) & 1 ;
            out_mode[outputv_tbl[j*8+m]]=l*2+k;
	  }

	  for(j=0;j<9;j++)
	    for(m=0;m<8;m++)
	  {
            k=(rxbyte[71+j*2]   >> m) & 1 ;
            l=(rxbyte[71+j*2+1] >> m) & 1 ;
            in_mode[inputv_tbl[j*8+m]]=l*2+k;
	  }
          Form2->in_modep();
          Form2->out_modep();
          flash++;
          if(flash&2)
            Form2->Label5->Color=clWhite;
          else
            Form2->Label5->Color=clBlack;
        }


        if(rxbyte[0]=='2')
        {
	    for(j=0;j<16;j++)
	    {
              a109_v[j]=(rxbyte[66+j*2]&0x0f)*256+rxbyte[65+j*2];
	    }
            Form6->a109_vp(0);
            flash++;
            if(flash&2 && (Form6->a109_cnt==0))
             Form6->Label22->Color=clYellow;
           else
             Form6->Label22->Color=clBlack;
        }


        if(rxbyte[0]=='3')
        {
	    for(j=0;j<16;j++)
	    {
              a109_v[j+16]=(rxbyte[66+j*2]&0x0f)*256+rxbyte[65+j*2];
	    }
            Form6->a109_vp(1);
            flash++;
            if(flash&2 && (Form6->a109_cnt==1))
             Form6->Label22->Color=clYellow;
           else
             Form6->Label22->Color=clBlack;
        }

        if(rxbyte[0]=='4')
        {
	    for(j=0;j<16;j++)
	    {
              a109_v[j]=(rxbyte[66+j*2])*256+rxbyte[65+j*2];
	    }
            Form6->a109_vp(2);
            flash++;
            if(flash&2 && (Form6->a109_cnt==2))
             Form6->Label22->Color=clYellow;
           else
             Form6->Label22->Color=clBlack;
        }
        if(rxbyte[0]=='5')
        {
	    for(j=0;j<16;j++)
	    {
              a109_s[j]=(rxbyte[66+j*2]&0x0f)*256+rxbyte[65+j*2];
	    }
            Form6->a109_sp(0);
            Form1->Comm1->OutputString("@3C02");
        }

        if(rxbyte[0]=='6')
        {
	    for(j=0;j<16;j++)
	    {
              a109_s[j+16]=(rxbyte[66+j*2]&0x0f)*256+rxbyte[65+j*2];
	    }
            Form6->a109_sp(1);
            Form1->Comm1->OutputString("@3C03");
        }

        if(rxbyte[0]=='7')
        {
	    for(j=0;j<16;j++)
	    {
              a109_s[j+32]=(rxbyte[66+j*2])*256+rxbyte[65+j*2];
	    }
            Form6->a109_sp(2);
            Form1->Comm1->OutputString("@3C04");
        }


      }
    }
    if(rxcnt>199)
      rxcnt=199;
  }
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Timer1Timer(TObject *Sender)
{                                 //TIMER1
  Comm1->OutputChar(txdata[txcnt]);
  txcnt++;
  if(txcnt>=txbyte)
    Timer1->Enabled=false;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender)
{                                //DEBUG
  if(!Comm1->PortOpen)
  {
    if(ComSet->ItemIndex==1)
      Comm1->CommPort=pnCOM2;
    else
      Comm1->CommPort=pnCOM1;
    Comm1->PortOpen=true;
  }
  Form7->Show();

}
//---------------------------------------------------------------------------

