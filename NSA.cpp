//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdlib.h>
#include "nesimage.h"
#include "NSA.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TMainForm *MainForm;
//---------------------------------------------------------------------------
__fastcall TMainForm::TMainForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FormCreate(TObject *Sender)
{
NESImage = new TNESImage(MainForm);
NESImage->RenderImage();
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormPaint(TObject *Sender)
{
if (NESImage)
    NESImage->Paint();
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
if (!NESImage || Button != mbLeft || X < 0 || X >= 256 || Y < 0 || Y >= 240)
    return;
NESImage->NameTable[((Y >> 3) << 5) + (X >> 3)] = DrawTile;
NESImage->RenderImage();
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Exit1Click(TObject *Sender)
{
delete NESImage;
NESImage = NULL;
Application->Terminate();
}
//---------------------------------------------------------------------------
