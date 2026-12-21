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
TChild *Child;

int StartXTile;
int StartYTile;
int EndXTile;
int EndYTile;
bool IsMarking;
extern Item *curitem;
extern void UpdateTileWindow(void);
extern void *TilePatPointer;
extern Image123 TileImage;

char EncodeBitPlane(char *buffer, int plane);
char EncodeBitPlane(char *buffer, int plane)
{
char data = 0;
for (int i=0; i<8; i++)
    data |= ((buffer[i] >> plane) & 1) << (i ^ 7);
return data;
}

//---------------------------------------------------------------------------
__fastcall TChild::TChild(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TChild::ScrollBar1Change(TObject *Sender)
{
curitem->fileofs = curitem->child->ScrollBar1->Position * (curitem->tilesize << 4);
UpdateTileWindow();
FormPaint(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TChild::FormPaint(TObject *Sender)
{
TChild *child;
Item *item;
HDC WinHDC;

for(int i=0; i< Form1->MDIChildCount; i++)
    {
    child = (TChild *)Form1->MDIChildren[i];
    item = (Item *)(child->Tag);
    WinHDC = GetDC(item->child->Handle);
    StretchDIBits(WinHDC,
                0,
                0,
                item->virtwidth,
                item->virtheight,
                0,
                0,
                128,
                128,
                item->bmptr,
                (BITMAPINFO *) &item->bminfo,
                DIB_RGB_COLORS,
                SRCCOPY);
    ReleaseDC(item->child->Handle, WinHDC);
    }

//Canvas->Pen->Color = clWhite;
//for (int i=1; i<16; i++)
//    {
//    Canvas->MoveTo(0,i * (curitem->virtwidth >> 4));
//    Canvas->LineTo(ClientWidth, i * (curitem->virtwidth >> 4));
//    Canvas->MoveTo(i * (curitem->virtwidth >> 4),0);
//    Canvas->LineTo(i * (curitem->virtwidth >> 4), ClientHeight);
//    }

}
//---------------------------------------------------------------------------


void __fastcall TChild::FormActivate(TObject *Sender)
{
TChild *child = (TChild *)Form1->ActiveMDIChild;
curitem = (Item *)(child->Tag);
}
//---------------------------------------------------------------------------

void __fastcall TChild::FormClose(TObject *Sender, TCloseAction &Action)
{
if (curitem->modified == true)
    {
    int Response = Application->MessageBox("ROM has been modified. Save changes?", "Program Request", MB_YESNO);
    if (Response == 6)  // Yes
        Form1->Save1Click(Sender);
    }
DeleteObject(curitem->bmhnd);
GlobalFree(curitem->fileptr);
GlobalFree(curitem);
Action = caFree;
}
//---------------------------------------------------------------------------

void __fastcall TChild::FormMouseDown(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
if (Button == 0)
    {
    StartXTile = X / (curitem->virtwidth >> 4);
    StartYTile = Y / (curitem->virtwidth >> 4);
    FormMouseMove(Sender, Shift, X, Y);

    int tilepos = (StartYTile << 4) + StartXTile;
    unsigned int FilePos = (tilepos * curitem->tilesize) + curitem->fileofs;
    FilePos+=curitem->finetune;
    int BitMapPos = 0;
    int BitIndex;
    int TileData;

    if (FilePos >= curitem->fsize)
        return;

    IsMarking = true;

    switch (curitem->tilefmt)
        {
        case 0x00:  // NES
        for (int a=0; a<8; a++)
            {
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos] + (((unsigned char *)curitem->fileptr)[8 + FilePos++] << 8);
            ((int *)TileImage.bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
            ((int *)TileImage.bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
            BitMapPos+=2;
            }
        break;

        case 0x01:  // GB
        for (int a=0; a<8; a++)
            {
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos] + (((unsigned char *)curitem->fileptr)[FilePos + 1] << 8);
            ((int *)TileImage.bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
            ((int *)TileImage.bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
            BitMapPos+=2;
            FilePos+=2;
            }
        break;

        case 0x02:  // VB
        for (int a=0; a<8; a++)
            {
            TileData = (((unsigned char *)curitem->fileptr)[FilePos]) & 0x03;
            TileData |= (((((unsigned char *)curitem->fileptr)[FilePos]) >> 2) & 0x03) << 8;
            TileData |= (((((unsigned char *)curitem->fileptr)[FilePos]) >> 4) & 0x03) << 16;
            TileData |= (((((unsigned char *)curitem->fileptr)[FilePos++]) >> 6) & 0x03) << 24;
            ((int *)TileImage.bmptr)[BitMapPos] = TileData;
            TileData = (((unsigned char *)curitem->fileptr)[FilePos]) & 0x03;
            TileData |= (((((unsigned char *)curitem->fileptr)[FilePos]) >> 2) & 0x03) << 8;
            TileData |= (((((unsigned char *)curitem->fileptr)[FilePos]) >> 4) & 0x03) << 16;
            TileData |= (((((unsigned char *)curitem->fileptr)[FilePos++]) >> 6) & 0x03) << 24;
            ((int *)TileImage.bmptr)[BitMapPos+1] = TileData;
            BitMapPos+=2;
            }
        break;

        case 0x03:  // SNES
        for (int a=0; a<8; a++)
            {
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos] + (((unsigned char *)curitem->fileptr)[FilePos + 1] << 8);
            ((int *)TileImage.bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
            ((int *)TileImage.bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos + 16] + (((unsigned char *)curitem->fileptr)[FilePos + 16 + 1] << 8);
            ((int *)TileImage.bmptr)[BitMapPos] |= (((int *)TilePatPointer)[(BitIndex << 1) + 0]) << 2;
            ((int *)TileImage.bmptr)[BitMapPos+1] |= (((int *)TilePatPointer)[(BitIndex << 1) + 1]) << 2;
            BitMapPos+=2;
            FilePos+=2;
            }
        break;

        case 0x04:  // Genesis
        for (int a=0; a<8; a++)
            {
            TileData = (((unsigned char *)curitem->fileptr)[FilePos+1] & 0x0F) << 24;
            TileData |= (((unsigned char *)curitem->fileptr)[FilePos+1] >> 4) << 16;
            TileData |= (((unsigned char *)curitem->fileptr)[FilePos] & 0x0F) << 8;
            TileData |= (((unsigned char *)curitem->fileptr)[FilePos] >> 4);
            ((int *)TileImage.bmptr)[BitMapPos] = TileData;
            TileData = (((unsigned char *)curitem->fileptr)[FilePos+3] & 0x0F) << 24;
            TileData |= (((unsigned char *)curitem->fileptr)[FilePos+3] >> 4) << 16;
            TileData |= (((unsigned char *)curitem->fileptr)[FilePos+2] & 0x0F) << 8;
            TileData |= (((unsigned char *)curitem->fileptr)[FilePos+2] >> 4);
            ((int *)TileImage.bmptr)[BitMapPos+1] = TileData;
            FilePos+=4;
            BitMapPos+=2;
            }
        break;

        case 0x05:  // SMS
        for (int a=0; a<8; a++)
            {
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos] + (((unsigned char *)curitem->fileptr)[FilePos + 1] << 8);
            ((int *)TileImage.bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
            ((int *)TileImage.bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos + 2] + (((unsigned char *)curitem->fileptr)[FilePos + 2 + 1] << 8);
            ((int *)TileImage.bmptr)[BitMapPos] |= (((int *)TilePatPointer)[(BitIndex << 1) + 0]) << 2;
            ((int *)TileImage.bmptr)[BitMapPos+1] |= (((int *)TilePatPointer)[(BitIndex << 1) + 1]) << 2;
            BitMapPos+=2;
            FilePos+=4;
            }
        break;

        case 0x06:  // 1BPP
        for (int a=0; a<8; a++)
            {
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos++];
            ((int *)TileImage.bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
            ((int *)TileImage.bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
            BitMapPos+=2;
            }
        break;

        case 0x07:  // SNES 3BPP
        for (int a=0; a<8; a++)
            {
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos + a + a] + (((unsigned char *)curitem->fileptr)[FilePos + a + a + 1] << 8);
            ((int *)TileImage.bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
            ((int *)TileImage.bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
            BitIndex = ((unsigned char *)curitem->fileptr)[FilePos + a + 16];
            ((int *)TileImage.bmptr)[BitMapPos] |= (((int *)TilePatPointer)[(BitIndex << 1) + 0]) << 2;
            ((int *)TileImage.bmptr)[BitMapPos+1] |= (((int *)TilePatPointer)[(BitIndex << 1) + 1]) << 2;
            BitMapPos+=2;
            }
        break;
        }

    SendMessage(TileForm->Handle, WM_PAINT, 0, 0);
    }
else
    {
    int tilepos = ((Y / (curitem->virtwidth >> 4)) << 4) + (X / (curitem->virtwidth >> 4));
    unsigned int FilePos = (tilepos * curitem->tilesize) + curitem->fileofs;
    FilePos+=curitem->finetune;
    
    switch(curitem->tilefmt)
        {
        case 0x00:  // NES
        for (int i=0; i<16; i++)
            ((char *)curitem->fileptr)[FilePos+i] = EncodeBitPlane(&((char *)TileImage.bmptr)[(i & 7) << 3], i >> 3);
        break;

        case 0x01:  // GB
        for (int i=0; i<16; i++)
            ((char *)curitem->fileptr)[FilePos+i] = EncodeBitPlane(&((char *)TileImage.bmptr)[(i >> 1) << 3], i & 1);
        break;

        case 0x02:  // VB
        for(int i=0; i<16; i++)
            {
            ((char *)curitem->fileptr)[FilePos+i] = 0;
            for (int x=0; x<4; x++)
                ((char *)curitem->fileptr)[FilePos+i] |= (((char *)TileImage.bmptr)[(i << 2) + x] & 3) << (x << 1);
            }
        break;

        case 0x03:  // SNES
        for (int i=0; i<32; i++)
            ((char *)curitem->fileptr)[FilePos+i] = EncodeBitPlane(&((char *)TileImage.bmptr)[((i & 15) >> 1) << 3], ((i >> 4) << 1) + (i & 1));
        break;

        case 0x04:  // Genesis
        for(int i=0; i<32; i++)
            {
            ((char *)curitem->fileptr)[FilePos+i] = ((char *)TileImage.bmptr)[i+i] << 4;
            ((char *)curitem->fileptr)[FilePos+i] |= ((char *)TileImage.bmptr)[i+i+1];
            }
        break;

        case 0x05:  // SMS
        for (int i=0; i<32; i++)
            ((char *)curitem->fileptr)[FilePos+i] = EncodeBitPlane(&((char *)TileImage.bmptr)[(i >> 2) << 3], i & 3);
        break;

        case 0x06:  // 1BPP
        for (int i=0; i<8; i++)
            ((char *)curitem->fileptr)[FilePos+i] = EncodeBitPlane(&((char *)TileImage.bmptr)[i << 3], 0);
        break;

        case 0x07:  // SNES 3BPP
        for (int i=0; i<16; i++)
            ((char *)curitem->fileptr)[FilePos+i] = EncodeBitPlane(&((char *)TileImage.bmptr)[(i >> 1) << 3], i & 1);
        for (int i=0; i<8; i++)
            ((char *)curitem->fileptr)[FilePos+i+16] = EncodeBitPlane(&((char *)TileImage.bmptr)[i << 3], 2);
        break;
        }
    UpdateTileWindow();
    FormPaint(Sender);
    curitem->modified = true;
    }
}
//---------------------------------------------------------------------------

void __fastcall TChild::FormMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
if(Button == 0)
    {
    IsMarking = false;
    }

}
//---------------------------------------------------------------------------

void __fastcall TChild::FormMouseMove(TObject *Sender, TShiftState Shift,
      int X, int Y)
{
if(IsMarking == false) return;

UpdateTileWindow();

EndXTile = (X / (curitem->virtwidth >> 4)) & 15;
EndYTile = (Y / (curitem->virtwidth >> 4)) & 15;

unsigned int BitMapPos = ((StartYTile << 3) << 7) + (StartXTile << 3);
BitMapPos = BitMapPos >> 2;
for(int y=0; y<(EndYTile - StartYTile)+1; y++)
    {
    for(int x=0; x<(EndXTile - StartXTile)+1; x++)
        {
        for(int b=0; b<8; b++)
            {
                ((int *)curitem->bmptr)[BitMapPos + (b << 5) + (x << 1) + 0] ^= 0x0F0F0F0F;
                ((int *)curitem->bmptr)[BitMapPos + (b << 5) + (x << 1) + 1] ^= 0x0F0F0F0F;
            }
        }
    BitMapPos += (128*8)/4;
    }
FormPaint(Sender);

}
//---------------------------------------------------------------------------

void __fastcall TChild::ScrollBar1KeyPress(TObject *Sender, char &Key)
{
if (Key == '-')
    {
    if (curitem->finetune == 0)
        {
        if (curitem->child->ScrollBar1->Position == 0)
            return;
        curitem->finetune = (curitem->tilesize << 4) - 1;
        curitem->child->ScrollBar1->Position--;
        }
    else
        curitem->finetune--;
    }
else if (Key == '+')
    {
    if (curitem->finetune == (curitem->tilesize << 4) - 1)
        {
        if (curitem->child->ScrollBar1->Position == curitem->child->ScrollBar1->Max)
            return;
        curitem->finetune = 0;
        curitem->child->ScrollBar1->Position++;
        }
    else
        curitem->finetune++;
    }

ScrollBar1Change(Sender);
}
//---------------------------------------------------------------------------

