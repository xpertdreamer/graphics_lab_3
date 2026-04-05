#pragma once

#include "resource.h"
#include <vector>

// OwO UwU O.O
const wchar_t* IMG_FILE = L"img1.bmp";
const int IMG_SIZE = 150;

/*
* Containers for original and transformed bitmaps
* One array with 3 image per method 
* and last arrays array for task 6 (smooth)
*/
HBITMAP original = NULL;
HBITMAP grayScale = NULL;
HBITMAP redChan = NULL;
HBITMAP greenChan = NULL;
HBITMAP blueChan = NULL;
HBITMAP smooth3x3_pass1 = NULL;  
HBITMAP smooth3x3_pass2 = NULL;  
HBITMAP smooth3x3_pass3 = NULL;  
HBITMAP smooth5x5_pass1 = NULL;  
HBITMAP smooth5x5_pass2 = NULL;  
HBITMAP smooth5x5_pass3 = NULL;  

HBITMAP load_bmp(const wchar_t* name);
HBITMAP avg(HBITMAP src);
HBITMAP channel(HBITMAP src, int channel); 
HBITMAP smooth(HBITMAP src, int size, int passes);
void draw_img_and_hist(HDC hdc, HBITMAP img, int x, int y, const wchar_t* label);
HBITMAP create_empty_bm(int w, int h);