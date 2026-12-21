//---------------------------------------------------------------------------
#ifndef tlayerH
#define tlayerH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Menus.hpp>
#include <Dialogs.hpp>
//---------------------------------------------------------------------------
class TForm1 : public TForm
{
__published:	// IDE-managed Components
    TMainMenu *MainMenu1;
    TMenuItem *File1;
    TMenuItem *Open1;
    TMenuItem *Exit1;
    TOpenDialog *OpenDialog1;
    TMenuItem *Save1;
    TMenuItem *N1;
    TSaveDialog *SaveDialog1;
    TMenuItem *SaveAs1;
    TMenuItem *Window1;
    TMenuItem *Size1;
    TMenuItem *N1x1;
    TMenuItem *N2x1;
    TMenuItem *N4x1;
    TMenuItem *Format1;
    TMenuItem *NES1;
    TMenuItem *GameBoy1;
    TMenuItem *VirtualBoy1;
    TMenuItem *SegaMasterSystem1;
    TMenuItem *SuperNES1;
    TMenuItem *Close1;
    TMenuItem *Cascade1;
    TMenuItem *Tile1;
    TMenuItem *N1plane1;
    TMenuItem *Tile2;
    TMenuItem *Flip1;
    TMenuItem *Rotate901;
    TMenuItem *Horizontal1;
    TMenuItem *Vertical1;
    TMenuItem *Edit1;
    TMenuItem *Copy1;
    TMenuItem *Paste1;
    TMenuItem *N2BPP1;
    TMenuItem *N3BPP1;
    TMenuItem *N4BPP1;
    TMenuItem *SuperNES2;
    TMenuItem *SuperNES3;
    void __fastcall Open1Click(TObject *Sender);
    void __fastcall Exit1Click(TObject *Sender);
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall Save1Click(TObject *Sender);
    void __fastcall File1Click(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall SaveAs1Click(TObject *Sender);
    void __fastcall N1x1Click(TObject *Sender);
    void __fastcall N2x1Click(TObject *Sender);
    void __fastcall N4x1Click(TObject *Sender);
    void __fastcall NES1Click(TObject *Sender);
    void __fastcall GameBoy1Click(TObject *Sender);
    void __fastcall VirtualBoy1Click(TObject *Sender);
    void __fastcall SegaMasterSystem1Click(TObject *Sender);
    void __fastcall SuperNES1Click(TObject *Sender);
    void __fastcall Close1Click(TObject *Sender);
    void __fastcall Window1Click(TObject *Sender);
    void __fastcall Cascade1Click(TObject *Sender);
    void __fastcall Tile1Click(TObject *Sender);
    void __fastcall N1plane1Click(TObject *Sender);
    void __fastcall Horizontal1Click(TObject *Sender);
    void __fastcall Vertical1Click(TObject *Sender);
    void __fastcall Rotate901Click(TObject *Sender);
    void __fastcall Copy1Click(TObject *Sender);
    void __fastcall SuperNES2Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
