//---------------------------------------------------------------------------

#ifndef a101H
#define a101H
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <Buttons.hpp>
#include "Comm.h"
#include <Menus.hpp>
//---------------------------------------------------------------------------
class TForm2 : public TForm
{
__published:	// IDE-managed Components
        TPanel *Panel1;
        TPanel *Panel2;
        TPanel *Panel3;
        TBitBtn *BitBtn1;
        TPanel *Panel4;
        TPanel *Panel5;
        TPanel *Panel6;
        TLabel *Label1;
        TLabel *Label2;
        TPanel *Panel7;
        TLabel *Label3;
        TLabel *Label4;
        TStaticText *StaticText1;
        TPanel *Panel8;
        TStaticText *StaticText2;
        TLabel *Label5;
        TLabel *Label6;
        TLabel *Label7;
        void __fastcall FormDestroy(TObject *Sender);
        void __fastcall BitBtn1Click(TObject *Sender);
        void __fastcall StaticText1DblClick(TObject *Sender);
        void __fastcall StaticText2DblClick(TObject *Sender);
        void __fastcall FormShow(TObject *Sender);
        void __fastcall Panel2Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
        __fastcall TForm2(TComponent* Owner);
        void in_NewOp();
        void out_NewOp();
        void in_color();
        void out_color();
        void in_modep();
        void out_modep();
};
//---------------------------------------------------------------------------
extern PACKAGE TForm2 *Form2;
//---------------------------------------------------------------------------
#endif
