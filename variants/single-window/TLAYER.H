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
    TScrollBar *ScrollBar1;
    void __fastcall Open1Click(TObject *Sender);
    void __fastcall Exit1Click(TObject *Sender);
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall Save1Click(TObject *Sender);
    void __fastcall File1Click(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall SaveAs1Click(TObject *Sender);
    void __fastcall ScrollBar1Change(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TForm1(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm1 *Form1;
//---------------------------------------------------------------------------
#endif
