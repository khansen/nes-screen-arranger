typedef struct {
BITMAPINFOHEADER bmiHeader;
RGBQUAD          bmiColors[256];
} BITMAPINFO123;

typedef struct {
void *bmptr;
void *bmhnd;
BITMAPINFO123 bminfo;
} Bitmap123;

class TNESImage {
private:
void *TilePatterns;
Bitmap123 Bitmap;
TForm *Form;
unsigned char RGBPalette[16*4];

public:
TNESImage(TForm *frm);    // Constructor
~TNESImage();       // Destructor
void RenderImage(void);
void Paint(void);
unsigned char NameTable[32*30];
unsigned char AttribTable[8*8];
unsigned char Palette[16];
unsigned char CHRData[256*16];
};

//----------------------------------------------------------------------------

TNESImage::TNESImage(TForm *frm)
{
Form = frm;
memset(NameTable, 0, sizeof(NameTable));
memset(AttribTable, 0, sizeof(AttribTable));
memset(Palette, 0, sizeof(Palette));
memset(CHRData, 0, sizeof(CHRData));

// Allocate memory for bit patterns

TilePatterns = (unsigned char *)GlobalAlloc(GMEM_FIXED, 65536*8);
if (TilePatterns == NULL)
    {
    throw Exception("Unable to allocate memory for bit patterns.");
    }

// Generate all possible bit patterns

int index = 0;
for (int a=0; a<65536; a++)
    for (int bit=7; bit>=0; bit--)
        ((unsigned char *)TilePatterns)[index++] =
            (unsigned char)(((a >> bit) & 1) | (((a >> (bit + 8)) & 1) << 1));

// Set up bitmap header

Bitmap.bminfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
Bitmap.bminfo.bmiHeader.biWidth = 256;
Bitmap.bminfo.bmiHeader.biHeight = -240;
Bitmap.bminfo.bmiHeader.biPlanes = 1;
Bitmap.bminfo.bmiHeader.biBitCount = 8;
Bitmap.bminfo.bmiHeader.biCompression = BI_RGB;
Bitmap.bminfo.bmiHeader.biSizeImage = 0;
Bitmap.bminfo.bmiHeader.biClrUsed = 0;
Bitmap.bminfo.bmiHeader.biClrImportant = 0;

// Create bitmap

HDC dc = GetDC(Form->Handle);
Bitmap.bmhnd = CreateDIBSection(dc,
                                (BITMAPINFO *)&Bitmap.bminfo,
                                DIB_RGB_COLORS,
                                &Bitmap.bmptr,
                                NULL,
                                0);
ReleaseDC(Form->Handle, dc);
if (!Bitmap.bmhnd)
    {
    GlobalFree(TilePatterns);
    throw Exception("Unable to create bitmap.");
    }
};

//----------------------------------------------------------------------------

TNESImage::~TNESImage()
{
GlobalFree(TilePatterns);
DeleteObject(Bitmap.bmhnd);
};

//----------------------------------------------------------------------------

void TNESImage::Paint(void)
{
HDC WinHDC = GetDC(Form->Handle);
StretchDIBits(WinHDC,
                0,
                0,
                256,
                240,
                0,
                0,
                256,
                240,
                Bitmap.bmptr,
                (BITMAPINFO *) &Bitmap.bminfo,
                DIB_RGB_COLORS,
                SRCCOPY);
ReleaseDC(Form->Handle, WinHDC);
};

//----------------------------------------------------------------------------

void TNESImage::RenderImage(void)
{
unsigned int BitMapPos;
unsigned int BitIndex;
unsigned char *TilePtr;
unsigned char Tile;
unsigned char Attrib;
unsigned char Pal;
unsigned int TileAdd;

for (int y=0; y<30; y++)
    {
    for (int x=0; x<32; x++)
        {
        BitMapPos = (y << 9) + (x << 1);
        Tile = NameTable[(y << 5) + x];
        TilePtr = &CHRData[Tile << 4];
        Attrib = AttribTable[((y & 0xFC) << 1) + (x >> 2)];
        Pal = (unsigned char)((Attrib >> (((y & 2) << 1) + (x & 2))) & 3);
        TileAdd = (Pal << 2) + ((Pal << 2) << 8) + ((Pal << 2) << 16) + ((Pal << 2) << 24);
        for (int a=0; a<8; a++) // Do eight lines
            {
            BitIndex = TilePtr[a] + (TilePtr[a+8] << 8);
            ((int *)Bitmap.bmptr)[BitMapPos] = ((int *)TilePatterns)[BitIndex << 1] + TileAdd;
            ((int *)Bitmap.bmptr)[BitMapPos+1] = ((int *)TilePatterns)[(BitIndex << 1) + 1] + TileAdd;
            BitMapPos += 256/4;
            }
        }
    }

// Create RGB palette from NES palette

unsigned char NESColors[] = {
    117, 117, 117, 0,
     39,  27, 143, 0,
      0,   0, 171, 0,
     71,   0, 159, 0,
    143,   0, 119, 0,
    171,   0,  19, 0,
    167,   0,   0, 0,
    127,  11,   0, 0,
     67,  47,   0, 0,
      0,  71,   0, 0,
      0,  81,   0, 0,
      0,  63,  23, 0,
     27,  63,  95, 0,
      0,   0,   0, 0,
      0,   0,   0, 0,
      0,   0,   0, 0,
    188, 188, 188, 0,
      0, 115, 239, 0,
     35,  59, 239, 0,
    131,   0, 243, 0,
    191,   0, 191, 0,
    231,   0,  91, 0,
    219,  43,   0, 0,
    203,  79,  15, 0,
    139, 115,   0, 0,
      0, 151,   0, 0,
      0, 171,   0, 0,
      0, 147,  59, 0,
      0, 131, 139, 0,
      0,   0,   0, 0,
      0,   0,   0, 0,
      0,   0,   0, 0,
    255, 255, 255, 0,
     63, 191, 255, 0,
     95, 151, 255, 0,
    167, 139, 253, 0,
    247, 123, 255, 0,
    255, 119, 183, 0,
    255, 119,  99, 0,
    255, 155,  59, 0,
    243, 191,  63, 0,
    131, 211,  19, 0,
     79, 223,  75, 0,
     88, 248, 152, 0,
      0, 235, 219, 0,
      0,   0,   0, 0,
      0,   0,   0, 0,
      0,   0,   0, 0,
    255, 255, 255, 0,
    171, 231, 255, 0,
    199, 215, 255, 0,
    215, 203, 255, 0,
    255, 199, 255, 0,
    255, 199, 219, 0,
    255, 191, 179, 0,
    255, 219, 171, 0,
    255, 231, 163, 0,
    227, 255, 163, 0,
    171, 243, 191, 0,
    179, 255, 207, 0,
    159, 255, 243, 0,
      0,   0,   0, 0,
      0,   0,   0, 0,
      0,   0,   0, 0
    };

unsigned char Color;
unsigned char R,G,B;

for (int i=0; i<16; i++)
    {
    Color = Palette[i] & 0x3F;
    R = NESColors[(Color << 2) + 0];
    RGBPalette[(i << 2) + 2] = R;
    G = NESColors[(Color << 2) + 1];
    RGBPalette[(i << 2) + 1] = G;
    B = NESColors[(Color << 2) + 2];
    RGBPalette[(i << 2) + 0] = B;
    RGBPalette[(i << 2) + 3] = 0;
    }

memcpy(&Bitmap.bminfo.bmiColors, RGBPalette, 16*4);
Paint();
};
