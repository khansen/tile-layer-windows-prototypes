//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "tlayer.h"
#include "tlchild.h"
#include "kent.h"
#include "tltile.h"
#include "tlclip.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TTileForm *TileForm;

extern char Palette[];
extern char FGColor;
extern char BGColor;
int button;
bool IsDrawing = false;
Image123 TileImage;

//---------------------------------------------------------------------------
__fastcall TTileForm::TTileForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TTileForm::FormCreate(TObject *Sender)
{
// Set up bitmap header

TileImage.bminfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
TileImage.bminfo.bmiHeader.biWidth = 8;
TileImage.bminfo.bmiHeader.biHeight = -8;
TileImage.bminfo.bmiHeader.biPlanes = 1;
TileImage.bminfo.bmiHeader.biBitCount = 8;
TileImage.bminfo.bmiHeader.biCompression = BI_RGB;
TileImage.bminfo.bmiHeader.biSizeImage = 0;
TileImage.bminfo.bmiHeader.biClrUsed = 0;
TileImage.bminfo.bmiHeader.biClrImportant = 0;

// Set up 16 color palette

memcpy(&TileImage.bminfo.bmiColors, Palette, 16*4);

// Create bitmap

TileImage.bmhnd = CreateDIBSection(GetDC(TileForm->Handle),
                                (BITMAPINFO *)&TileImage.bminfo,
                                DIB_RGB_COLORS,
                                &TileImage.bmptr,
                                NULL,
                                NULL);

memset(TileImage.bmptr, 0, 8*8);
}
//---------------------------------------------------------------------------

void __fastcall TTileForm::FormPaint(TObject *Sender)
{
HDC WinHDC;

WinHDC = GetDC(TileForm->Handle);
StretchDIBits(WinHDC,
                0,
                0,
                128,
                128,
                0,
                0,
                8,
                8,
                TileImage.bmptr,
                (BITMAPINFO *) &TileImage.bminfo,
                DIB_RGB_COLORS,
                SRCCOPY);
ReleaseDC(TileForm->Handle, WinHDC);
}
//---------------------------------------------------------------------------

void __fastcall TTileForm::FormMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
if (X < 0 || X >= 128 || Y < 0 || Y >= 128)
    return;
button = Button;
if (button == mbLeft)
    ((char *)TileImage.bmptr)[((Y >> 4) << 3) + (X >> 4)] = FGColor;
else
    ((char *)TileImage.bmptr)[((Y >> 4) << 3) + (X >> 4)] = BGColor;
FormPaint(Sender);
IsDrawing = true;
}
//---------------------------------------------------------------------------

void __fastcall TTileForm::FormMouseMove(TObject *Sender,
      TShiftState Shift, int X, int Y)
{
if (!IsDrawing || X < 0 || X >= 128 || Y < 0 || Y >= 128)
    return;
if (button == mbLeft)
    ((char *)TileImage.bmptr)[((Y >> 4) << 3) + (X >> 4)] = FGColor;
else
    ((char *)TileImage.bmptr)[((Y >> 4) << 3) + (X >> 4)] = BGColor;
FormPaint(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TTileForm::FormMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
IsDrawing = false;
}
//---------------------------------------------------------------------------

