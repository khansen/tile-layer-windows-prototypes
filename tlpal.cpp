//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "tlpal.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TPaletteForm *PaletteForm;

unsigned int FrontColorIndex = 0;
unsigned int BackColorIndex = 0;

//---------------------------------------------------------------------------
__fastcall TPaletteForm::TPaletteForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TPaletteForm::Label1DblClick(TObject *Sender)
{
if (ColorDialog1->Execute())
    ((TLabel *)Sender)->Color = ColorDialog1->Color;
}
//---------------------------------------------------------------------------



void __fastcall TPaletteForm::Label1MouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
if (Button == mbLeft)
    {
    FrontColorIndex = ((TLabel *)Sender)->Tag;
    FrontLabel->Color = ((TLabel *)Sender)->Color;
    }
else
    {
    BackColorIndex = ((TLabel *)Sender)->Tag;
    BackLabel->Color = ((TLabel *)Sender)->Color;
    }
}
//---------------------------------------------------------------------------


