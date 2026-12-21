//---------------------------------------------------------------------------
#include <vcl.h>
#include <stdlib.h>
#pragma hdrstop

#include "tlayer.h"
#include "tlchild.h"
#include "kent.h"
#include "tltile.h"
#include "tlclip.h"
#include "tlpal.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;

extern Image123 TileImage;
extern int StartXTile;
extern int StartYTile;
extern int EndXTile;
extern int EndYTile;
int CopyWidth;
int CopyHeight;
char FGColor = 1;
char BGColor = 0;
void *CopyImage123;
void *FileHandle;
void *TilePatPointer;
unsigned long NumBytes;
char Buffer[256];

char Palette[] = {00*4,00*4,00*4,0,
                62*4,62*4,62*4,0,
                42*4,42*4,42*4,0,
                21*4,21*4,21*4,0,
                00*4,00*4,42*4,0,
                00*4,22*4,62*4,0,
                54*4,46*4,62*4,0,
                21*4,43*4,60*4,0,
                34*4,05*4,00*4,0,
                60*4,52*4,44*4,0,
                63*4,40*4,17*4,0,
                57*4,23*4,04*4,0,
                00*4,22*4,00*4,0,
                00*4,34*4,34*4,0,
                22*4,54*4,21*4,0,
                50*4,50*4,10*4,0};

int TileSizeTable[] = { 16, 16, 16, 32, 32, 32, 8, 24 };

Item *curitem;

//---------------------------------------------------------------------------

void UpdateTileWindow(void);
void UpdateTileWindow(void)
{
unsigned int BitIndex;
unsigned int FilePos = curitem->fileofs;
unsigned int BitMapPos = 0;
int TileData;

FilePos+=curitem->finetune;

char capt[256];
wsprintf(capt, "(%.8Xh)", FilePos);
curitem->child->Caption = capt;

for (int y=0; y<16; y++)    // Do 16 rows of tiles
    {
    for (int x=0; x<16; x++)    // Do 16 columns of tiles
        {
        if ((FilePos + (curitem->tilesize - 1)) >= curitem->fsize)
            break;
        switch(curitem->tilefmt)    // Draw one tile
            {
            case 0x00:  // NES
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos] + (((unsigned char *)curitem->fileptr)[8 + FilePos++] << 8);
                ((int *)curitem->bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)curitem->bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                BitMapPos+=128/4;
                }
            FilePos+=8;
            break;

            case 0x01:  // Game Boy
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos] + (((unsigned char *)curitem->fileptr)[FilePos + 1] << 8);
                ((int *)curitem->bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)curitem->bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                FilePos+=2;
                BitMapPos+=128/4;
                }
            break;

            case 0x02:  // Virtual Boy
            for (int a=0; a<8; a++)
                {
                TileData = (((unsigned char *)curitem->fileptr)[FilePos]) & 0x03;
                TileData |= (((((unsigned char *)curitem->fileptr)[FilePos]) >> 2) & 0x03) << 8;
                TileData |= (((((unsigned char *)curitem->fileptr)[FilePos]) >> 4) & 0x03) << 16;
                TileData |= (((((unsigned char *)curitem->fileptr)[FilePos++]) >> 6) & 0x03) << 24;
                ((int *)curitem->bmptr)[BitMapPos] = TileData;
                TileData = (((unsigned char *)curitem->fileptr)[FilePos]) & 0x03;
                TileData |= (((((unsigned char *)curitem->fileptr)[FilePos]) >> 2) & 0x03) << 8;
                TileData |= (((((unsigned char *)curitem->fileptr)[FilePos]) >> 4) & 0x03) << 16;
                TileData |= (((((unsigned char *)curitem->fileptr)[FilePos++]) >> 6) & 0x03) << 24;
                ((int *)curitem->bmptr)[BitMapPos+1] = TileData;
                BitMapPos+=128/4;
                }
            break;

            case 0x03:  // SNES
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos] + (((unsigned char *)curitem->fileptr)[FilePos + 1] << 8);
                ((int *)curitem->bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)curitem->bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos + 16] + (((unsigned char *)curitem->fileptr)[FilePos + 16 + 1] << 8);
                ((int *)curitem->bmptr)[BitMapPos] |= (((int *)TilePatPointer)[(BitIndex << 1) + 0]) << 2;
                ((int *)curitem->bmptr)[BitMapPos+1] |= (((int *)TilePatPointer)[(BitIndex << 1) + 1]) << 2;
                FilePos+=2;
                BitMapPos+=128/4;
                }
            FilePos+=16;
            break;

            case 0x04:  // Genesis
            for (int a=0; a<8; a++)
                {
                TileData = (((unsigned char *)curitem->fileptr)[FilePos+1] & 0x0F) << 24;
                TileData |= (((unsigned char *)curitem->fileptr)[FilePos+1] >> 4) << 16;
                TileData |= (((unsigned char *)curitem->fileptr)[FilePos] & 0x0F) << 8;
                TileData |= (((unsigned char *)curitem->fileptr)[FilePos] >> 4);
                ((int *)curitem->bmptr)[BitMapPos] = TileData;
                TileData = (((unsigned char *)curitem->fileptr)[FilePos+3] & 0x0F) << 24;
                TileData |= (((unsigned char *)curitem->fileptr)[FilePos+3] >> 4) << 16;
                TileData |= (((unsigned char *)curitem->fileptr)[FilePos+2] & 0x0F) << 8;
                TileData |= (((unsigned char *)curitem->fileptr)[FilePos+2] >> 4);
                ((int *)curitem->bmptr)[BitMapPos+1] = TileData;
                FilePos+=4;
                BitMapPos+=128/4;
                }
            break;

            case 0x05:  // SMS
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos] + (((unsigned char *)curitem->fileptr)[FilePos + 1] << 8);
                ((int *)curitem->bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)curitem->bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos + 2] + (((unsigned char *)curitem->fileptr)[FilePos + 2 + 1] << 8);
                ((int *)curitem->bmptr)[BitMapPos] |= (((int *)TilePatPointer)[(BitIndex << 1) + 0]) << 2;
                ((int *)curitem->bmptr)[BitMapPos+1] |= (((int *)TilePatPointer)[(BitIndex << 1) + 1]) << 2;
                FilePos+=4;
                BitMapPos+=128/4;
                }
            break;

            case 0x06:  // 1BPP
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos++];
                ((int *)curitem->bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)curitem->bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                BitMapPos+=128/4;
                }
            break;

            case 0x07:  // SNES 3BPP
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos + a + a] + (((unsigned char *)curitem->fileptr)[FilePos + a + a + 1] << 8);
                ((int *)curitem->bmptr)[BitMapPos] = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)curitem->bmptr)[BitMapPos+1] = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                BitIndex = ((unsigned char *)curitem->fileptr)[FilePos + a + 16];
                ((int *)curitem->bmptr)[BitMapPos] |= (((int *)TilePatPointer)[(BitIndex << 1) + 0]) << 2;
                ((int *)curitem->bmptr)[BitMapPos+1] |= (((int *)TilePatPointer)[(BitIndex << 1) + 1]) << 2;
                BitMapPos+=128/4;
                }
            FilePos+=24;
            break;
            }
        BitMapPos-=(128*8-8)/4; // Point to next column
        }
    BitMapPos+=(128*7)/4;   // Point to next row
    }

}

//---------------------------------------------------------------------------
__fastcall TForm1::TForm1(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TForm1::Open1Click(TObject *Sender)
{
if (OpenDialog1->Execute() == false) return;

// Create new MDI child window

TChild *child = new TChild(this);
(Item *)(child->Tag) = (Item *)GlobalAlloc(GMEM_FIXED, sizeof(Item));
curitem = (Item *)child->Tag;
curitem->child = child;

// Open file

wsprintf(curitem->fname, "%s", OpenDialog1->FileName);
FileHandle = CreateFile(curitem->fname,
                        GENERIC_READ,
                        NULL,
                        NULL,
                        OPEN_EXISTING,
                        FILE_ATTRIBUTE_NORMAL,
                        NULL);

// Retrieve filesize

curitem->fsize = GetFileSize(FileHandle, NULL);

// Attempt to allocate memory for file

curitem->fileptr = (char *)GlobalAlloc(GMEM_FIXED, curitem->fsize);
if (curitem->fileptr == NULL)
    {
    Application->MessageBox("Fatal error: Could not allocate memory for file.", "Error message", MB_OK);
    return;
    }

// Read contents of file

ReadFile(FileHandle,
        curitem->fileptr,
        curitem->fsize,
        &NumBytes,
        NULL);
CloseHandle(FileHandle);

// Set up bitmap header

curitem->bminfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
curitem->bminfo.bmiHeader.biWidth = 128;
curitem->bminfo.bmiHeader.biHeight = -128;
curitem->bminfo.bmiHeader.biPlanes = 1;
curitem->bminfo.bmiHeader.biBitCount = 8;
curitem->bminfo.bmiHeader.biCompression = BI_RGB;
curitem->bminfo.bmiHeader.biSizeImage = 0;
curitem->bminfo.bmiHeader.biClrUsed = 0;
curitem->bminfo.bmiHeader.biClrImportant = 0;

// Set up 16 color palette

memcpy(&curitem->bminfo.bmiColors, Palette, 16*4);

// Create bitmap

curitem->bmhnd = CreateDIBSection(GetDC(curitem->child->Handle),
                                (BITMAPINFO *)&curitem->bminfo,
                                DIB_RGB_COLORS,
                                &curitem->bmptr,
                                NULL,
                                NULL);

// Initialize various window variables

curitem->modified = false;
curitem->fileofs = 0;
curitem->finetune = 0;
curitem->virtwidth = 256;
curitem->virtheight = 256;
curitem->tilefmt = OpenDialog1->FilterIndex - 1;
curitem->tilesize = TileSizeTable[OpenDialog1->FilterIndex -1];
curitem->child->ScrollBar1->Position = 0;
curitem->child->ScrollBar1->Max = 1 + ((curitem->fsize - (curitem->tilesize << 8)) / (curitem->tilesize << 4));
curitem->child->Caption = ExtractFileName(OpenDialog1->FileName);

UpdateTileWindow();

// Show the newly created window

curitem->child->Show();

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Exit1Click(TObject *Sender)
{
Application->Terminate();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormCreate(TObject *Sender)
{

// Allocate memory for bit patterns

TilePatPointer = (char *)GlobalAlloc(GMEM_FIXED, 65536*8);
if (TilePatPointer == NULL)
    {
    Application->MessageBox("Fatal error: Unable to allocate memory for bit patterns.", "Error message", MB_OK);
    }

// Generate all possible bit patterns

char bp1;
char bp2;
int index = 0;

for (int a=0; a<65536; a++)
    {
    bp1 = a & 0xFF;
    bp2 = a >> 8;
    bp2 = _rotl(bp2, 1);
    for (int b=0; b<8; b++)
        {
        bp1 = _rotl(bp1, 1);
        bp2 = _rotl(bp2, 1);
        ((char *)TilePatPointer)[index++] = (bp1 & 1) | (bp2 & 2);
        }
    }

Form1->WindowState = wsMaximized;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Save1Click(TObject *Sender)
{
FileHandle = CreateFile(curitem->fname,
                        GENERIC_WRITE,
                        NULL,
                        NULL,
                        CREATE_ALWAYS,
                        FILE_ATTRIBUTE_NORMAL,
                        NULL);
WriteFile(FileHandle,
        curitem->fileptr,
        curitem->fsize,
        &NumBytes,
        NULL);
CloseHandle(FileHandle);

curitem->modified = false;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::File1Click(TObject *Sender)
{
Close1->Enabled = (MDIChildCount);
Save1->Enabled = (MDIChildCount);
SaveAs1->Enabled = (MDIChildCount);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormDestroy(TObject *Sender)
{
Item *item;
TChild *child;
for(int i=0; i< Form1->MDIChildCount; i++)
    {
    child = (TChild *)Form1->MDIChildren[i];
    item = (Item *)(child->Tag);
    DeleteObject(item->bmhnd);
    GlobalFree(item->fileptr);
    GlobalFree(item);
    }
GlobalFree(TilePatPointer);
if(CopyImage123 != NULL)
    GlobalFree(CopyImage123);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::SaveAs1Click(TObject *Sender)
{
if (SaveDialog1->Execute() == false) return;
wsprintf(curitem->fname, "%s", SaveDialog1->FileName);
curitem->child->Caption = ExtractFileName(SaveDialog1->FileName);
Save1Click(Sender);
}
//---------------------------------------------------------------------------
void __fastcall TForm1::N1x1Click(TObject *Sender)
{
curitem->virtwidth = 128;
curitem->virtheight = 128;
curitem->child->ClientWidth = 128 + 16;
curitem->child->ClientHeight = 128;
curitem->child->ScrollBar1->Height = 128;
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::N2x1Click(TObject *Sender)
{
curitem->virtwidth = 256;
curitem->virtheight = 256;
curitem->child->ClientWidth = 256 + 16;
curitem->child->ClientHeight = 256;
curitem->child->ScrollBar1->Height = 256;
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::N4x1Click(TObject *Sender)
{
curitem->virtwidth = 512;
curitem->virtheight = 512;
curitem->child->ClientWidth = 512 + 16;
curitem->child->ClientHeight = 512;
curitem->child->ScrollBar1->Height = 512;
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::NES1Click(TObject *Sender)
{
curitem->tilefmt = 0;
curitem->tilesize = 16;
curitem->child->ScrollBar1->Max = 1 + ((curitem->fsize - (curitem->tilesize << 8)) / (curitem->tilesize << 4));
UpdateTileWindow();
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::GameBoy1Click(TObject *Sender)
{
curitem->tilefmt = 1;
curitem->tilesize = 16;
curitem->child->ScrollBar1->Max = 1 + ((curitem->fsize - (curitem->tilesize << 8)) / (curitem->tilesize << 4));
UpdateTileWindow();
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::VirtualBoy1Click(TObject *Sender)
{
curitem->tilefmt = 2;
curitem->tilesize = 16;
curitem->child->ScrollBar1->Max = 1 + ((curitem->fsize - (curitem->tilesize << 8)) / (curitem->tilesize << 4));
UpdateTileWindow();
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::SegaMasterSystem1Click(TObject *Sender)
{
curitem->tilefmt = 5;
curitem->tilesize = 32;
curitem->child->ScrollBar1->Max = 1 + ((curitem->fsize - (curitem->tilesize << 8)) / (curitem->tilesize << 4));
UpdateTileWindow();
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::SuperNES1Click(TObject *Sender)
{
curitem->tilefmt = 3;
curitem->tilesize = 32;
curitem->child->ScrollBar1->Max = 1 + ((curitem->fsize - (curitem->tilesize << 8)) / (curitem->tilesize << 4));
UpdateTileWindow();
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Close1Click(TObject *Sender)
{
SendMessage(curitem->child->Handle, WM_CLOSE, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Window1Click(TObject *Sender)
{
Size1->Enabled = (MDIChildCount);
Format1->Enabled = (MDIChildCount);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Cascade1Click(TObject *Sender)
{
Cascade();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Tile1Click(TObject *Sender)
{
Tile();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::N1plane1Click(TObject *Sender)
{
curitem->tilefmt = 6;
curitem->tilesize = 8;
curitem->child->ScrollBar1->Max = 1 + ((curitem->fsize - (curitem->tilesize << 8)) / (curitem->tilesize << 4));
UpdateTileWindow();
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Horizontal1Click(TObject *Sender)
{
char buff[8];
for (int y=0; y<8; y++)
    {
    for (int x=0; x<8; x++)
        buff[x] = ((char *)TileImage.bmptr)[x + (y << 3)];
    for (int x=0; x<8; x++)
        ((char *)TileImage.bmptr)[x + (y << 3)] = buff[x ^ 7];
    }
SendMessage(TileForm->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Vertical1Click(TObject *Sender)
{
char buff[8*8];
memcpy(buff, TileImage.bmptr, 8*8);
for(int i=0; i<8; i++)
    memcpy(&((char *)TileImage.bmptr)[i << 3], &buff[(i ^ 7) << 3], 8);
SendMessage(TileForm->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Rotate901Click(TObject *Sender)
{
char buff[8*8];
memcpy(buff, TileImage.bmptr, 8*8);
for(int y=0; y<8; y++)
    for(int x=0; x<8; x++)
        ((char *)TileImage.bmptr)[(x << 3) + (y ^ 7)] = buff[(y << 3) + x];
SendMessage(TileForm->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Copy1Click(TObject *Sender)
{
CopyWidth = abs(EndXTile - StartXTile) + 1;
CopyHeight = abs(EndYTile - StartYTile) + 1;
if(CopyImage123 != NULL)
    GlobalFree(CopyImage123);
CopyImage123 = GlobalAlloc(GMEM_FIXED, (CopyWidth << 3) * (CopyHeight << 3));
}
//---------------------------------------------------------------------------

void __fastcall TForm1::SuperNES2Click(TObject *Sender)
{
curitem->tilefmt = 7;
curitem->tilesize = 24;
curitem->child->ScrollBar1->Max = 1 + ((curitem->fsize - (curitem->tilesize << 8)) / (curitem->tilesize << 4));
UpdateTileWindow();
SendMessage(curitem->child->Handle, WM_PAINT, 0, 0);
}
//---------------------------------------------------------------------------

