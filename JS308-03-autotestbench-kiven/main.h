//---------------------------------------------------------------------------

#ifndef mainH
#define mainH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Buttons.hpp>
#include <ExtCtrls.hpp>
#include <Graphics.hpp>
#include <jpeg.hpp>
#include <FileCtrl.hpp>
#include <Dialogs.hpp>
#include <Grids.hpp>
#include <ValEdit.hpp>
#include <syncobjs.hpp>
#include "Comm.h"
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
        TBitBtn *View101;
        TBitBtn *View109;
        TBitBtn *SysTest;
        TBitBtn *SysSimulate;
        TImage *Image1;
        TRadioGroup *ComSet;
        TTimer *Timer1;
        TButton *Button1;
        void __fastcall View101Click(TObject *Sender);
        void __fastcall SysSimulateClick(TObject *Sender);
        void __fastcall SysTestClick(TObject *Sender);
        void __fastcall View109Click(TObject *Sender);
        void __fastcall Comm1ReceiveData(TObject *Sender);
        void __fastcall Timer1Timer(TObject *Sender);
        void __fastcall Button1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
        __fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
