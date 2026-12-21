//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop
USERES("tlayer1.res");
USEFORM("tlayer.cpp", Form1);
USEFORM("tlchild.cpp", Child);
USEFORM("tltile.cpp", TileForm);
USEFORM("tlclip.cpp", ClipForm);
USEFORM("tlpal.cpp", PaletteForm);
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    try
    {
        Application->Initialize();
        Application->CreateForm(__classid(TForm1), &Form1);
        Application->CreateForm(__classid(TTileForm), &TileForm);
        Application->CreateForm(__classid(TClipForm), &ClipForm);
        Application->CreateForm(__classid(TPaletteForm), &PaletteForm);
        Application->Run();
    }
    catch (Exception &exception)
    {
        Application->ShowException(&exception);
    }
    return 0;
}
//---------------------------------------------------------------------------
