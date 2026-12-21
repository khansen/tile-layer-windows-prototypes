//---------------------------------------------------------------------------
#ifndef tlchildH
#define tlchildH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
//---------------------------------------------------------------------------
class TChild : public TForm
{
__published:	// IDE-managed Components
    TScrollBar *ScrollBar1;
    void __fastcall ScrollBar1Change(TObject *Sender);
    void __fastcall FormPaint(TObject *Sender);
    
    void __fastcall FormActivate(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall FormMouseUp(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
    void __fastcall FormMouseMove(TObject *Sender, TShiftState Shift,
          int X, int Y);
    void __fastcall ScrollBar1KeyPress(TObject *Sender, char &Key);
private:	// User declarations
public:		// User declarations
    __fastcall TChild(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TChild *Child;
//---------------------------------------------------------------------------
#endif
