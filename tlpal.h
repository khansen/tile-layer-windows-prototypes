//---------------------------------------------------------------------------
#ifndef tlpalH
#define tlpalH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <ExtCtrls.hpp>
#include <Dialogs.hpp>
//---------------------------------------------------------------------------
class TPaletteForm : public TForm
{
__published:	// IDE-managed Components
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *Label4;
    TLabel *Label5;
    TLabel *Label6;
    TLabel *Label7;
    TLabel *Label8;
    TLabel *Label9;
    TLabel *Label10;
    TLabel *Label11;
    TLabel *Label12;
    TLabel *Label13;
    TLabel *Label14;
    TLabel *Label15;
    TLabel *Label16;
    TColorDialog *ColorDialog1;
    TLabel *BackLabel;
    TLabel *FrontLabel;
    void __fastcall Label1DblClick(TObject *Sender);
    void __fastcall Label1MouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    
private:	// User declarations
public:		// User declarations
    __fastcall TPaletteForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TPaletteForm *PaletteForm;
//---------------------------------------------------------------------------
#endif
