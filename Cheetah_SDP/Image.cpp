#include	<windows.h>
#include	<stdio.h>
#include	<string.h>
#include	<TCHAR.h>
#include	<io.h>
#include	"HVS_JPEGLib.h"
#include	"Image.h"
#include	"main.h"
#include	"dlgAgingTest.h"

//-------------------------------------------------------------------------------------------------------------
//--------------------------------------------  CImage class   ------------------------------------------------
//-------------------------------------------------------------------------------------------------------------

CImage::CImage()
{
	m_DispMaxX = MAX_DATA_X;
	m_DispMaxY = MAX_DATA_Y;
	m_bMakeMemory = FALSE;
	m_nBitErrorCount = 0;
	memset(&rect, 0, sizeof(RECT));
}

CImage::~CImage()
{

}

BOOL CImage::SaveImageToFile(HWND hDlg, HBITMAP hbit, int sizeX, int sizeY)
{
	OPENFILENAME	 SFN;
	char			 lpstrFile[MAX_PATH];
	char			 SaveFileMessage[MAX_PATH] = { 0 };
	FILE* fp;

	wsprintf(lpstrFile, "Image");
	memset(&SFN, 0, sizeof(OPENFILENAME));
	SFN.lStructSize = sizeof(OPENFILENAME);
	SFN.hwndOwner = hDlg;
	SFN.lpstrFilter = "jpg file(*.jpg)\0*.jpg\0raw file(*.raw)\0*.raw\0unpacked raw file(*.raw)\0*.raw \0";
	SFN.lpstrFile = lpstrFile;
	SFN.nMaxFile = MAX_PATH;

	if (!GetSaveFileName(&SFN))
		return FALSE;

	if (_access(lpstrFile, 0) == 0)
	{
		wsprintf(SaveFileMessage, "%s is already exists.Do you want replace it?", lpstrFile);
		if (MessageBox(hDlg, SaveFileMessage, "Save as", MB_YESNO | MB_ICONWARNING) == IDNO)
			return FALSE;
		if (_access(lpstrFile, 6) == -1)
		{
			MessageBox(hDlg, "Could not save a file.", "File save error", MB_OK | MB_ICONSTOP);
			return FALSE;
		}
	}

	if (SFN.nFilterIndex == 1)
	{			//SAVE JPG
		strcat_s(lpstrFile, MAX_PATH, ".jpg");
		if (!SaveToJpeg((BYTE*)gpBmpBuffer, lpstrFile, sizeX, sizeY, 100))
		{
			ListOut("Fail : jpg save fail");
			return FALSE;
		}
	}
	else if (SFN.nFilterIndex == 2)
	{
		strcat_s(lpstrFile, MAX_PATH, ".raw");

		if (fopen_s(&fp, lpstrFile, "wb"))
			return FALSE;

		if (gClsCheetahBdCnt.GetDataFormat() == 8)
			fwrite(gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop()), sizeof(char), gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeY(), fp);
		else
			fwrite(gpRawBuffer + (gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeOffsetTop() * 2), sizeof(WORD), gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeY(), fp);

		fclose(fp);
	}
	else if (SFN.nFilterIndex == 3)
	{
		strcat_s(lpstrFile, MAX_PATH, ".raw");

		if (fopen_s(&fp, lpstrFile, "wb"))
			return FALSE;

		fwrite(gpDataBuffer, 1, gClsCheetahBdCnt.GetSizeX() * gClsCheetahBdCnt.GetSizeY() * gClsCheetahBdCnt.GetDataFormat() / 8, fp);

		fclose(fp);
	}

	return TRUE;
}

void CImage::RawToBmp(int iMode, BYTE* pRawBuffer, BYTE* pBmpBuffer, int size_x, int size_y)
{
	LPBYTE		pImageData, pImageTemp, pImageTemp1;
	BYTE		r, g, b;
	int			i, j;
	BOOL		bInterpolation = TRUE; //FALSE;

	pImageData = pRawBuffer + size_x * (size_y - 1);
	//pImageData = pRawBuffer;

	switch (iMode) {
	case 5:  //BlackWhite
		for (i = 0; i < size_y; i += 2) {
			pImageTemp = pImageData;
			for (j = 0; j < size_x; j += 2) {
				*pBmpBuffer++ = *pImageTemp;  // B
				*pBmpBuffer++ = *pImageTemp;  // G
				*pBmpBuffer++ = *pImageTemp;  // R
				pImageTemp++;

				*pBmpBuffer++ = *pImageTemp;  // B
				*pBmpBuffer++ = *pImageTemp;  // G
				*pBmpBuffer++ = *pImageTemp;  // R
				pImageTemp++;
			}

			pImageData += size_x;
			pImageTemp = pImageData;
			for (j = 0; j < size_x; j += 2) {
				*pBmpBuffer++ = *pImageTemp;	// B
				*pBmpBuffer++ = *pImageTemp;	// G
				*pBmpBuffer++ = *pImageTemp;	// R
				pImageTemp++;

				*pBmpBuffer++ = *pImageTemp;	// B
				*pBmpBuffer++ = *pImageTemp;	// G
				*pBmpBuffer++ = *pImageTemp;	// R
				pImageTemp++;
			}
			pImageData += size_x;
		}
		break;

	case 4:	//GRBG			//GRGR
		//BGBG
		//GRGR
		//BGBG
		for (i = 0; i < size_y - 2; i += 2) {
			pImageTemp = pImageData;
			pImageTemp1 = pImageData - size_x;
			for (j = 0; j < size_x - 2; j += 2) {
				r = pImageTemp1[1];
				b = pImageTemp[0];
				g = (pImageTemp[1] + pImageTemp1[0]) >> 1;
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

				r = pImageTemp1[0];
				b = pImageTemp[1];
				g = (pImageTemp[0] + pImageTemp1[1]) >> 1;
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;
			}
			for (j = 0; j < 2; j++) {	//2's dummy
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
			}
			pImageData -= size_x;
			pImageTemp = pImageData;
			pImageTemp1 = pImageData - size_x;

			for (j = 0; j < size_x - 2; j += 2) {
				b = pImageTemp1[0];
				g = (pImageTemp[0] + pImageTemp1[1]) >> 1;
				r = pImageTemp[1];
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

				r = pImageTemp[0];
				g = (pImageTemp[1] + pImageTemp1[0]) >> 1;
				b = pImageTemp1[1];
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

			}
			for (j = 0; j < 2; j++) {   //2's dummy
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
			}
			pImageData -= size_x;
		}
		for (i = 0; i < size_x * 3; i++)	*pBmpBuffer++ = *(pBmpBuffer - size_x * 3); //이전 line data를 copy하면서 채움
		for (i = 0; i < size_x * 3; i++)	*pBmpBuffer++ = *(pBmpBuffer - size_x * 3); //이전 line data를 copy하면서 채움
		break;
	case 2:	//RGGB				//RGRG
		//GBGB
		//RGRG
		//GBGB
		for (i = 0; i < size_y - 2; i += 2) {
			pImageTemp = pImageData;
			pImageTemp1 = pImageData - size_x;
			for (j = 0; j < size_x - 2; j += 2) {
				r = pImageTemp1[0];
				b = pImageTemp[1];
				g = (pImageTemp[0] + pImageTemp1[1]) >> 1;
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

				r = pImageTemp1[1];
				b = pImageTemp[0];
				g = (pImageTemp[1] + pImageTemp1[0]) >> 1;
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;
			}
			for (j = 0; j < 2; j++) {	//2's dummy
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
			}
			pImageData -= size_x;
			pImageTemp = pImageData;
			pImageTemp1 = pImageData - size_x;

			for (j = 0; j < size_x - 2; j += 2) {
				b = pImageTemp1[1];
				g = (pImageTemp[1] + pImageTemp1[0]) >> 1;
				r = pImageTemp[0];
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

				r = pImageTemp[1];
				g = (pImageTemp[0] + pImageTemp1[1]) >> 1;
				b = pImageTemp1[0];
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;
			}
			for (j = 0; j < 2; j++) {   //2's dummy
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
			}
			pImageData -= size_x;
		}
		for (i = 0; i < size_x * 3; i++)	*pBmpBuffer++ = *(pBmpBuffer - size_x * 3); //이전 line data를 copy하면서 채움
		for (i = 0; i < size_x * 3; i++)	*pBmpBuffer++ = *(pBmpBuffer - size_x * 3); //이전 line data를 copy하면서 채움
		break;

	case 1:	//BGGR				//BGBG
		//GRGR
		//BGBG
		//GRGR
		for (i = 0; i < size_y - 2; i += 2) {
			pImageTemp = pImageData;
			pImageTemp1 = pImageData - size_x;
			for (j = 0; j < size_x - 2; j += 2) {
				r = pImageTemp[1];
				b = pImageTemp1[0];
				g = (pImageTemp[0] + pImageTemp1[1]) >> 1;
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

				r = pImageTemp[0];
				b = pImageTemp1[1];
				g = (pImageTemp[1] + pImageTemp1[0]) >> 1;
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;
			}
			for (j = 0; j < 2; j++) {	//2's dummy
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
			}
			pImageData -= size_x;
			pImageTemp = pImageData;
			pImageTemp1 = pImageData - size_x;

			for (j = 0; j < size_x - 2; j += 2) {
				b = pImageTemp[0];
				g = (pImageTemp[1] + pImageTemp1[0]) >> 1;
				r = pImageTemp1[1];
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

				r = pImageTemp1[0];
				g = (pImageTemp[0] + pImageTemp1[1]) >> 1;
				b = pImageTemp[1];
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;
			}
			for (j = 0; j < 2; j++) {   //2's dummy
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
			}
			pImageData -= size_x;
		}
		for (i = 0; i < size_x * 3; i++)	*pBmpBuffer++ = *(pBmpBuffer - size_x * 3); //이전 line data를 copy하면서 채움
		for (i = 0; i < size_x * 3; i++)	*pBmpBuffer++ = *(pBmpBuffer - size_x * 3); //이전 line data를 copy하면서 채움
		break;
	case 3:	//GBRG				//GBGB
		//RGRG
		//GBGB
		//RGRG
		for (i = 0; i < size_y - 2; i += 2) {
			pImageTemp = pImageData;
			pImageTemp1 = pImageData - size_x;
			for (j = 0; j < size_x - 2; j += 2) {
				r = pImageTemp[0];
				b = pImageTemp1[1];
				g = (pImageTemp[1] + pImageTemp1[0]) >> 1;
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

				r = pImageTemp[1];
				b = pImageTemp1[0];
				g = (pImageTemp[0] + pImageTemp1[1]) >> 1;
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;
			}
			for (j = 0; j < 2; j++) {	//2's dummy
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
			}
			pImageData -= size_x;
			pImageTemp = pImageData;
			pImageTemp1 = pImageData - size_x;

			for (j = 0; j < size_x - 2; j += 2) {
				b = pImageTemp[1];
				g = (pImageTemp[0] + pImageTemp1[1]) >> 1;
				r = pImageTemp1[0];
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;

				r = pImageTemp1[1];
				g = (pImageTemp[1] + pImageTemp1[0]) >> 1;
				b = pImageTemp[0];
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
				pImageTemp += 1;
				pImageTemp1 += 1;
			}
			for (j = 0; j < 2; j++) {   //2's dummy
				*pBmpBuffer++ = b;
				*pBmpBuffer++ = g;
				*pBmpBuffer++ = r;
			}
			pImageData -= size_x;
		}
		for (i = 0; i < size_x * 3; i++)	*pBmpBuffer++ = *(pBmpBuffer - size_x * 3); //이전 line data를 copy하면서 채움
		for (i = 0; i < size_x * 3; i++)	*pBmpBuffer++ = *(pBmpBuffer - size_x * 3); //이전 line data를 copy하면서 채움
		break;
	}
}

void CImage::bit10_To_bit8(BYTE* pSrcBuffer, BYTE* pDestBuffer, unsigned int nWidth, unsigned int nHeight)
{
	unsigned int	i = 0, nLoop = nWidth * nHeight;
	WORD* psrcTemp;
	BYTE* pdestTemp;
	psrcTemp = (LPWORD)pSrcBuffer;
	pdestTemp = pDestBuffer;

	for (i = 0; i < nLoop; i++) {
		pDestBuffer[i] = (BYTE)(psrcTemp[i] >> 2);
	}
}

void CImage::bit12_To_bit8(BYTE* pSrcBuffer, BYTE* pDestBuffer, unsigned int nWidth, unsigned int nHeight)
{
	unsigned int	i = 0;
	WORD* psrcTemp;
	BYTE* pdestTemp;
	psrcTemp = (LPWORD)pSrcBuffer;
	pdestTemp = pDestBuffer;
	unsigned int nLoop = nWidth * nHeight;

	for (i = 0; i < nLoop; i++) {
		pDestBuffer[i] = (BYTE)(psrcTemp[i] >> 4);
	}
}

void CImage::Make8BitFunction(BYTE* pImage, BYTE* pDest, unsigned int nWidth, unsigned int nHeight)
{
	unsigned int i, j;
	unsigned int nByteWidth = 0;

	for (j = 0; j < nHeight; j++) {
		for (i = 0; i < nWidth; i++) {
			//1st Data
			pDest[nByteWidth++] = pImage[i + ((nWidth + gClsCheetahBdCnt.GetDummySize()) * j)];
		}
	}
}

void CImage::Make10BitFunction(BYTE* pImage, BYTE* pDest, unsigned int nWidth, unsigned int nHeight)
{
	unsigned int i, j, iXcnt;
	unsigned int nByteWidth = 0;
	auto headerline = gClsCheetahBdCnt.GetDummySize();
	iXcnt = nWidth * 5 / 4;

	for (j = 0; j < nHeight; j++) {
		for (i = 0; i < iXcnt; i = i + 5) {
			auto width = headerline + iXcnt;
			//1st Data
			pDest[nByteWidth++] = pImage[(j * (width)) + i];
			pDest[nByteWidth++] = (pImage[(j * (width)) + i + 1] & 0x03);

			//2nd Data
			pDest[nByteWidth++] = ((pImage[(j * (width)) + i + 2] & 0x03) << 6) | ((pImage[(j * (width)) + i + 1] & 0xFC) >> 2);
			pDest[nByteWidth++] = (pImage[(j * (width)) + i + 2] & 0x0C) >> 2;

			//3rd Data
			pDest[nByteWidth++] = ((pImage[(j * (width)) + i + 3] & 0x0F) << 4) | ((pImage[(j * (width)) + i + 2] & 0xF0) >> 4);
			pDest[nByteWidth++] = ((pImage[(j * (width)) + i + 3] & 0x30) >> 4);

			//4th Data
			pDest[nByteWidth++] = ((pImage[(j * (width)) + i + 4] & 0x3F) << 2) | ((pImage[(j * (width)) + i + 3] & 0xC0) >> 6);
			pDest[nByteWidth++] = (pImage[(j * (width)) + i + 4] & 0xC0) >> 6;

		}
	}
}


void CImage::Make12BitFunction(BYTE* pImage, BYTE* pDest, unsigned int nWidth, unsigned int nHeight)
{
	unsigned int i, j, iXcnt;
	unsigned int nByteWidth = 0;

	iXcnt = nWidth * 3 / 2;

	for (j = 0; j < nHeight; j++) {
		for (i = 0; i < iXcnt; i = i + 3) {
			//1st Data
			pDest[nByteWidth++] = pImage[(j * (iXcnt + gClsCheetahBdCnt.GetDummySize())) + i];
			pDest[nByteWidth++] = (pImage[(j * (iXcnt + gClsCheetahBdCnt.GetDummySize())) + i + 1] & 0x0F);

			//2nd Data
			pDest[nByteWidth++] = ((pImage[(j * (iXcnt + gClsCheetahBdCnt.GetDummySize())) + i + 2] & 0x0F) << 4) | ((pImage[(j * (iXcnt + gClsCheetahBdCnt.GetDummySize())) + i + 1] & 0xF0) >> 4);
			pDest[nByteWidth++] = (pImage[(j * (iXcnt + gClsCheetahBdCnt.GetDummySize())) + i + 2] & 0xF0) >> 4;
		}
	}
}

void CImage::DisplayImage(HWND hwnd, HDC hDC, BYTE* pBmpBuffer, int ImageSizeX, int ImageSizeY)
{
	BITMAPINFO_NEW	bmpInfo;
	HDC			hdc, Memdc;
	HBITMAP		Oldbitmap;
	int i;

	bmpInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmpInfo.bmiHeader.biWidth = ImageSizeX;
	bmpInfo.bmiHeader.biHeight = ImageSizeY;
	bmpInfo.bmiHeader.biPlanes = 1;
	bmpInfo.bmiHeader.biBitCount = DISPLAY_COLOR;
	bmpInfo.bmiHeader.biCompression = BI_RGB;
	bmpInfo.bmiHeader.biSizeImage = 0;
	bmpInfo.bmiHeader.biXPelsPerMeter = 0;
	bmpInfo.bmiHeader.biYPelsPerMeter = 0;
	bmpInfo.bmiHeader.biClrUsed = 0;
	bmpInfo.bmiHeader.biClrImportant = 0;

	for (i = 0; i < 256; i++)
	{
		bmpInfo.bmiColors[i].rgbBlue = i;
		bmpInfo.bmiColors[i].rgbGreen = i;
		bmpInfo.bmiColors[i].rgbRed = i;
		bmpInfo.bmiColors[i].rgbReserved = 255;
	}

	if (!m_bMakeMemory) {
		g_hbit = CreateCompatibleBitmap(hDC, m_DispMaxX, m_DispMaxY);
		m_bMakeMemory = TRUE;
	}

	hdc = GetDC(hwnd);
	Memdc = CreateCompatibleDC(hdc);
	Oldbitmap = (HBITMAP)SelectObject(Memdc, g_hbit);

	GetClientRect(hwnd, &m_ReSizeRect);
	SetStretchBltMode(hdc, HALFTONE); // COLORONCOLOR / HALFTONE-good image

	StretchDIBits(hdc, 0, 0, m_ReSizeRect.right - m_ReSizeRect.left, m_ReSizeRect.bottom - m_ReSizeRect.top, 0, 0, ImageSizeX, ImageSizeY, gpBmpBuffer, (BITMAPINFO*)&bmpInfo, DIB_RGB_COLORS, SRCCOPY);
	DrawStatus(hdc, 10, 10, gnPlayMode);

	//Bit Error Pixel
	//HBRUSH hbr, hbrOld;
	//HPEN Pen, PenOld;
	int nX, nY;
	float fSizeX = (float)m_ReSizeRect.right / (float)ImageSizeX;
	float fSizeY = (float)m_ReSizeRect.bottom / (float)ImageSizeY;

	//hbr = CreateSolidBrush(RGB(255, 0, 0));
	//hbrOld = (HBRUSH)SelectObject(hdc, hbr);
	//Pen = CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	//PenOld = (HPEN)SelectObject(hdc, (HGDIOBJ)Pen);

	Rectangle(hdc, rect.left * fSizeX, rect.top * fSizeY, rect.right * fSizeX, rect.bottom * fSizeY);
	if (m_nBitErrorCount > 0)
	{
		m_nCircle_Radius = HVS_Option_Read_Int("BITERROR", "RADIUS", 5);
		for (i = 0; i < m_nBitErrorCount; i++)
		{
			nX = (int)((float)m_pBitErrorX[i] * fSizeX);
			nY = (int)((float)m_pBitErrorY[i] * fSizeY);
			Ellipse(hdc, nX - m_nCircle_Radius, nY - m_nCircle_Radius, nX + m_nCircle_Radius, nY + m_nCircle_Radius);
		}

		m_nBitErrorCount = 0;
	}
	//DeleteObject(hbr);
	//DeleteObject(Pen);

	SelectObject(Memdc, Oldbitmap);
	DeleteDC(Memdc);
	ReleaseDC(hwnd, hdc);
}

BOOL CImage::GetBitErrorCount(DWORD dwCount, int nXsize, LPBYTE pDataBuffer, LPBYTE pPtnBuffer)
{
	int nStep;
	BOOL bRetVal = TRUE;
	BOOL bBadPixel[2] = { FALSE, FALSE };

	m_nDisplayPixelCount = HVS_Option_Read_Int("BITERROR", "PIXELCOUNT", 10000);
	m_nBitErrorCount = 0;

	if (1 == gClsCheetahBdCnt.GetDataFormat())	nStep = 1;	//8 bit
	else										nStep = 2;	//10,12 bit

	for (DWORD i = 0; i < dwCount; i += nStep)
	{
		if (nStep == 1)
		{
			if (pPtnBuffer[i] != pDataBuffer[i])		bBadPixel[0] = TRUE;
			else									bBadPixel[0] = FALSE;
		}
		else
		{
			if (pPtnBuffer[i] != pDataBuffer[i])		bBadPixel[0] = TRUE;
			else									bBadPixel[0] = FALSE;
			if (pPtnBuffer[i + 1] != pDataBuffer[i + 1])	bBadPixel[1] = TRUE;
			else									bBadPixel[1] = FALSE;
		}

		if ((bBadPixel[0] == TRUE) || (bBadPixel[1] == TRUE))
		{
			if (m_nBitErrorCount >= m_nDisplayPixelCount)	break;

			if (nStep == 1)
			{
				//8 bit
				m_pBitErrorX[m_nBitErrorCount] = i % (int)nXsize;
				m_pBitErrorY[m_nBitErrorCount] = i / (int)nXsize;
			}
			else
			{
				//10,12 bit
				m_pBitErrorX[m_nBitErrorCount] = (i % (int)nXsize) / 2;
				m_pBitErrorY[m_nBitErrorCount] = i / (int)nXsize;
			}
			m_nBitErrorCount++;
		}
	}

	return bRetVal;
}

void CImage::DrawStatus(HDC hdc, int posX, int posY, int istatus)
{
	// istatus 
	HFONT		hfont, oldfont;
	COLORREF	oldcolor;
	int			oldbk_mode;
	int			font_size = 50;
	char		text_buf[MAX_PATH] = { 0 };
	char		strAgingFail[MAX_PATH] = { 0 };
	int			i, j, nFailDisplayCount, nCurrentAgingNo, nCurrentTestCnt, nCurrentImageCnt, nAgingFailCnt;

	if (istatus < PLAYMODE_AGING_TEST)	font_size = 50;
	else								font_size = 25;

	hfont = CreateFont(font_size, 0, 0, 0, FW_BLACK, 0, 0, 0, ANSI_CHARSET, 0, 0, 0, 0, "Arial");

	oldfont = (HFONT)SelectObject(hdc, hfont);
	oldbk_mode = SetBkMode(hdc, OPAQUE);
	oldcolor = SetTextColor(hdc, RGB(0, 0, 255));

	if (istatus < PLAYMODE_INIT)
		wsprintf(text_buf, "");
	else if (istatus == PLAYMODE_INIT)					//Init
		wsprintf(text_buf, "Initialize");
	else if (istatus == PLAYMODE_STOP)					//Stop
		wsprintf(text_buf, "STOP");
	else if (istatus == PLAYMODE_PLAY)					//Play
		wsprintf(text_buf, "PLAY");
	else if (istatus == PLAYMODE_AGING_TEST || istatus == PLAYMODE_AGING_END)			// Aging Test Start	
	{
		if (istatus == PLAYMODE_AGING_TEST)
		{
			nCurrentAgingNo = gClsAtResult.GetCurrentAgingNo();
			nCurrentTestCnt = gClsAtResult.GetCurrentTestNo();
			nCurrentImageCnt = gClsAtResult.GetCurrentImageNo();
			if (nCurrentAgingNo == 1)		wsprintf(text_buf, "1st Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 2)	wsprintf(text_buf, "2nd Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 3)	wsprintf(text_buf, "3rd Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 4)	wsprintf(text_buf, "4th Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 5)	wsprintf(text_buf, "5th Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 6)	wsprintf(text_buf, "6th Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 7)	wsprintf(text_buf, "7th Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 8)	wsprintf(text_buf, "8th Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 9)	wsprintf(text_buf, "9th Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
			else if (nCurrentAgingNo == 10)	wsprintf(text_buf, "10th Sensor Set, Test Count : %d, Image Count : %d", nCurrentTestCnt, nCurrentImageCnt);
		}
		else
			wsprintf(text_buf, "Aging Test is finished");

		TextOut(hdc, posX, posY, text_buf, (int)strlen(text_buf));

		nFailDisplayCount = 0;
		for (i = 0; i < MAX_AGING; i++)
		{
			for (j = 0; j < MAX_FAIL_TYPE; j++)
			{
				nAgingFailCnt = gClsAtResult.GetAgingFailCnt(i, j);
				if (nAgingFailCnt)
				{
					if (j == 0)			wsprintf(strAgingFail, "FAIL_DP_INIT");
					else if (j == 1)		wsprintf(strAgingFail, "FAIL_PowerSet");
					else if (j == 2)		wsprintf(strAgingFail, "FAIL_MCLK");
					else if (j == 3)		wsprintf(strAgingFail, "FAIL_Enb/Reset");
					else if (j == 4)		wsprintf(strAgingFail, "FAIL_SensorSet(I2C)");
					else if (j == 5)		wsprintf(strAgingFail, "FAIL_LinkTraining");
					else if (j == 6)		wsprintf(strAgingFail, "FAIL_Resolution");
					else if (j == 7)		wsprintf(strAgingFail, "FAIL_LVDS_Start");
					else if (j == 8)		wsprintf(strAgingFail, "FAIL_I2C_SET");
					else if (j == 9)		wsprintf(strAgingFail, "FAIL_OS_TEST");
					else if (j == 10)	wsprintf(strAgingFail, "FAIL_Capture");
					else				wsprintf(strAgingFail, "FAIL_BitError");

					if (i == 0)			wsprintf(text_buf, "1st %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 1)		wsprintf(text_buf, "2nd %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 2)		wsprintf(text_buf, "3rd %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 3)		wsprintf(text_buf, "4th %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 4)		wsprintf(text_buf, "5th %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 5)		wsprintf(text_buf, "6th %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 6)		wsprintf(text_buf, "7th %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 7)		wsprintf(text_buf, "8th %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 8)		wsprintf(text_buf, "9th %s : %d", strAgingFail, nAgingFailCnt);
					else if (i == 9)		wsprintf(text_buf, "10th %s : %d", strAgingFail, nAgingFailCnt);
					TextOut(hdc, posX, posY + (font_size + 5) + ((font_size + 5) * (nFailDisplayCount++)), text_buf, (int)strlen(text_buf));
				}
			}
		}
	}

	if (istatus <= PLAYMODE_PLAY)
		TextOut(hdc, posX, posY, text_buf, (int)strlen(text_buf));

	if (strlen(m_strDisplayMessage) > 1) {
		TextOut(hdc, posX, posY + font_size + 10, m_strDisplayMessage, (int)strlen(m_strDisplayMessage));
	}

	if (strlen(m_strDisplayMessage2) > 1) {
		TextOut(hdc, posX, posY + (font_size * 2) + 20, m_strDisplayMessage2, (int)strlen(m_strDisplayMessage2));
	}

	SetTextColor(hdc, oldcolor);
	SetBkMode(hdc, oldbk_mode);
	SelectObject(hdc, oldfont);
	DeleteObject((HFONT)hfont);
}
