//---------------------------------------------------------------------------
#include <vcl.h>
#include <stdlib.h>
#pragma hdrstop

#include "tlayer.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TForm1 *Form1;

bool FileLoaded = false;
void *FileHandle;
void *FilePointer;
void *TilePatPointer;
unsigned long NumBytes;
unsigned int FileOffset;
int TileFormat;
int FileSize;
char Buffer[256];

typedef struct {
    BITMAPINFOHEADER bmiHeader;
    RGBQUAD          bmiColors[256];
    } IMAGEINFO123;

IMAGEINFO123 BitMapInfo1;
void *BitMapPointer1;
void *BitMapHandle1;

char Palette[] = {00*4,00*4,00*4,0,
                21*4,21*4,21*4,0,
                42*4,42*4,42*4,0,
                62*4,62*4,62*4,0,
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

int VirtualWidth = 512;
int VirtualHeight = 512;

//---------------------------------------------------------------------------

void UpdateTileWindow(void);
void UpdateTileWindow(void)
{
unsigned int BitIndex;
unsigned int FilePos = FileOffset;
unsigned int BitMapPos = 0;
unsigned int TempBitMapPos = 0;
int TileData;

for (int y=0; y<16; y++)
    {
    for (int x=0; x<16; x++)
        {
        TempBitMapPos = BitMapPos;
        switch(TileFormat)
            {
            case 0x00:
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)FilePointer)[FilePos] + (((unsigned char *)FilePointer)[FilePos + 8] << 8);
                TileData = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)BitMapPointer1)[TempBitMapPos+0] = TileData;
                TileData = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                ((int *)BitMapPointer1)[TempBitMapPos+1] = TileData;
                FilePos++;
                TempBitMapPos+=128/4;
                }
            FilePos+=8;
            break;

            case 0x01:
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)FilePointer)[FilePos] + (((unsigned char *)FilePointer)[FilePos + 1] << 8);
                TileData = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)BitMapPointer1)[TempBitMapPos+0] = TileData;
                TileData = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                ((int *)BitMapPointer1)[TempBitMapPos+1] = TileData;
                FilePos+=2;
                TempBitMapPos+=128/4;
                }
            break;

            case 0x03:
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)FilePointer)[FilePos] + (((unsigned char *)FilePointer)[FilePos + 1] << 8);
                TileData = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)BitMapPointer1)[TempBitMapPos+0] = TileData;
                TileData = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                ((int *)BitMapPointer1)[TempBitMapPos+1] = TileData;
                BitIndex = ((unsigned char *)FilePointer)[FilePos + 2] + (((unsigned char *)FilePointer)[FilePos + 2 + 1] << 8);
                TileData = (((int *)TilePatPointer)[(BitIndex << 1) + 0]) << 2;
                ((int *)BitMapPointer1)[TempBitMapPos+0] |= TileData;
                TileData = (((int *)TilePatPointer)[(BitIndex << 1) + 1]) << 2;
                ((int *)BitMapPointer1)[TempBitMapPos+1] |= TileData;
                FilePos+=4;
                TempBitMapPos+=128/4;
                }
            break;

            case 0x04:
            for (int a=0; a<8; a++)
                {
                BitIndex = ((unsigned char *)FilePointer)[FilePos] + (((unsigned char *)FilePointer)[FilePos + 1] << 8);
                TileData = ((int *)TilePatPointer)[(BitIndex << 1) + 0];
                ((int *)BitMapPointer1)[TempBitMapPos+0] = TileData;
                TileData = ((int *)TilePatPointer)[(BitIndex << 1) + 1];
                ((int *)BitMapPointer1)[TempBitMapPos+1] = TileData;
                BitIndex = ((unsigned char *)FilePointer)[FilePos + 16] + (((unsigned char *)FilePointer)[FilePos + 16 + 1] << 8);
                TileData = (((int *)TilePatPointer)[(BitIndex << 1) + 0]) << 2;
                ((int *)BitMapPointer1)[TempBitMapPos+0] |= TileData;
                TileData = (((int *)TilePatPointer)[(BitIndex << 1) + 1]) << 2;
                ((int *)BitMapPointer1)[TempBitMapPos+1] |= TileData;
                FilePos+=2;
                TempBitMapPos+=128/4;
                }
            FilePos+=16;
            break;
            }
        BitMapPos+=8/4;
        }
    BitMapPos+=(128*7)/4;
    }

HDC WinHDC;
WinHDC = GetDC(Form1->Handle);
StretchDIBits(WinHDC,
            0,
            0,
            VirtualWidth,
            VirtualHeight,
            0,
            0,
            128,
            128,
            BitMapPointer1,
            (BITMAPINFO *) &BitMapInfo1,
            DIB_RGB_COLORS,
            SRCCOPY);
ReleaseDC(Form1->Handle, WinHDC);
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
if (FileLoaded == true)
    GlobalFree(FilePointer);
wsprintf(Buffer, "%s", OpenDialog1->FileName);
FileHandle = CreateFile(Buffer,
                        GENERIC_READ,
                        NULL,
                        NULL,
                        OPEN_EXISTING,
                        FILE_ATTRIBUTE_NORMAL,
                        NULL);
FileSize = GetFileSize(FileHandle, NULL);
FilePointer = (char *)GlobalAlloc(GMEM_FIXED, FileSize);
ReadFile(FileHandle,
        FilePointer,
        FileSize,
        &NumBytes,
        NULL);
CloseHandle(FileHandle);
FileLoaded = true;
ScrollBar1->Position = 0;
ScrollBar1->Max = FileSize / 256;
TileFormat = OpenDialog1->FilterIndex - 1;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::Exit1Click(TObject *Sender)
{
Application->Terminate();
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormCreate(TObject *Sender)
{

// Set up bitmap header

BitMapInfo1.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
BitMapInfo1.bmiHeader.biWidth = 128;
BitMapInfo1.bmiHeader.biHeight = -128;
BitMapInfo1.bmiHeader.biPlanes = 1;
BitMapInfo1.bmiHeader.biBitCount = 8;
BitMapInfo1.bmiHeader.biCompression = BI_RGB;
BitMapInfo1.bmiHeader.biSizeImage = 0;
BitMapInfo1.bmiHeader.biClrUsed = 0;
BitMapInfo1.bmiHeader.biClrImportant = 0;

// Set up 16 color palette

memcpy(&BitMapInfo1.bmiColors, Palette, 16*4);

// Create bitmap

BitMapHandle1 = CreateDIBSection(GetDC(Form1->Handle),
                                (BITMAPINFO *)&BitMapInfo1,
                                DIB_RGB_COLORS,
                                &BitMapPointer1,
                                NULL,
                                NULL);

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

}
//---------------------------------------------------------------------------

void __fastcall TForm1::Save1Click(TObject *Sender)
{
wsprintf(Buffer, "%s", OpenDialog1->FileName);
FileHandle = CreateFile(Buffer,
                        GENERIC_WRITE,
                        NULL,
                        NULL,
                        CREATE_ALWAYS,
                        FILE_ATTRIBUTE_NORMAL,
                        NULL);
WriteFile(FileHandle,
        FilePointer,
        FileSize,
        &NumBytes,
        NULL);
CloseHandle(FileHandle);

}
//---------------------------------------------------------------------------

void __fastcall TForm1::File1Click(TObject *Sender)
{
Save1->Enabled = FileLoaded;
SaveAs1->Enabled = FileLoaded;
}
//---------------------------------------------------------------------------

void __fastcall TForm1::FormDestroy(TObject *Sender)
{
if (FileLoaded == true)
    GlobalFree(FilePointer);
GlobalFree(TilePatPointer);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::SaveAs1Click(TObject *Sender)
{
if (SaveDialog1->Execute() == false) return;
wsprintf(Buffer, "%s", SaveDialog1->FileName);
FileHandle = CreateFile(Buffer,
                        GENERIC_WRITE,
                        NULL,
                        NULL,
                        CREATE_ALWAYS,
                        FILE_ATTRIBUTE_NORMAL,
                        NULL);
WriteFile(FileHandle,
        FilePointer,
        FileSize,
        &NumBytes,
        NULL);
CloseHandle(FileHandle);
}
//---------------------------------------------------------------------------

void __fastcall TForm1::ScrollBar1Change(TObject *Sender)
{
FileOffset = ScrollBar1->Position * 256;
UpdateTileWindow();
}
//---------------------------------------------------------------------------

