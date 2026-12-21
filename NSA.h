//---------------------------------------------------------------------------
#ifndef NSAH
#define NSAH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Menus.hpp>
//---------------------------------------------------------------------------
class TMainForm : public TForm
{
__published:	// IDE-managed Components
    TMainMenu *MainMenu1;
    TMenuItem *File1;
    TMenuItem *Load1;
    TMenuItem *CHR1;
    TMenuItem *NAM1;
    TMenuItem *Save1;
    TMenuItem *PAL1;
    TMenuItem *NAM2;
    TMenuItem *PAL2;
    TMenuItem *Exit1;
    TMenuItem *View1;
    TMenuItem *CHR2;
    TMenuItem *PAL3;
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormPaint(TObject *Sender);
    void __fastcall FormMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall Exit1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
TNESImage *NESImage;
unsigned char DrawTile;
    __fastcall TMainForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TMainForm *MainForm;
//---------------------------------------------------------------------------
#endif
