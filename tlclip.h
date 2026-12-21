//---------------------------------------------------------------------------
#ifndef tlclipH
#define tlclipH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
//---------------------------------------------------------------------------
class TClipForm : public TForm
{
__published:	// IDE-managed Components
    void __fastcall FormCreate(TObject *Sender);
    void __fastcall FormPaint(TObject *Sender);
    void __fastcall FormMouseDown(TObject *Sender, TMouseButton Button,
          TShiftState Shift, int X, int Y);
private:	// User declarations
public:		// User declarations
    __fastcall TClipForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TClipForm *ClipForm;
//---------------------------------------------------------------------------
#endif
