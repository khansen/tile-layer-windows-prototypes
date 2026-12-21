#include <array>
#include <cassert>
#include <cstdlib>
#include <cstring>

#define __fastcall
struct TObject {};
enum TMouseButton { mbLeft, mbRight };
enum TShiftState { noShift };
constexpr int WM_PAINT = 15, GMEM_FIXED = 0;
struct TTileForm {
    int Handle = 1;
    int paints = 0;
    void FormPaint(TObject *) { ++paints; }
    void FormMouseDown(TObject *, TMouseButton, TShiftState, int, int);
    void FormMouseMove(TObject *, TShiftState, int, int);
    void FormMouseUp(TObject *, TMouseButton, TShiftState, int, int);
} window;
TTileForm *TileForm = &window;
struct TForm1 {
    void Horizontal1Click(TObject *);
    void Vertical1Click(TObject *);
    void Rotate901Click(TObject *);
    void Copy1Click(TObject *);
};
std::array<char, 64> pixels;
struct Image { void *bmptr; } TileImage{pixels.data()};
TMouseButton button;
bool IsDrawing;
char FGColor = 3, BGColor = 1;
void *CopyImage123;
int StartXTile, StartYTile, EndXTile, EndYTile, CopyWidth, CopyHeight;
int bytes;
void *GlobalAlloc(int, int count) { bytes = count; return std::malloc(count); }
void GlobalFree(void *p) { std::free(p); }
void SendMessage(int handle, int msg, int, int) {
    assert(handle == window.Handle && msg == WM_PAINT);
    window.FormPaint(nullptr);
}

#include "../build/methods.inc"

int main() {
    TForm1 form;
    for (int i = 0; i < 64; ++i) pixels[i] = i;
    const auto original = pixels;
    form.Horizontal1Click(nullptr);
    for (int i = 0; i < 64; ++i) assert(pixels[i] == (i ^ 7));
    form.Horizontal1Click(nullptr);
    form.Vertical1Click(nullptr);
    for (int i = 0; i < 64; ++i) assert(pixels[i] == (i ^ 56));
    form.Vertical1Click(nullptr);
    form.Rotate901Click(nullptr);
    assert(pixels[7] == 0 && pixels[63] == 7);
    for (int i = 0; i < 3; ++i) form.Rotate901Click(nullptr);
    assert(pixels == original && window.paints == 8);

    char line[] = {0,1,2,3,0,1,2,3};
    assert(EncodeBitPlane(line, 0) == 0x55);
    assert(EncodeBitPlane(line, 1) == 0x33);
    StartXTile = 2; StartYTile = 9;
    EndXTile = 5; EndYTile = 11;
    form.Copy1Click(nullptr);
    assert(CopyWidth == 4 && CopyHeight == 3 && bytes == 4 * 3 * 64);
    EndXTile = 0; EndYTile = 8;
    form.Copy1Click(nullptr);
    assert(CopyWidth == 3 && CopyHeight == 2 && bytes == 3 * 2 * 64);
    GlobalFree(CopyImage123);

    pixels.fill(0);
    window.FormMouseDown(nullptr, mbLeft, noShift, 127, 127);
    window.FormMouseMove(nullptr, noShift, 16, 0);
    window.FormMouseMove(nullptr, noShift, -1, 16);
    window.FormMouseMove(nullptr, noShift, 128, 0);
    window.FormMouseUp(nullptr, mbLeft, noShift, 128, 128);
    window.FormMouseMove(nullptr, noShift, 0, 16);
    assert(pixels[63] == 3 && pixels[1] == 3 && pixels[7] == 0 && pixels[8] == 0);
    window.FormMouseDown(nullptr, mbRight, noShift, 0, 0);
    assert(pixels[0] == 1 && window.paints == 11);
}
