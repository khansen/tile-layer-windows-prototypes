typedef struct {
    BITMAPINFOHEADER bmiHeader;
    RGBQUAD          bmiColors[256];
    } IMAGEINFO123;

typedef struct item{
char fname[256];
unsigned int fileofs;
unsigned int finetune;
unsigned int fsize;
bool modified;
int tilefmt;
int tilesize;
int virtwidth;
int virtheight;
void *bmptr;
void *bmhnd;
void *fileptr;
IMAGEINFO123 bminfo;
TChild *child;
struct item *next;
RECT childrect;
HDC workhdc;
HBITMAP bmp;
} Item;
typedef Item *Itemptr;
typedef Itemptr *Itemref;

typedef struct image123{
void *bmptr;
void *bmhnd;
IMAGEINFO123 bminfo;
} Image123;
