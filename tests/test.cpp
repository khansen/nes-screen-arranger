#include "graphics.h"
#include "../nesimage.h"

enum TMouseButton { mbLeft, mbRight };
enum TShiftState { noShift };
struct TMainForm : TForm {
    TNESImage *NESImage = nullptr;
    unsigned char DrawTile = 0;
    void FormMouseDown(TObject *, TMouseButton, TShiftState, int, int);
};

#include "../build/methods.inc"

int main() {
    TMainForm form;
    auto click = [&](int x, int y, TMouseButton button = mbLeft) {
        form.FormMouseDown(nullptr, button, noShift, x, y);
    };
    click(0, 0);
    TNESImage image(&form);
    form.NESImage = &image;
    image.RenderImage();
    assert(paints == 1 && contexts == 0);
    for (int i = 0; i < 256 * 240; ++i) assert(pixels[i] == 0);

    form.DrawTile = 5;
    image.CHRData[5 * 16] = 0x90;
    image.CHRData[5 * 16 + 8] = 0x50;
    image.AttribTable[0] = 0xe4;
    image.Palette[1] = 0x81;
    click(7, 7);
    assert(image.NameTable[0] == 5);
    assert(pixels[0] == 1 && pixels[1] == 2 && pixels[2] == 0 && pixels[3] == 3);
    assert(pixels[16] == 4 && pixels[16 * 256] == 8 && pixels[16 * 256 + 16] == 12);
    assert(palette[1].red == 39 && palette[1].green == 27 && palette[1].blue == 143);

    click(255, 239);
    assert(image.NameTable[959] == 5 && pixels[232 * 256 + 248] == 1);
    click(256, 0);
    click(0, 240);
    click(-1, 7);
    click(8, -1);
    click(8, 8, mbRight);
    assert(paints == 3 && !image.NameTable[32] && !image.NameTable[33]);
    assert(contexts == 0);
}
