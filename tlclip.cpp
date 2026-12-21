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
TClipForm *ClipForm;

extern char Palette[];
extern Image123 TileImage;
Image123 ClipImage;

//---------------------------------------------------------------------------
__fastcall TClipForm::TClipForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TClipForm::FormCreate(TObject *Sender)
{
// Set up bitmap header

ClipImage.bminfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
ClipImage.bminfo.bmiHeader.biWidth = 64;
ClipImage.bminfo.bmiHeader.biHeight = -64;
ClipImage.bminfo.bmiHeader.biPlanes = 1;
ClipImage.bminfo.bmiHeader.biBitCount = 8;
ClipImage.bminfo.bmiHeader.biCompression = BI_RGB;
ClipImage.bminfo.bmiHeader.biSizeImage = 0;
ClipImage.bminfo.bmiHeader.biClrUsed = 0;
ClipImage.bminfo.bmiHeader.biClrImportant = 0;

// Set up 16 color palette

memcpy(&ClipImage.bminfo.bmiColors, Palette, 16*4);

// Create bitmap

ClipImage.bmhnd = CreateDIBSection(GetDC(TileForm->Handle),
                                (BITMAPINFO *)&ClipImage.bminfo,
                                DIB_RGB_COLORS,
                                &ClipImage.bmptr,
                                NULL,
                                NULL);

memset(ClipImage.bmptr, 0, 64*64);
}
//---------------------------------------------------------------------------

void __fastcall TClipForm::FormPaint(TObject *Sender)
{
HDC WinHDC;

WinHDC = GetDC(ClipForm->Handle);
StretchDIBits(WinHDC,
                0,
                0,
                256,
                256,
                0,
                0,
                64,
                64,
                ClipImage.bmptr,
                (BITMAPINFO *) &ClipImage.bminfo,
                DIB_RGB_COLORS,
                SRCCOPY);
ReleaseDC(ClipForm->Handle, WinHDC);

//Canvas->Pen->Color = clWhite;
//for (int i=1; i<8; i++)
//    {
//    Canvas->MoveTo(0,i << 5);
//    Canvas->LineTo(ClientWidth, i << 5);
//    Canvas->MoveTo(i << 5,0);
//    Canvas->LineTo(i << 5, ClientHeight);
//    }

}
//---------------------------------------------------------------------------

void __fastcall TClipForm::FormMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
X = X >> 2;
Y = Y >> 2;

unsigned int ClipPos = ((Y & 0x38) << 6) + (X & 0x38);
ClipPos = ClipPos >> 2;
if (Button == 0)
    {
    ((int *)TileImage.bmptr)[0] = ((int *)ClipImage.bmptr)[ClipPos+0];
    ((int *)TileImage.bmptr)[1] = ((int *)ClipImage.bmptr)[ClipPos+1];
    ((int *)TileImage.bmptr)[2] = ((int *)ClipImage.bmptr)[ClipPos+(64/4)+0];
    ((int *)TileImage.bmptr)[3] = ((int *)ClipImage.bmptr)[ClipPos+(64/4)+1];
    ((int *)TileImage.bmptr)[4] = ((int *)ClipImage.bmptr)[ClipPos+(128/4)+0];
    ((int *)TileImage.bmptr)[5] = ((int *)ClipImage.bmptr)[ClipPos+(128/4)+1];
    ((int *)TileImage.bmptr)[6] = ((int *)ClipImage.bmptr)[ClipPos+(192/4)+0];
    ((int *)TileImage.bmptr)[7] = ((int *)ClipImage.bmptr)[ClipPos+(192/4)+1];
    ((int *)TileImage.bmptr)[8] = ((int *)ClipImage.bmptr)[ClipPos+(256/4)+0];
    ((int *)TileImage.bmptr)[9] = ((int *)ClipImage.bmptr)[ClipPos+(256/4)+1];
    ((int *)TileImage.bmptr)[10] = ((int *)ClipImage.bmptr)[ClipPos+(320/4)+0];
    ((int *)TileImage.bmptr)[11] = ((int *)ClipImage.bmptr)[ClipPos+(320/4)+1];
    ((int *)TileImage.bmptr)[12] = ((int *)ClipImage.bmptr)[ClipPos+(384/4)+0];
    ((int *)TileImage.bmptr)[13] = ((int *)ClipImage.bmptr)[ClipPos+(384/4)+1];
    ((int *)TileImage.bmptr)[14] = ((int *)ClipImage.bmptr)[ClipPos+(448/4)+0];
    ((int *)TileImage.bmptr)[15] = ((int *)ClipImage.bmptr)[ClipPos+(448/4)+1];
    SendMessage(TileForm->Handle, WM_PAINT, 0, 0);
    }
else
    {
    ((int *)ClipImage.bmptr)[ClipPos+0] = ((int *)TileImage.bmptr)[0];
    ((int *)ClipImage.bmptr)[ClipPos+1] = ((int *)TileImage.bmptr)[1];
    ((int *)ClipImage.bmptr)[ClipPos+(64/4)+0] = ((int *)TileImage.bmptr)[2];
    ((int *)ClipImage.bmptr)[ClipPos+(64/4)+1] = ((int *)TileImage.bmptr)[3];
    ((int *)ClipImage.bmptr)[ClipPos+(128/4)+0] = ((int *)TileImage.bmptr)[4];
    ((int *)ClipImage.bmptr)[ClipPos+(128/4)+1] = ((int *)TileImage.bmptr)[5];
    ((int *)ClipImage.bmptr)[ClipPos+(192/4)+0] = ((int *)TileImage.bmptr)[6];
    ((int *)ClipImage.bmptr)[ClipPos+(192/4)+1] = ((int *)TileImage.bmptr)[7];
    ((int *)ClipImage.bmptr)[ClipPos+(256/4)+0] = ((int *)TileImage.bmptr)[8];
    ((int *)ClipImage.bmptr)[ClipPos+(256/4)+1] = ((int *)TileImage.bmptr)[9];
    ((int *)ClipImage.bmptr)[ClipPos+(320/4)+0] = ((int *)TileImage.bmptr)[10];
    ((int *)ClipImage.bmptr)[ClipPos+(320/4)+1] = ((int *)TileImage.bmptr)[11];
    ((int *)ClipImage.bmptr)[ClipPos+(384/4)+0] = ((int *)TileImage.bmptr)[12];
    ((int *)ClipImage.bmptr)[ClipPos+(384/4)+1] = ((int *)TileImage.bmptr)[13];
    ((int *)ClipImage.bmptr)[ClipPos+(448/4)+0] = ((int *)TileImage.bmptr)[14];
    ((int *)ClipImage.bmptr)[ClipPos+(448/4)+1] = ((int *)TileImage.bmptr)[15];
    SendMessage(ClipForm->Handle, WM_PAINT, 0, 0);
    }
}
//---------------------------------------------------------------------------

